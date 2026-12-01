#include "hal/hal.h"
int main(void){ hal_init(); hal_serial_init(9600); hal_webserver_start(80); hal_webserver_stop(); return 0; }
