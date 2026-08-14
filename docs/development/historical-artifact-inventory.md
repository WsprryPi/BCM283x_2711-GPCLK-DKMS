<!-- SPDX-License-Identifier: MIT -->

# Historical BCM283x/BCM2711 artifact inventory

## Inventory

| Artifact | Classification | Required disposition |
| --- | --- | --- |
| WSPR-Transmitter backend and tests | Reference; reusable concepts under MIT | Preserve planning, bounded work, cleanup, and test semantics; do not copy raw hardware control into the module. |
| Mailbox submodule | Prohibited production dependency | Remove it from the future transmission path; do not vendor it here. |
| `/dev/mem` peripheral mapping | Prohibited production dependency | Replace with exported kernel APIs or fail closed. |
| Fixed DMA channel 0 and private control blocks | Reference only | A future DMA strategy requires exported ownership, pacing, cancellation, and readback proof. |
| PWM-DREQ/GP0DIV alternating ring | Unresolved feasibility evidence | Preserve its RF intent; do not claim DMAengine equivalence without proof. |
| Direct GPIO function and pad writes | Prohibited production dependency | Replace with route-specific pinctrl states. |
| Direct CPRMAN control/divider writes | Prohibited production dependency | Determine whether supported clock/DMA/PWM ownership APIs can preserve the waveform; evaluate common-clock-only static division separately as a conditional alternative. |
| Existing GPIO4/GPIO20 selection | Reusable route concept | Revalidate pinmux, drive, isolation, and safe state per SoC and route. |
| Legacy qualification reports | Historical only | Reuse evidence format and failure cases, never qualification status. |

## Production denylist

No custom kernel, `/dev/mem`, raw userspace MMIO, mailbox allocation, fixed DMA
channel, private DMA control-block programming beside the stock driver, fixed
physical address, private symbol, arbitrary GPIO selector, moving repository
branch, or warning-as-ownership substitute may become a production dependency.

## Intake result

The legacy record defines the waveform behavior that a favorable stock-kernel
DMA/PWM/GPCLK design must preserve, but does not establish that high-rate
divider dithering can be delivered through supported stock-kernel interfaces.
It also supports quantifying a static-divider alternative without establishing
behavioral equivalence or product-contract acceptance. No historical
implementation source was copied into the inert skeleton.
