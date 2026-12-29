#include <fcntl.h>
#include <linux/fb.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stdint.h>
#include <string.h>
#include "font.h"
int main(void){
 int f=open("/dev/fb0",O_RDWR), t=open("/dev/tty1",O_RDWR|O_NOCTTY), v=open("/dev/vcsa1",O_RDONLY);
 struct fb_var_screeninfo a; struct fb_fix_screeninfo b;
 if(f<0||v<0||t<0||ioctl(f,FBIOGET_VSCREENINFO,&a)||ioctl(f,FBIOGET_FSCREENINFO,&b))return 1;
 int bytes=a.bits_per_pixel/8;
 if(bytes<2||bytes>4||a.xres!=320||a.yres!=480||b.line_length<320*bytes||b.smem_len<480*b.line_length)return 2;
 uint8_t *p=mmap(0,b.smem_len,PROT_READ|PROT_WRITE,MAP_SHARED,f,0);
 if(p==MAP_FAILED)return 3;
 struct winsize size={20,60,480,320};
 ioctl(t,TIOCSWINSZ,&size); ioctl(f,FBIOBLANK,FB_BLANK_UNBLANK);
 a.xoffset=0;a.yoffset=0;a.activate=FB_ACTIVATE_NOW;
 static unsigned char buf[65536],prev[65536];
 for(int n=0;;n++){
  lseek(v,0,SEEK_SET);int len=read(v,buf,sizeof buf);
  if(len>=4+2*buf[0]*buf[1] && (n%20==0 || memcmp(prev,buf,len))){
   memcpy(prev,buf,len);
   int x0=buf[2]>=60?buf[2]-59:0,y0=buf[3]>=20?buf[3]-19:0;
   for(int y=0;y<320;y++)for(int x=0;x<480;x++){
    int r=y/16+y0,c=x/8+x0;
    int ch=r<buf[0]&&c<buf[1]?buf[4+2*(r*buf[1]+c)]:32;
    int ink=(fontdata_8x16[ch*16+y%16]&(128>>(x%8)))||(c==buf[2]&&r==buf[3]&&y%16>13);
    memset(p+x*b.line_length+(319-y)*bytes,ink?255:0,bytes);
   }
   ioctl(f,FBIOPAN_DISPLAY,&a);
  }
  usleep(100000);
 }
}
