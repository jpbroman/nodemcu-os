PORT ?= /dev/ttyUSB0
all:
	cmake -S . -B build -DCMAKE_C_COMPILER=xtensa-lx106-elf-gcc -DCMAKE_ASM_COMPILER=xtensa-lx106-elf-gcc && cmake --build build
upload: all
	esptool.py --port $(PORT) write_flash 0x0 build/rtos.bin
