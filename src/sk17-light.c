#include <linux/input.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <poll.h>
#include <string.h>
#include <signal.h>
#include <errno.h>
#define LED "/sys/class/leds/keyboard-backlight/"
static volatile sig_atomic_t stop;
static void end(int sig){(void)sig;stop=1;}
static int level;
static int light(int on){
 int f=open(LED "brightness",O_WRONLY);
 if(f<0)return -1;
 int r=dprintf(f,"%d\n",on?level:0);
 close(f);return r;
}
int main(void){
 struct pollfd p[2]={{-1,POLLIN,0},{-1,POLLIN,0}};
 char path[64],name[128];
 for(int i=0;i<64;i++){
  snprintf(path,sizeof path,"/dev/input/event%d",i);
  int f=open(path,O_RDONLY|O_NONBLOCK);
  if(f<0)continue;
  if(ioctl(f,EVIOCGNAME(sizeof name),name)>0){
   if(!strcmp(name,"gpio-slider")){p[0].fd=f;continue;}
   if(!strcmp(name,"pm8xxx-keypad")){p[1].fd=f;continue;}
  }
  close(f);
 }
 unsigned long sw=0;
 if(p[1].fd<0||ioctl(p[0].fd,EVIOCGSW(sizeof sw),&sw)<0)return 2;
 FILE *m=fopen(LED "max_brightness","r");
 if(!m||fscanf(m,"%d",&level)!=1||level<1)return 3;
 fclose(m);
 level=(level+1)/2;
 int closed=!!(sw&1),on=!closed,enabled=1;
 signal(SIGTERM,end);signal(SIGINT,end);
 if(light(on)<0)return 4;
 printf("slider_closed=%d level=%d\n",closed,level);fflush(stdout);
 while(!stop){
  int n=poll(p,2,on?30000:-1);
  if(n<0){if(errno==EINTR)continue;break;}
  int old=on;
  if(!n)on=0;
  for(int i=0;i<2;i++){
   if(p[i].revents&(POLLERR|POLLHUP|POLLNVAL)){stop=1;break;}
   struct input_event e[32];
   ssize_t len=read(p[i].fd,e,sizeof e);
   for(int j=0;j<(int)(len/(ssize_t)sizeof(*e));j++){
    if(i==0&&e[j].type==EV_SW&&e[j].code==SW_LID){
     closed=!!e[j].value;on=!closed&&enabled;
    }
    if(i==1&&e[j].type==EV_KEY&&e[j].value&&!closed){
     if(e[j].code==KEY_LANGUAGE&&e[j].value==1)enabled=!enabled;
     on=enabled;
    }
   }
  }
  if(old!=on&&light(on)<0)break;
 }
 light(0);return 0;
}
