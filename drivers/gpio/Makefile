obj-m += relay_drv.o
obj-m += pir_drv.o

KDIR := /home/duycuong/buildroot-2023.02.9/output/build/linux-custom

CROSS := /home/duycuong/buildroot-2023.02.9/output/host/bin/arm-buildroot-linux-gnueabihf-

all:
	make ARCH=arm CROSS_COMPILE=$(CROSS) -C $(KDIR) M=$(PWD) modules

clean:
	make ARCH=arm CROSS_COMPILE=$(CROSS) -C $(KDIR) M=$(PWD) clean
