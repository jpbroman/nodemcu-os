#include "os.h"
#include "hal/hal.h"
static void task1(void* arg){ for(;;){ hal_serial_write('A'); os_yield(); } }
static void task2(void* arg){ for(;;){ hal_serial_write('B'); os_yield(); } }
int main(void){
    hal_init(); hal_serial_init(115200);
    static uint8_t s1[512], s2[512];
    os_task_create(task1,NULL,s1,sizeof(s1),1);
    os_task_create(task2,NULL,s2,sizeof(s2),2);
    os_start();
    return 0;
}
