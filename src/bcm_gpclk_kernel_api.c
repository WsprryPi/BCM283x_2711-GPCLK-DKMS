// SPDX-License-Identifier: GPL-2.0-only OR MIT
#include <linux/errno.h>

#include "bcm_gpclk/kernel_api.h"

int bcm_gpclk_dt_validate(struct bcm_gpclk_device *device)
{
    return -EOPNOTSUPP;
}

int bcm_gpclk_clock_acquire(struct bcm_gpclk_device *device)
{
    return -EOPNOTSUPP;
}

int bcm_gpclk_dma_acquire(struct bcm_gpclk_device *device)
{
    return -EOPNOTSUPP;
}

int bcm_gpclk_pinctrl_acquire(struct bcm_gpclk_device *device)
{
    return -EOPNOTSUPP;
}

void bcm_gpclk_resources_release(struct bcm_gpclk_device *device)
{
}
