<!-- SPDX-License-Identifier: MIT -->

# Security policy

BCM283x_2711-GPCLK-DKMS is a historical reference preserving a negative
feasibility result. It has no supported, installable, or production-qualified
version, and no live module capability was completed.

If preserved source or documentation appears to create a security risk, use
GitHub's private security-advisory feature for
`WsprryPi/BCM283x_2711-GPCLK-DKMS`. Do not include sensitive details in a
public report.

The historical investigation treated these areas as security-sensitive:

- UAPI validation and device-node permissions;
- integer bounds, structure sizes, and userspace memory handling;
- DMA destination derivation and transfer bounds;
- clock, pinctrl, DMA, and platform-resource ownership;
- process death, cancellation, callbacks, unbind, and module lifetime;
- signing, DKMS installation, update, rollback, and removal;
- compatibility-manifest and release-artifact integrity; and
- any condition that could leave a GPIO or clock active after failure.

Do not attempt live exploitation, module loading, GPIO manipulation, or RF
testing on systems you do not own or lack explicit authorization to test.
