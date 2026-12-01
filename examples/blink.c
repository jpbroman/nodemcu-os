#include "os.h"
#include "hal/hal.h"
static void task_tick(void* arg){
    int count=0;
    for(;;){
        count++;
        hal_serial_write('T');
        /* print count as digits */
        int n=count; char buf[12]; int i=0;
        if(n==0) buf[i++]='0';
        while(n>0){ buf[i++]= '0'+(n%10); n/=10; }
        while(i>0) hal_serial_write(buf[--i]);
        hal_serial_write('\n');
        for(volatile long d=0; d<1000000; d++){} /* ~1 min delay placeholder */
        os_yield();
    }
}
int main(void){
    hal_init(); hal_serial_init(115200);
    static uint8_t s[512];
    os_task_create(task_tick,NULL,s,sizeof(s),1);
    os_start();
    return 0;
}
