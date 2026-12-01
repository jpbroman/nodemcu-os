#include "os.h"
#include "hal/hal.h"
#include <string.h>
static void puts(const char*s){ while(*s) hal_serial_write(*s++); }
static int read_line(char*buf,int n){
    int i=0; char c;
    while(i<n-1){
        int v=hal_serial_read();
        if(v<0) continue;
        c=(char)v;
        if(c=='\n' || c=='\r') break;
        buf[i++]=c;
    }
    buf[i]=0;
    return i;
}
static void adv_task(void* arg){
    (void)arg;
    char buf[64];
    puts("Poor boy seeks treasure.\r\nChoose path (left/right): ");
    read_line(buf,64);
    if(strncmp(buf,"left",4)==0){
        puts("Cave! Enter (y/n): "); read_line(buf,64);
        if(buf[0]=='y') puts("Golden apple found!\r\n");
        else puts("Leave empty-handed.\r\n");
    } else {
        puts("Forest stream. Examine? (y/n): "); read_line(buf,64);
        if(buf[0]=='y'){
            puts("Look behind waterfall? (y/n): "); read_line(buf,64);
            if(buf[0]=='y') puts("Hidden treasure!\r\n");
            else puts("Miss treasure.\r\n");
        } else puts("Captured.\r\n");
    }
    for(;;) os_yield();
}
int main(void){
    hal_init(); hal_serial_init(115200);
    static uint8_t st[512];
    os_task_create(adv_task,NULL,st,sizeof(st),1);
    os_start();
    return 0;
}
