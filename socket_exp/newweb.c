#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/epoll.h>
#include <fcntl.h>
#include <sys/stat.h>

#define PORT 8082
#define BACKLOG 10
#define MAX_EVENTS 64
#define BUF_SIZE 4096
#define DEFAULT_RESP_PREFIX_SIZE 256

bool keep_running = true;
int listener_fd;

typedef struct {
    char method[20];
    char resource[128];
} request_t;

void parse_request(char *request, request_t *request_parsed) {
    char *request_first_line = strtok(request, "\r\n");
    if (!request_first_line) return;
    char *method = strtok(request_first_line, " ");
    char *resource = strtok(NULL, " ");
    if (method)
        strncpy(request_parsed->method, method, sizeof(request_parsed->method) - 1);
    if (resource)
        strncpy(request_parsed->resource, resource, sizeof(request_parsed->resource) - 1);
}

int open_resource(const char *server_root, const char *resource) {
    char res_path[256];

    if (strstr(resource, "..")) {
        // Security: disallow parent directory traversal
        return -1;
    }
    snprintf(res_path, sizeof(res_path), "%s%s", server_root, resource);
    int fd = open(res_path, O_RDONLY);
    return fd;
}

void handle_signal(int sig) {
    printf("\n[Server] Caught signal %d, shutting down gracefully...\n", sig);
    keep_running = false;
    close(listener_fd);
}

int make_socket_non_blocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1) return -1;
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

int create_and_bind() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    int opt = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

int get_file_size(int fd) {
    struct stat st;
    if (fstat(fd, &st) != 0) {
        return -1;
    }
    return st.st_size;
}

void generate_405_response(char *buff, size_t size) {
    snprintf(buff, size, "HTTP/1.1 405 Method Not Allowed\r\nServer: EasyPoll\r\nContent-Length: 0\r\nConnection: keep-alive\r\n\r\n");
}

void generate_404_response(char *buff, size_t size) {
    snprintf(buff, size, "HTTP/1.1 404 Not Found\r\nServer: EasyPoll\r\nContent-Length: 0\r\nConnection: keep-alive\r\n\r\n");
}

void generate_200_response_header(char *buff, size_t size, int content_length) {
    snprintf(buff, size,
             "HTTP/1.1 200 OK\r\nContent-Length: %d\r\nContent-Type: text/html\r\nConnection: keep-alive\r\n\r\n", content_length);
}

int main() {
    struct epoll_event ev, events[MAX_EVENTS];
    int epfd;

    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);

    listener_fd = create_and_bind();
    if (make_socket_non_blocking(listener_fd) == -1) {
        perror("make_socket_non_blocking");
        exit(EXIT_FAILURE);
    }

    if (listen(listener_fd, BACKLOG) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    epfd = epoll_create1(0);
    if (epfd == -1) {
        perror("epoll_create1");
        exit(EXIT_FAILURE);
    }

    ev.events = EPOLLIN | EPOLLET;  // Use edge-triggered on listener to avoid starvation
    ev.data.fd = listener_fd;
    if (epoll_ctl(epfd, EPOLL_CTL_ADD, listener_fd, &ev) == -1) {
        perror("epoll_ctl: listen_sock");
        exit(EXIT_FAILURE);
    }

    printf("[Server] Listening on port %d...\n", PORT);

    char server_root[] = "./www";

    while (keep_running) {
        int nfds = epoll_wait(epfd, events, MAX_EVENTS, -1);
        if (nfds == -1) {
            if (errno == EINTR)
                continue; // Interrupted by signal, try again
            perror("epoll_wait");
            break;
        }

        for (int i = 0; i < nfds; i++) {
            if (events[i].data.fd == listener_fd) {
                // Accept all pending connections due to EPOLLET
                while (1) {
                    struct sockaddr_in client_addr;
                    socklen_t addrlen = sizeof(client_addr);
                    int new_fd = accept(listener_fd, (struct sockaddr *) &client_addr, &addrlen);
                    if (new_fd == -1) {
                        if (errno == EAGAIN || errno == EWOULDBLOCK)
                            break; // No more incoming connections
                        perror("accept");
                        break;
                    }
                    if (make_socket_non_blocking(new_fd) == -1) {
                        perror("make_socket_non_blocking");
                        close(new_fd);
                        continue;
                    }

                    ev.events = EPOLLIN | EPOLLET;  // Edge-triggered for clients
                    ev.data.fd = new_fd;
                    if (epoll_ctl(epfd, EPOLL_CTL_ADD, new_fd, &ev) == -1) {
                        perror("epoll_ctl: add client");
                        close(new_fd);
                        continue;
                    }

                    printf("[Server] New connection from %s:%d (fd: %d)\n",
                           inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port), new_fd);
                }
            } else if (events[i].events & EPOLLIN) {
                int client_fd = events[i].data.fd;
                while (1) {
                    char buf[BUF_SIZE + 1];
                    ssize_t n = read(client_fd, buf, BUF_SIZE);
                    if (n == -1) {
                        if (errno == EAGAIN || errno == EWOULDBLOCK) {
                            // All data read
                            break;
                        } else {
                            perror("read");
                            close(client_fd);
                            epoll_ctl(epfd, EPOLL_CTL_DEL, client_fd, NULL);
                            break;
                        }
                    } else if (n == 0) {
                        // Client disconnected
                        printf("[Server] Client fd %d disconnected\n", client_fd);
                        close(client_fd);
                        epoll_ctl(epfd, EPOLL_CTL_DEL, client_fd, NULL);
                        break;
                    } else {
                        buf[n] = '\0';
                        printf("[Received from fd %d]:\n%s\n", client_fd, buf);

                        // Parse HTTP request
                        request_t req = {0};
                        parse_request(buf, &req);

                        char response_header[DEFAULT_RESP_PREFIX_SIZE];
                        memset(response_header, 0, sizeof(response_header));

                        if (strcmp(req.method, "GET") != 0) {
                            generate_405_response(response_header, sizeof(response_header));
                            write(client_fd, response_header, strlen(response_header));
                            // Do NOT close connection, keep alive
                            // Just continue waiting for more client data
                        } else {
                            const char *res_path = strcmp(req.resource, "/") == 0 ? "/index.html" : req.resource;
                            int file_fd = open_resource(server_root, res_path);
                            if (file_fd < 0) {
                                generate_404_response(response_header, sizeof(response_header));
                                write(client_fd, response_header, strlen(response_header));
                            } else {
                                int file_size = get_file_size(file_fd);
                                if (file_size < 0) {
                                    generate_404_response(response_header, sizeof(response_header));
                                    write(client_fd, response_header, strlen(response_header));
                                    close(file_fd);
                                } else {
                                    generate_200_response_header(response_header, sizeof(response_header), file_size);
                                    write(client_fd, response_header, strlen(response_header));

                                    ssize_t r;
                                    char file_buf[BUF_SIZE];
                                    while ((r = read(file_fd, file_buf, sizeof(file_buf))) > 0) {
                                        ssize_t sent = write(client_fd, file_buf, r);
                                        if (sent <= 0) {
                                            // Error or disconnect, break early
                                            break;
                                        }
                                    }
                                    close(file_fd);
                                }
                            }
                        }
                        // After handling message, do NOT close connection. Wait for more!

                        // Since edge-triggered, keep reading all that’s available in next epoll_wait
                    }
                }
            }
        }
    }

    printf("[Server] Cleaning up and exiting...\n");
    close(epfd);
    close(listener_fd);
    return 0;
}

