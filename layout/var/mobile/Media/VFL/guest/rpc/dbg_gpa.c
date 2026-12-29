#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>
#include <sys/mman.h>
#include <xf86drm.h>
#include <xf86drmMode.h>
int main(void){
 int fd=open("/dev/dri/card0",O_RDWR|O_CLOEXEC); if(fd<0){perror("card0");return 1;}
 uint32_t h=0,pitch=0; uint64_t size=0,off=0;
 if(drmModeCreateDumbBuffer(fd,1600,1200,32,0,&h,&pitch,&size)){perror("dumb");return 1;}
 if(drmModeMapDumbBuffer(fd,h,&off)){perror("map");return 1;}
 uint8_t*m=mmap(NULL,size,PROT_READ|PROT_WRITE,MAP_SHARED,fd,off);
 if(m==MAP_FAILED){perror("mmap");return 1;}
 m[0]=1; m[4096]=2;
 int pm=open("/proc/self/pagemap",O_RDONLY);
 if(pm<0){perror("pagemap");return 1;}
 uint64_t vaddr=(uint64_t)m;
 lseek(pm,(off_t)(vaddr/4096*8),SEEK_SET);
 uint64_t e1=0,e2=0;
 if(read(pm,&e1,8)!=8) perror("read e1");
 lseek(pm,(off_t)((vaddr+4096)/4096*8),SEEK_SET);
 if(read(pm,&e2,8)!=8) perror("read e2");
 printf("handle=%u pitch=%u size=%llu map_off=%llu\n",h,pitch,(unsigned long long)size,(unsigned long long)off);
 printf("vaddr=%llx e1=%llx present=%d pfn=%llu pa=%llx\n",(unsigned long long)vaddr,(unsigned long long)e1,(int)(e1>>63),(unsigned long long)(e1&((1ULL<<55)-1)),(unsigned long long)((e1&((1ULL<<55)-1))*4096));
 printf("e2=%llx present=%d pfn=%llu pa=%llx\n",(unsigned long long)e2,(int)(e2>>63),(unsigned long long)(e2&((1ULL<<55)-1)),(unsigned long long)((e2&((1ULL<<55)-1))*4096));
}
