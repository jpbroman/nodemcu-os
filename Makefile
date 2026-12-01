PORT ?= /dev/ttyUSB0
all:
	cmake -S . -B build && cmake --build build
upload: all
	esptool.py --port $(PORT) write_flash 0x0 build/rtos.bin
