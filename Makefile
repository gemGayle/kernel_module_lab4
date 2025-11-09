ifneq ($(KERNELRELEASE),)
include Kbuild
else
# normal makefile - АДАПТОВАНО ДЛЯ ARM
KDIR ?= $(HOME)/repos/linux-stable

default:
	$(MAKE) -C $(KDIR) M=$$PWD ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf- modules

clean:
	$(MAKE) -C $(KDIR) M=$$PWD ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf- clean

checkpatch:
	$(KDIR)/scripts/checkpatch.pl -f hello.c

endif
