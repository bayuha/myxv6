#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if(argc < 2 ){
  	printf("Error: sleep 2");
  	exit(1);
  }
  
  int num_ticks = atoi(argv[1]);
  
  printf("nothing happens for a little while\n");
  sleep(num_ticks);
  
  exit(0);
}
