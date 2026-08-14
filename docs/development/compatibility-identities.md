<!-- SPDX-License-Identifier: MIT -->

# Compatibility identities

## Principle

Compatibility is an exact evidence claim. A header or DKMS build establishes at
most `Compatible-unqualified`. Unknown prerequisites are `Unavailable`; known
unsafe combinations are `Rejected`.

## Hardware families

BCM2835, BCM2836, BCM2837, and BCM2711 are separate runtime identities. They
must not inherit source-clock, DMA, kernel, timing, route, or RF claims from one
another. The build architecture is recorded independently as `arm` or `arm64`.

The expected stock common-clock providers are `brcm,bcm2835-cprman` and
`brcm,bcm2711-cprman`, with exactly `BCM2835_CLOCK_GP0`. These names and the
clock argument are requirements to verify against the exact target device tree
and kernel; they are not sufficient compatibility evidence by themselves.

GPIO4 is the initial feasibility route. GPIO20 has a separate frozen numeric
UAPI identity, but its pinmux implementation, safe states, drive behavior,
availability, and independence require exact evidence on each supported family.

## Execution strategies

- `pwm-dreq-dither`: high-rate adjacent-divider dithering and the primary
  favorable-path feasibility question. This remains unavailable until exported
  and exclusively owned stock-kernel DMA/PWM facilities prove the legacy
  alternating PWM-FIFO/GP0DIV behavior. Phase L1C verified that separately
  configured descriptors do not suffice because the BCM provider starts each
  successor from its completion interrupt instead of hardware-linking one
  continuous paced ring.
- `static-divider`: common-clock rate transitions with no direct CPRMAN, DMA,
  PWM, mailbox, or `/dev/mem` access. This is a bounded alternative only; it
  cannot replace the product criteria without behavioral-equivalence evidence
  and explicit product-contract authority. Phase L1D found that representative
  20 m WSPR and 5 Hz keyed plans collapse onto one static endpoint under the
  evaluated nominal parents. A numerically representable lower-frequency plan
  remains `Conditional` and unqualified rather than available.

An identity records the strategy and parent clock rate. Evidence from one
strategy never qualifies the other.

## Required build identity

Record module tag/commit, archive checksum, UAPI version/header checksum,
architecture, compiler, exact kernel release/build, headers/package,
configuration checksum, symbol-version context, page size, preemption
configuration, vermagic, signing result, and diagnostics.

## Required runtime identity

Record Pi model/revision, SoC family, kernel, relevant firmware, base device
tree, overlay and parameters, provider compatible, GP0 clock argument, parent
clock and observed rate, execution strategy, route and pinctrl states,
module/UAPI/signature, and matching compatibility-manifest entry. DMA
controller/request identities are additionally required if a future dither
strategy is admitted.

Do not expose raw physical addresses merely for identity reporting.

## Unknowns requiring target evidence

- supported stock Raspberry Pi kernel and header ranges;
- 32-bit and 64-bit build compatibility for each SoC family;
- actual GPCLK0 parent selection and rate stability;
- static-divider framework-selected parent/rate, transition jitter, output
  pause/phase, spectral behavior, gating, and differential tone error by band
  and mode (offline fixed-parent arithmetic alone is not qualification);
- GPIO4 and GPIO20 pinctrl, drive, conflict, and safe-state behavior;
- unbind and overlay removal with open descriptors;
- signing, update, downgrade, rollback, and recovery behavior; and
- coexistence with cooperative consumers and common overlays.

## State rules

- Build success: no higher than `Compatible-unqualified`.
- Unknown or missing prerequisite: `Unavailable`.
- Known unsafe state or cleanup fault: `Rejected`.
- Clock-disabled gates plus explicit enrollment: potentially `Experimental`.
- Only exact route, mode, timing, cleanup, recovery, and RF evidence:
  `Qualified`.
- Relevant kernel, DT, firmware, overlay, module, UAPI, source-rate, or
  execution-strategy changes demote the result unless an explicit manifest rule
  recognizes them.
