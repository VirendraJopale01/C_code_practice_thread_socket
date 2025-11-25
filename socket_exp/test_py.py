import socket
import threading
import time

def keep_connection_alive(host, port, client_id, interval=10):
    try:
        s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        s.connect((host, port))
        print(f"Client {client_id} connected to server at {host}:{port}")

        while True:
            message = f'ping from client {client_id}'.encode()
            s.sendall(message)
            print(f"Client {client_id} sent: {message.decode()}")

            data = s.recv(1024)
            if not data:
                print(f"Client {client_id} server closed the connection")
                break
            print(f"Client {client_id} received: {data.decode()}")

            time.sleep(interval)
    except Exception as e:
        print(f"Client {client_id} exception: {e}")
    finally:
        s.close()
        print(f"Client {client_id} connection closed")

def run_multiple_clients(host, port, num_clients=100, interval=10):
    threads = []
    for i in range(num_clients):
        t = threading.Thread(target=keep_connection_alive, args=(host, port, i + 1, interval))
        t.daemon = True
        t.start()
        threads.append(t)
        time.sleep(0.05)  # Small stagger to avoid connection rush

    for t in threads:
        t.join()

if __name__ == "__main__":
    HOST = "127.0.0.1"
    PORT = 8082
    NUM_CLIENTS = 100  # Number of clients to simulate
    INTERVAL = 10      # Seconds between each ping message

    run_multiple_clients(HOST, PORT, NUM_CLIENTS, INTERVAL)

