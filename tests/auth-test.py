from pathlib import Path
import sys
src=Path(sys.argv[1]).read_text()
fn=src[src.index('static int wl12xx_set_authorized('):].split('\n}',1)[0]+'\n}'
deauth=src[src.index('if (is_sta &&\n\t    old_state == IEEE80211_STA_AUTHORIZED'):].split('\n\t}',1)[0]+'\n\t}'
print(r'''
#include <assert.h>
#include <errno.h>
#include <stdio.h>
#define WARN_ON(x) (x)
#define BSS_TYPE_STA_BSS 1
#define WLVIF_FLAG_STA_STATE_SENT 1
#define WLVIF_FLAG_STA_ASSOCIATED 2
#define WLVIF_FLAG_STA_AUTHORIZED 4
#define test_bit(b,p) (*(p)&(b))
#define set_bit(b,p) (*(p)|=(b))
#define clear_bit(b,p) (*(p)&=~(b))
#define wl1271_info(x) ((void)0)
#define IEEE80211_STA_AUTHORIZED 4
#define IEEE80211_STA_ASSOC 3
struct wl1271 {int fail, calls, cancels; int roc_map[1];};
struct wl12xx_vif {int flags, bss_type, role_id; struct {int hlid;} sta;};
int wl12xx_cmd_set_peer_state(struct wl1271 *w,int h){assert(h==5);w->calls++; return w->fail;}
int wl12xx_croc(struct wl1271 *w,int r){assert(r==2);w->cancels++;return 0;}
''',fn,'''
int deauth(struct wl12xx_vif *wlvif){
 int is_sta=1,old_state=4,new_state=3;
''',deauth,'''
 return -1;
}
int main(void){
 struct wl1271 w={-EIO,0,0,{2}};
 struct wl12xx_vif v={0,1,2,{5}};
 assert(!wl12xx_set_authorized(&w,&v)&&!w.calls);
 v.flags=6;
 assert(wl12xx_set_authorized(&w,&v)==-EIO&&w.calls==1&&!w.cancels&&v.flags==6);
 w.fail=0;
 assert(!wl12xx_set_authorized(&w,&v)&&w.calls==2&&w.cancels==1&&v.flags==7);
 assert(!wl12xx_set_authorized(&w,&v)&&w.calls==2&&w.cancels==1);
 assert(!deauth(&v)&&v.flags==2);
 v.flags|=4; w.roc_map[0]=0;
 assert(!wl12xx_set_authorized(&w,&v)&&w.calls==3&&w.cancels==1);
 puts("PASS 6 authorization checks");
}''')
