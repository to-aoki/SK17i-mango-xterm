#include <linux/uinput.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
static int out;
void emit(int t,int c,int v){
 struct input_event e={.type=t,.code=c,.value=v};
 if(write(out,&e,sizeof e)!=sizeof e)_exit(5);
}
int main(){
 int f=open("/dev/input/event3",O_RDONLY);
 char name[128]={0};
 struct input_absinfo a,b;
 if(ioctl(f,EVIOCGNAME(sizeof name),name)<0||strcmp(name,"cyttsp-spi")||
 ioctl(f,EVIOCGABS(ABS_MT_POSITION_X),&a)||ioctl(f,EVIOCGABS(ABS_MT_POSITION_Y),&b))return 1;
 fprintf(stderr,"axes %d..%d %d..%d\n",a.minimum,a.maximum,b.minimum,b.maximum);
 out=open("/dev/uinput",O_WRONLY);
 struct uinput_user_dev d={.name="Mango Single Touch",.id={BUS_USB,0xfeed,1,1}};
 ioctl(out,UI_SET_EVBIT,EV_KEY);ioctl(out,UI_SET_KEYBIT,BTN_TOUCH);
 ioctl(out,UI_SET_EVBIT,EV_ABS);ioctl(out,UI_SET_ABSBIT,ABS_X);ioctl(out,UI_SET_ABSBIT,ABS_Y);
 d.absmin[0]=a.minimum;d.absmax[0]=a.maximum;d.absmin[1]=b.minimum;d.absmax[1]=b.maximum;
 if(write(out,&d,sizeof d)!=sizeof d||ioctl(out,UI_DEV_CREATE))return 2;
 struct input_event e;
 int x=0,y=0,seen=0,down=0,skip=0;
 while(read(f,&e,sizeof e)==sizeof e){
 if(e.type==EV_ABS&&!skip){
 if(e.code==ABS_MT_POSITION_X){x=e.value;seen=1;}
 if(e.code==ABS_MT_POSITION_Y){y=e.value;seen=1;}
 }
 if(e.type==EV_SYN&&e.code==SYN_MT_REPORT&&seen)skip=1;
 if(e.type==EV_SYN&&e.code==SYN_REPORT){
 if(seen!=down)emit(EV_KEY,BTN_TOUCH,seen);
 if(seen){emit(EV_ABS,ABS_X,x);emit(EV_ABS,ABS_Y,y);}
 emit(EV_SYN,SYN_REPORT,0);down=seen;skip=seen=0;
 }
 }
}
