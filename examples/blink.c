#include "os.h"
#include "hal/hal.h"
static void task_all(void* arg){
    hal_pin_mode(2,1);
    for(;;){
        int v = hal_pin_read(2);
        hal_gpio_write(2, !v);
        hal_serial_write(v?'1':'0');
        uint8_t e = hal_eeprom_read(0);
        hal_eeprom_write(0, e+1);
        os_yield();
    }
}
int main(void){
    hal_init(); hal_serial_init(115200);
    static uint8_t s[512];
    os_task_create(task_all,NULL,s,sizeof(s),1);
    os_start();
    return 0;
}
