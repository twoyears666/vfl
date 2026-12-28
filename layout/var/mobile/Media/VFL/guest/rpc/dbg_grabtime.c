#include <stdio.h>
#include <time.h>
typedef struct _XDisplay Display;
typedef unsigned long Window;
extern Display *XOpenDisplay(const char *);
extern Window XDefaultRootWindow(Display *);
extern void *XGetImage(Display *, Window, int, int, unsigned int, unsigned int, unsigned long, int);
extern void XDestroyImage(void *);
extern void XCloseDisplay(Display *);
int main(void){
  Display *d=XOpenDisplay(NULL);
  if(!d){printf("no display\n");return 1;}
  for(int k=0;k<4;k++){
    struct timespec a,b; clock_gettime(CLOCK_MONOTONIC,&a);
    void *im=XGetImage(d,XDefaultRootWindow(d),0,0,800,600,~0UL,2);
    clock_gettime(CLOCK_MONOTONIC,&b);
    double ms=(b.tv_sec-a.tv_sec)*1000.0+(b.tv_nsec-a.tv_nsec)/1e6;
    printf("grab %d: %.1f ms ok=%d\n",k,ms,im!=0);
    fflush(stdout);
    if(im)XDestroyImage(im);
  }
  XCloseDisplay(d); return 0;
}
