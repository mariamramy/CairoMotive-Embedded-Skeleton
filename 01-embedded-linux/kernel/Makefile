# Makefile for kernel modules
# Supports both native build and cross-compilation for ARM.
#
# Usage:
#   make                         # build for the running kernel (native)
#   make ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf-  # cross-compile
#
# The kernel build system calls this file twice:
#   1st pass: from your shell (sets obj-m, then calls the kernel Makefile)
#   2nd pass: from the kernel Makefile (actually compiles)

KDIR ?= /lib/modules/$(shell uname -r)/build

obj-m += hello_module.o
obj-m += ../drivers/fake_sensor.o

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean

# Cross-compile shortcut
arm:
	$(MAKE) ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf- \
	        KDIR=$(KERNEL_SRC) M=$(PWD) modules

.PHONY: all clean arm
