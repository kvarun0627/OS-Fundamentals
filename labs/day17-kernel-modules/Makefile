# Kbuild Makefile: the kernel's build system re-reads this file with KERNELRELEASE set.
ifneq ($(KERNELRELEASE),)

obj-m := hello.o
# obj-m += procs.o

else

KDIR ?= /lib/modules/$(shell uname -r)/build

all:
	$(MAKE) -C $(KDIR) M=$(CURDIR) modules

clean:
	$(MAKE) -C $(KDIR) M=$(CURDIR) clean

.PHONY: all clean
endif
