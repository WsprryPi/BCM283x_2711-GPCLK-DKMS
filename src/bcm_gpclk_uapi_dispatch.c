// SPDX-License-Identifier: GPL-2.0-only OR MIT
#include <linux/errno.h>
#include <linux/fs.h>

#include "bcm_gpclk/uapi_dispatch.h"

long bcm_gpclk_uapi_dispatch(struct file *file, unsigned int command,
                            unsigned long argument)
{
    return -EOPNOTSUPP;
}
