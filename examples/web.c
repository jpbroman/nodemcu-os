#include "os.h"
#include "hal/hal.h"
int main(void){ hal_init(); hal_serial_init(115200); hal_webserver_start(80); for(;;) os_yield(); }
