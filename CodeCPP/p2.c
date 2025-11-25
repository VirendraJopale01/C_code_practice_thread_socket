 #include<stdio.h>
  #include<stdlib.h>
  #include<unistd.h>
  #include<sys/wait.h>
 
 int main(int argc,char *argv[])
  {
  printf("helloworld (pid:%d)\n",(int)getpid());
  int rc= fork();
  if (rc< 0) { // forkfailed;exit
  fprintf(stderr,"forkfailed\n");
  exit(1);
  } else if (rc== 0) {// child(new process)
  printf("hello,Iam child(pid:%d)\n",(int)getpid());
  } else{ // parentgoesdown thispath(main)
  int wc = wait(NULL);
  printf("hello,Iam parentof %d(wc:%d)(pid:%d)\n",
  rc,wc, (int)getpid());
  }
  return 0;
  }
 
