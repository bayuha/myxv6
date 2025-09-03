#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int p1[2];
  int p2[2];
  pipe(p1);
  pipe(p2);
  
  unsigned char buffer[]={0xa5};
  
  if(fork() == 0){
  	close(p1[1]);
  	close(p2[0]);
  	if(read(p1[0],buffer,1) != 1){
  		fprintf(2,"parent-->child read error\n");
  		exit(1);
  	}				
	printf("%d: received ping\n",getpid());
	if(write(p2[1],buffer,1) != 1){
  		fprintf(2,"parent<--child write error\n");
  		exit(1);
  	}
	exit(0);
  }else{
    close(p1[0]);
  	close(p2[1]);
  	if(write(p1[1],buffer,1) != 1){
  		printf("error");
  		exit(1);
  	}					
	if(read(p2[0],buffer,1) != 1){
  		printf("error");
  		exit(1);
  	}
  	printf("%d: received pong\n",getpid());
  	wait(0);
	exit(0);
  }
}
