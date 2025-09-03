#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

char*
fmtname(char *path)
{
  char *p;

  for(p=path+strlen(path); p >= path && *p != '/'; p--)
    ;
  p++;
  return p;
}

void 
findfile(char *path,char *filename){
  struct dirent de;
  int fd;
  struct stat st;//stat(buf, &st)只会读到buf字符串的结尾/0处
  char buf[512],*p;

  if((fd = open(path,0)) < 0){
    fprintf(2,"find:cannot open %s\n",path);
    return;
  }

  if(fstat(fd, &st) < 0){
    fprintf(2,"find:cannot stat %s\n",path);
    close(fd);
    return;
  }
  switch(st.type){
    case T_FILE:
        
        if(strcmp(fmtname(path),filename) == 0){
          printf("%s\n", path);
        }
        break;
    case T_DIR:
        strcpy(buf,path);
        p=buf+strlen(buf);
        *p++ = '/';
        while(read(fd, &de, sizeof(de)) == sizeof(de)){          
     
          if(de.inum == 0){
            continue;
          }
          if(strcmp(".",de.name) == 0 || strcmp("..",de.name) == 0){
            continue;
          }
          memmove(p,de.name,DIRSIZ);
          p[DIRSIZ] = 0;
          findfile(buf,filename); //不能把buf换成p，因为p是指向./的下一个位置         
        }
        break;
  }
  close(fd);
}

int
main(int argc, char *argv[])
{
  if(argc != 3 ){
  	printf("Error\n");
  	exit(1);
  }
  
  findfile(argv[1],argv[2]);
  
  exit(0);
}