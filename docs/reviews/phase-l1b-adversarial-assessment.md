<!-- SPDX-License-Identifier: MIT -->

# Phase L1B adversarial assessment

Date: 2026-08-14
Reviewed artifact: [stock-kernel API and ownership mapping](../research/phase-l1b-stock-kernel-api-ownership-mapping.md)
Prompt: [Phase L1B execution prompt](../contracts/phase-l1b-stock-kernel-api-ownership-mapping-prompt.md)

## Method

The review assumed that the first mapping had mistaken exported symbols and
configured drivers for a usable ownership contract. It independently searched
Raspberry Pi Linux `f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea` for every relevant
export, inline consumer wrapper, provider operation, Kconfig/defconfig, DT
binding/use, BCM DMA descriptor builder, PWM register exposed by the stock
provider, `clk-bcm2835` lock site, pinmux ownership path, pinconf operation,
`snd_bcm2835` resource request, DMA cancellation primitive, timer/work
cancellation primitive, and device reference mechanism.

It then attempted to construct the legacy alternating PWM-FIFO/GP0DIV program
using only public DMAengine and PWM consumer operations; attempted to identify
a kernel-enforced conflict with firmware audio; attempted to coordinate a DMA
divider write with the clock provider; and split the platform result by CPU
execution architecture rather than by shared source alone.

## First-pass findings and reinjection

| Assertion that failed | Reinjected correction |
| --- | --- |
| The destination provenance hash had been safely expanded from `4aaf8ee`. | Re-ran `git rev-parse HEAD` and replaced the incorrect expansion with `4aaf8eec7685ddaceb4ebf2b79a7eaba637a732e`. |
| A per-channel PWM `-EBUSY` would prove pacing-resource ownership. | Split ordinary channel arbitration from shared FIFO, DREQ, DMAC, clock, status, and firmware use; the faithful pacing dependency is now explicitly Unavailable. |
| `snd_bcm2835` coexistence could be inferred from absence of Linux PWM/DMA requests. | Traced the `AUDS` VCHI service and classified firmware-side use as invisible to Linux PWM/DMA arbitration. HDMI-only/analog-disabled coexistence remains Conditional pending target evidence. |
| An allocated DMA channel could safely update GP0DIV because DMAengine owned the transfer. | Distinguished DMA-channel ownership from CPRMAN register ownership. Direct/DMA GP0DIV writes bypass the private provider lock and are Rejected. |
| BCM2836 and BCM2837 could share one 64-bit result. | Split their CPU capability: BCM2836 Cortex-A7 cannot run AArch64; BCM2837 has independent 32/64-bit Conditional rows. BCM2835 64-bit is also explicitly Unavailable. |
| A pinctrl state implied legacy pad-drive equivalence. | Verified that the pinned BCM pinconf implementation lacks drive-strength support. Pinctrl muxing remains Conditional; pad drive is Unavailable through pinconf and raw bank MMIO is Rejected. |
| A configured provider established a supported product combination. | Kept API classification separate from compatibility state. Exact headers/packages, DT, signing, target lifecycle, timing, and RF remain untested; no row is promoted. |
| `devm` cleanup was sufficient once every resource used a managed getter. | Added the required dead state, synchronous quiescence, device/open-file references, and delayed object release; `devm`-only open-file lifetime is Rejected. |

The execution prompt now requires each of these falsification searches. The
execution record includes the corrected provenance and the resulting ownership,
architecture, drive, lifetime, and compatibility boundaries.

## Repeated final assertions

| Assertion | Result | Evidence |
| --- | --- | --- |
| The kernel evidence is immutable and reproducible. | Pass | Exact Raspberry Pi Linux commit, branch context, source links, destination start commit, and governing product identity are recorded. |
| Every L1A operation and inverse cleanup edge is mapped. | Pass | M01-M09, D01-D10, P01-P05, C01-C05, G01-G03, A01, and L01-L09 all appear in the operation table. |
| API export, provider implementation, DT binding, and transaction shape are not conflated. | Pass | The dependency ledger records them separately and marks the single-destination DMA/PWM gaps Unavailable despite available exported frameworks. |
| DMA channel ownership is not misrepresented as peripheral-register ownership. | Pass | DMAengine channel/DREQ allocation is Conditional; client CBs and DMA GP0DIV writes are Rejected. |
| PWM pacing isolation is established honestly. | Pass | Per-channel PWM arbitration is narrow; FIFO/DREQ/DMAC/whole-peripheral ownership is absent, so the faithful strategy is Unavailable. |
| `snd_bcm2835` is traced through its actual path. | Pass | VCHI CONFIG/START/STOP/WRITE evidence supports the conclusion that Linux PWM/DMA conflicts cannot prove analog-audio isolation. |
| GPCLK private locking is respected. | Pass | Static common-clock callbacks use the provider lock; no claim is made that a DMA writer can share it. Enable-reference limitations remain explicit. |
| Pinmux and pad drive are separated. | Pass | GPIO4/GPIO20 route states are Conditional and independent; drive strength is not exposed by the pinned pinconf provider. |
| SoC and architecture conclusions are independent. | Pass | BCM2835, BCM2836, BCM2837, and BCM2711 are split across executable 32/64-bit combinations; impossible combinations are Unavailable. |
| Cancellation and lifetime primitives form a credible bounded design. | Pass | Synchronous DMA/work/timer cancellation and explicit reference/dead-state requirements are recorded without claiming implementation or target proof. |
| Dependency classifications are complete and do not imply qualification. | Pass | Supported, Conditional, Unavailable, and Rejected are defined and applied; compatibility promotion is explicitly withheld. |
| The L1 decision follows the product gate. | Pass | L1B closes, but overall L1 does not pass because no faithful supported-interface design survives. Static execution is not silently adopted. |
| Scope remained offline and non-operational. | Pass | Only source inspection and documentation occurred; no build, target, module, DKMS, system, GPIO, clock, DMA/PWM, transmission, or RF action occurred. |

## Final assessment

**Pass for Phase L1B.** After reinjection, no unresolved blocking assertion
remains in the API/ownership mapping itself. The negative faithful-path result
is a resolved feasibility finding, not a review failure. It blocks the overall
L1 exit gate and functional L2 implementation under the current product
contract. A static-divider study requires an explicit product-contract
interpretation or amendment and remains behaviorally unqualified.
