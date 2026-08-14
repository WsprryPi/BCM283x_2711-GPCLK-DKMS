/* SPDX-License-Identifier: GPL-2.0-only OR MIT */
#ifndef BCM_GPCLK_LIFETIME_H
#define BCM_GPCLK_LIFETIME_H

struct bcm_gpclk_device;

/* Future object lifetime must outlive platform removal and open descriptors. */
int bcm_gpclk_lifetime_init(struct bcm_gpclk_device *device);
void bcm_gpclk_lifetime_mark_dead(struct bcm_gpclk_device *device);
void bcm_gpclk_lifetime_put(struct bcm_gpclk_device *device);

#endif /* BCM_GPCLK_LIFETIME_H */
