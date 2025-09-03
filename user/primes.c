#include "kernel/types.h"
#include "user/user.h"

void primes(int pipe_left[2]){
	int prime,num;
	if(read(pipe_left[0],&prime,sizeof(prime)) != 0){
		printf("prime %d\n",prime);
		
		int pipe_right[2];
		pipe(pipe_right);
		
		
		if(fork() ==0 ){
			close(pipe_right[1]);
			primes(pipe_right);
		}else{
			close(pipe_right[0]);
			while(read(pipe_left[0],&num,sizeof(num)) != 0 ){
				if(num%prime != 0){		
					write(pipe_right[1],&num,sizeof(num));  		
				}
			}
			close(pipe_right[1]);
			wait(0);
		}
	}
	exit(0);
}
int
main(int argc, char *argv[])
{
  if(argc != 1 ){
  	printf("Error");
  	exit(1);
  }
  int pipe_left[2];
  pipe(pipe_left);
  
  
  if(fork() == 0){
  	close(pipe_left[1]);
  	primes(pipe_left);
  }else{
  	close(pipe_left[0]);
  	printf("prime %d\n",2);
	for(int i=2;i<36;i++){
		if(i%2 != 0){		
			write(pipe_left[1],&i,sizeof(i));  		
		}
	}
	close(pipe_left[1]);
	wait(0);
 
  }
	exit(0); 
}
