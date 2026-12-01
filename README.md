# Tiny preemptive RTOS

## Build
cmake -S . -B build && cmake --build build

## Upload
make upload

## Run
minicom -D /dev/ttyACM0 -b 115200
