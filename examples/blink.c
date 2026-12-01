#include "os.h"
#include "hal/hal.h"
static void task_tick(void* arg){
    int n=0;
    for(;;){
        n++;
        const char* msg = "tick 30s\r\n";
        for(const char*p=msg; *p; p++) hal_serial_write(*p);
        (void)n;
        for(volatile long d=0; d<500000; d++){}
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
