obj-m += null_deref.o

KDIR := $(HOME)/android-kernel-lab/out

all:
	$(MAKE) -C $(KDIR) \
		ARCH=arm64 \
		CROSS_COMPILE=aarch64-linux-gnu- \
		M=$(PWD) \
		modules

clean:
	$(MAKE) -C $(KDIR) \
		ARCH=arm64 \
		CROSS_COMPILE=aarch64-linux-gnu- \
		M=$(PWD) \
		clean
