<!-- SPDX-License-Identifier: MIT -->

# BCM283x/BCM2711 stock-kernel DKMS phased plan

Date established: 2026-08-14
Product authority: WsprryPi issue 413 and the immutable
[Pre-Pi 5 GPIO DKMS Feasibility Contract](https://github.com/WsprryPi/WsprryPi/blob/440628a97fd12b0743c3e34db1879c46a00295c4/docs/research/pre-pi5-gpio-dkms-feasibility-contract.md)
Module authority: [engineering contract](bcm-gpclk-dkms-module-contract.md)

This plan maps repository work directly to product phases L1-L5. The sibling
RP1 project supplies reusable phase discipline only; BCM resources, behavior,
and evidence remain independent.

## Durable decision rule

Reject a maintained custom kernel and any silent `/dev/mem` fallback. Proceed
beyond feasibility only if a stock-kernel module materially improves ownership,
failure isolation, cleanup, and security while preserving required legacy
behavior. A build is never runtime or RF qualification.

The faithful candidate must prove DMAengine allocation, defensibly isolated PWM
pacing, common-clock GPCLK0 coordination, pinctrl ownership, bounded divider
sequencing, and safe cleanup. A static-divider alternative may be researched,
but it cannot replace these product criteria without behavioral-equivalence
evidence and an explicit product-contract interpretation or amendment.

## Phase L1 - Source and kernel-interface feasibility

Status: **closed with a negative feasibility decision**.

Completed evidence:

- repository, licensing, provenance, compatibility-state, and ownership
  boundaries exist;
- [Phase L1A](phase-l1a-legacy-operation-decomposition-prompt.md) decomposes the
  immutable legacy backend operation-by-operation, with the
  [execution record](../research/phase-l1a-legacy-operation-decomposition.md)
  and [adversarial assessment](../reviews/phase-l1a-adversarial-assessment.md);
- [Phase L1B](phase-l1b-stock-kernel-api-ownership-mapping-prompt.md) maps those
  operations to the exported interfaces in pinned Raspberry Pi Linux
  `f7b06ac1`, with the
  [execution record](../research/phase-l1b-stock-kernel-api-ownership-mapping.md)
  and [adversarial assessment](../reviews/phase-l1b-adversarial-assessment.md);
- [Phase L1C](phase-l1c-faithful-dither-feasibility-prompt.md) tests the
  complete faithful dither ownership chain, with the
  [execution record](../research/phase-l1c-faithful-dither-feasibility.md) and
  [adversarial assessment](../reviews/phase-l1c-adversarial-assessment.md);
- [Phase L1D](phase-l1d-static-divider-alternative-prompt.md) quantifies the
  conditional common-clock-only alternative, with the
  [execution record](../research/phase-l1d-static-divider-alternative.md) and
  [adversarial assessment](../reviews/phase-l1d-adversarial-assessment.md);
- [Phase L1E](phase-l1e-representative-build-feasibility-decision-prompt.md)
  builds the inert skeleton against available representative headers and makes
  the final [feasibility decision](../research/phase-l1e-representative-build-feasibility-decision.md)
  with an independent [adversarial exit assessment](../reviews/phase-l1e-adversarial-assessment.md);
- the legacy mailbox/DMA0/PWM/GPCLK0 path and the alternating-destination
  DMAengine gap are identified;
- the stock PWM API's lack of FIFO/DREQ pacing and whole-peripheral ownership,
  firmware-side `snd_bcm2835` arbitration gap, and GPCLK provider-lock boundary
  are established;
- the canonical UAPI can distinguish static and dithered execution; and
- custom-kernel, raw-MMIO, arbitrary-route, and automatic-fallback production
  dependencies are rejected.

L1B feasibility result:

- faithful PWM-paced execution is unavailable on every evaluated platform
  because the exported DMAengine preparation paths fix one peripheral address
  per descriptor and the PWM API exposes neither FIFO/DREQ pacing nor a
  whole-peripheral lease;
- direct or DMA GP0DIV writes are rejected because they bypass the
  `clk-bcm2835` provider's private lock;
- ordinary static-divider common-clock execution remains conditional and
  behaviorally unqualified; and
- the product authority must decide whether to reject/retain the faithful path
  or explicitly authorize a static-divider interpretation and equivalence
  study before functional implementation proceeds.

L1C feasibility result:

- BCM implements no interleaved, peripheral-vector, or immediate-data
  preparation path;
- separately configured descriptors may capture separate destinations, but a
  completion interrupt/software path starts each successor and cannot form the
  uninterrupted legacy PWM-DREQ ring;
- coherent allocation and synchronous callback quiescence are credible narrow
  primitives, while clean hardware drain still needs target fault evidence;
  and
- current read-only Pi 4 evidence on `wspr4` corroborates the provider surface
  without promoting compatibility or qualification.

L1D alternative result:

- at 14.097100 MHz all four WSPR tones select one static 12.12 endpoint under
  the evaluated nominal 500 MHz, 750 MHz, and 54 MHz parents, producing zero
  realized tone span rather than the required 4.39453125 Hz span;
- the 14.097050/14.097055 MHz keyed-mode fixture likewise collapses to zero
  realized shift under those fixed-parent models;
- lower-frequency fixtures can select distinct static words, but frequency
  endpoints alone do not establish timing, phase, spectrum, gating, ownership,
  cleanup, or mode equivalence; and
- common-clock rate serialization is credible, but rate exclusivity is not an
  exclusive enable/route lease and sleepable rate changes have no product
  deadline or phase-continuity contract.

Exit gate: **failed; Phase L1 closed**. No credible supported-interface design at the pinned
kernel identity both materially improves ownership and preserves the required
faithful dither behavior. L1D does not promote static division: explicit
product-contract authority and later behavioral-equivalence evidence remain
mandatory before it can be considered a product path. L1E's representative
ARM64 builds reach only `Compatible-unqualified` and cannot change that design
result. BCM2835, BCM2836, BCM2837, and BCM2711 are rejected for adoption under
the current contract.

## Phase L2 - Offline contract prototype

Status: **partial declarations only; gate not passed**.

Phase 2A already provides the canonical UAPI declaration, compatibility schema,
inert source seams, licensing checks, identity lock, and host ABI tests. It does
not provide functional validation/lifetime behavior, `dkms.conf`, overlays, a
device endpoint, representative functional-module build evidence, or proof that
all required mechanisms exist. L1E adds representative ARM64 kernel-header
build evidence for the inert declarations only.

L2 remains blocked by L1's negative closure. Only a new, explicitly authorized
feasibility gate following a product-contract decision could permit offline
functional validation/lifecycle implementation, representative builds of that
implementation, partial-acquisition cleanup definitions, or preparation of a
GPIO4-only clock-disabled test plan.

Exit gate: representative builds and deterministic offline tests pass, and no
design depends on an unidentified or unavailable kernel mechanism.

## Phase L3 - Clock-disabled target feasibility

Status: **not started**.

Requires separately authorized administrative target access. Bind and exercise
resource acquisition/release with output disabled; test conflicts, process
death, cancellation, unbind, unload, failure injection, recovery, and unrelated
resource preservation separately for each platform and route candidate.

Exit gate: exact target resource, cleanup, and repeatability evidence passes.

## Phase L4 - Controlled timing qualification

Status: **not started**.

Requires separately authorized GPIO and measurement/RF activity. Compare
divider cadence, timing, jitter, gating, cancellation, cleanup, route behavior,
and every supported mode against the qualified legacy backend. GPIO4 and GPIO20
remain independent.

Exit gate: each advertised platform, route, and mode is behaviorally equivalent
within explicit limits and has exact cleanup, recovery, timing, and RF evidence.

## Phase L5 - Migration and packaging

Status: **not started**.

Implement DKMS source packaging, signing, update/downgrade/removal/rollback,
tagged artifacts, manifests, WsprryPi integration, operator documentation, and
an explicit migration policy. Preserve the legacy backend until the applicable
adoption gate passes. Unknown updates demote to `Compatible-unqualified` or
`Unavailable`; no failure selects another physical backend automatically.

Exit gate: installation and migration do not weaken safety or strand supported
operators.

## Hardware-control boundary

| Phase | Offline host work | Target administration, output disabled | GPIO/RF operation |
| --- | --- | --- | --- |
| L1 | Allowed when authorized | Not required | Prohibited |
| L2 | Allowed when authorized | Not required | Prohibited |
| L3 | Partial only | Separately authorized | Prohibited |
| L4 | Not sufficient | Not sufficient | Separately authorized |
| L5 | Partial only | Representative lifecycle authorization required | Only for explicit requalification |

## Persistent cautions

- No custom kernel or raw-MMIO production fallback.
- No assumption that exclusive-rate APIs lease clock enable state.
- No assumption that DMAengine reproduces the legacy alternating-destination
  ring.
- No inference across SoCs, architectures, kernels, routes, or modes.
- No qualification from compilation.
- No GPIO20 availability inferred from its frozen numeric identity.
- No live hardware or RF work without separately bounded authorization.
