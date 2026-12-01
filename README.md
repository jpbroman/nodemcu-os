# Tiny preemptive RTOS for NodeMCU (ESP8266)

## Build
Requires Xtensa toolchain (esp-open-sdk) and esptool.

```sh
xtensa-lx106-elf-gcc -I. kernel/*.c hal/*.c arch/esp8266/*.S examples/blink.c -o build/rtos.elf
xtensa-lx106-elf-objcopy -O binary build/rtos.elf build/rtos.bin
```

## Deploy
```sh
esptool.py --port /dev/ttyUSB0 write_flash 0x0 build/rtos.bin
```
Then reset NodeMCU.

## Build (CMake)
```sh
cmake -S . -B build
cmake --build build
cmake --build build --target deploy
```

## Examples
- examples/blink.c: HAL functions usage
- examples/web.c: simple web server

## Tests
- tests/test_hal.c

## Running examples
Compile with example source:
```sh
xtensa-lx106-elf-gcc -I. kernel/*.c hal/*.c arch/esp8266/*.S examples/web.c -o build/web.elf
```
Flash and monitor serial.
