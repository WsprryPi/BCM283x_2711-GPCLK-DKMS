/* SPDX-License-Identifier: GPL-2.0-only OR MIT */
#ifndef BCM_GPCLK_KERNEL_API_H
#define BCM_GPCLK_KERNEL_API_H

struct bcm_gpclk_device;

/* Phase 2A seams: every implementation remains fail-closed and unavailable. */
int bcm_gpclk_dt_validate(struct bcm_gpclk_device *device);
int bcm_gpclk_clock_acquire(struct bcm_gpclk_device *device);
int bcm_gpclk_dma_acquire(struct bcm_gpclk_device *device);
int bcm_gpclk_pinctrl_acquire(struct bcm_gpclk_device *device);
void bcm_gpclk_resources_release(struct bcm_gpclk_device *device);

#endif /* BCM_GPCLK_KERNEL_API_H */
