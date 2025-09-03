#include "kernel/types.h"
#include "user/user.h"
#include "kernel/param.h"

int
main(int argc, char *argv[])
{
  if(argc < 2 ){
  	printf("Error");
  	exit(1);
  }

  char buf[MAXARG],*new_argv[MAXARG],*p;

  read(0,buf,MAXARG);

  int new_argc = 0;

  for (int i = 1; i < argc; i++)
  {
    new_argv[new_argc++] = argv[i];
  }
  
  p=buf;
  for(int i =0; i<strlen(buf);i++){
  if(buf[i] == '\n'){ 
      if(fork() == 0){//在子进程里操作不会改变主程序的new_argv，只需要根据这一行的数据执行完exec
        buf[i] = 0;
        new_argv[new_argc] = p;
        exec(argv[1],new_argv);//内核只会从 buffer[0] 一直读到第一个 \0 为止。
        exit(0);//了在 exec 失败时安全退出子进程，防止它执行父进程的循环逻辑。
      }else{  
        p= &buf[i+1];        
        wait(0);    
      }      
    }   
  }

  exit(0);
}
