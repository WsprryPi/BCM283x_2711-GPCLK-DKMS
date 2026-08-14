# SPDX-License-Identifier: MIT

obj-m += bcm_gpclk_dkms.o
bcm_gpclk_dkms-y := src/bcm_gpclk_main.o \
	src/bcm_gpclk_kernel_api.o \
	src/bcm_gpclk_lifetime.o \
	src/bcm_gpclk_uapi_dispatch.o

ccflags-y += -I$(src)/include -I$(src)/include/uapi
