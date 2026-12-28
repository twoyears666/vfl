#define _GNU_SOURCE
#include <stdio.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <linux/vm_sockets.h>
#include "vfl_rpc_protocol.h"
int main(void){
  int fd=socket(AF_VSOCK,SOCK_STREAM,0);
  struct sockaddr_vm a={0}; a.svm_family=AF_VSOCK; a.svm_cid=VMADDR_CID_HOST; a.svm_port=6666;
  if(connect(fd,(struct sockaddr*)&a,sizeof(a))) {perror("connect");return 1;}
  for(int k=0;k<3;k++){
    struct timespec t0,t1; clock_gettime(CLOCK_MONOTONIC,&t0);
    for(int i=0;i<200;i++){
      VFLRpcRequestHeader h={VFL_RPC_MAGIC,(uint32_t)i,VFL_OP_PING,0};
      VFLRpcResponseHeader r;
      if(write(fd,&h,sizeof(h))!=sizeof(h)) break;
      size_t got=0; while(got<sizeof(r)){ ssize_t n=read(fd,(char*)&r+got,sizeof(r)-got); if(n<=0) break; got+=(size_t)n; }
    }
    clock_gettime(CLOCK_MONOTONIC,&t1);
    double ms=(t1.tv_sec-t0.tv_sec)*1000.0+(t1.tv_nsec-t0.tv_nsec)/1e6;
    printf("200 PING: %.1f ms -> %.3f ms/次\n",ms,ms/200.0);
    fflush(stdout);
  }
  close(fd); return 0;
}
