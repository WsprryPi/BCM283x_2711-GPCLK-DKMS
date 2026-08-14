// SPDX-License-Identifier: GPL-2.0-only OR MIT
#include <linux/errno.h>

#include "bcm_gpclk/lifetime.h"

int bcm_gpclk_lifetime_init(struct bcm_gpclk_device *device)
{
    return -EOPNOTSUPP;
}

void bcm_gpclk_lifetime_mark_dead(struct bcm_gpclk_device *device)
{
}

void bcm_gpclk_lifetime_put(struct bcm_gpclk_device *device)
{
}
