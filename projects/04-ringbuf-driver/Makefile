# Kbuild Makefile for the ringbuf driver + a normal build of the user-space test.
ifneq ($(KERNELRELEASE),)

obj-m := ringbuf.o

else

KDIR ?= /lib/modules/$(shell uname -r)/build

all: module test_ringbuf

module:
	$(MAKE) -C $(KDIR) M=$(CURDIR) modules

test_ringbuf: test/test_ringbuf.c ringbuf_ioctl.h
	gcc -std=c11 -D_GNU_SOURCE -Wall -Wextra -g -I. $< -o $@ -lpthread

load: module
	sudo insmod ringbuf.ko buf_size=4096
	ls -l /dev/ringbuf

unload:
	sudo rmmod ringbuf

test: all
	./test_ringbuf

clean:
	$(MAKE) -C $(KDIR) M=$(CURDIR) clean
	rm -f test_ringbuf

.PHONY: all module load unload test clean
endif
