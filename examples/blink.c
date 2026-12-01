#include "os.h"
#include "hal/hal.h"
static int ticks=0;
static void tick_task(void* arg){
    for(;;){
        if(ticks%30==0){
            const char* msg="tick "; for(const char*p=msg;*p;p++) hal_serial_write(*p);
            int t=ticks; char buf[12]; int i=0;
            if(t==0) buf[i++]='0';
            while(t>0){ buf[i++]='0'+(t%10); t/=10; }
            while(i>0) hal_serial_write(buf[--i]);
            const char* s2="s\r\n"; for(const char*p=s2;*p;p++) hal_serial_write(*p);
        }
        ticks++;
        for(volatile long d=0; d<50000; d++){}
        os_yield();
    }
}
static int led_on=0, led_start=0;
static void led_task(void* arg){
    hal_pin_mode(13,1);
    for(;;){
        if(!led_on && ticks%60==0 && ticks>0){
            hal_gpio_write(13,1);
            led_on=1; led_start=ticks;
            const char* on="LED on\r\n"; for(const char*p=on;*p;p++) hal_serial_write(*p);
        }
        if(led_on && (ticks-led_start)>=40){
            hal_gpio_write(13,0);
            led_on=0;
            const char* off="LED off\r\n"; for(const char*p=off;*p;p++) hal_serial_write(*p);
        }
        os_yield();
    }
}
int main(void){
    hal_init(); hal_serial_init(115200);
    static uint8_t s1[512], s2[512];
    os_task_create(tick_task,NULL,s1,sizeof(s1),1);
    os_task_create(led_task,NULL,s2,sizeof(s2),1);
    os_start();
    return 0;
}
