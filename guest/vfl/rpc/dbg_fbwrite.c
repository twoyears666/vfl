#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
int main(void){
 int fd=open("/dev/fb0",O_RDWR); if(fd<0){perror("fb0");return 1;}
 unsigned char*m=mmap(NULL,1600*1200*4,PROT_READ|PROT_WRITE,MAP_SHARED,fd,0);
 if(m==MAP_FAILED){perror("mmap");return 1;}
 for(int y=0;y<200;y++)for(int x=0;x<200;x++){
  unsigned char*p=m+((size_t)y*1600+x)*4; p[0]=255;p[1]=0;p[2]=0;p[3]=255;}
 msync(m,1600*1200*4,MS_SYNC);
 unsigned char*p=m+10*1600*4+10*4;
 printf("fb0 pixel(10,10)=%u,%u,%u,%u\n",p[0],p[1],p[2],p[3]);
 munmap(m,1600*1200*4); close(fd); return 0;
}
