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

Status: **in progress**.

Completed evidence:

- repository, licensing, provenance, compatibility-state, and ownership
  boundaries exist;
- [Phase L1A](phase-l1a-legacy-operation-decomposition-prompt.md) decomposes the
  immutable legacy backend operation-by-operation, with the
  [execution record](../research/phase-l1a-legacy-operation-decomposition.md)
  and [adversarial assessment](../reviews/phase-l1a-adversarial-assessment.md);
- the legacy mailbox/DMA0/PWM/GPCLK0 path and the alternating-destination
  DMAengine gap are identified;
- the canonical UAPI can distinguish static and dithered execution; and
- custom-kernel, raw-MMIO, arbitrary-route, and automatic-fallback production
  dependencies are rejected.

Remaining work:

- map the decomposed legacy operations and cleanup actions to exact exported
  kernel mechanisms;
- classify DMA, PWM/DREQ, clocks, pinctrl, coherent memory, sound, lifetime,
  and direct-MMIO interference by SoC and kernel architecture;
- establish whether faithful PWM-paced execution is credible on at least one
  platform;
- quantify the static-divider alternative without treating it as adopted; and
- record explicit unsupported assumptions and a per-platform feasibility
  recommendation.

Exit gate: at least one credible stock-kernel design could materially reduce
direct peripheral access while preserving required transmission behavior.

## Phase L2 - Offline contract prototype

Status: **partial declarations only; gate not passed**.

Phase 2A already provides the canonical UAPI declaration, compatibility schema,
inert source seams, licensing checks, identity lock, and host ABI tests. It does
not provide functional validation/lifetime behavior, `dkms.conf`, overlays, a
device endpoint, representative kernel-header build evidence, or proof that all
required mechanisms exist.

After L1 passes, L2 may implement offline validation/lifecycle logic, build
against representative identified headers, define every partial-acquisition
cleanup path, and prepare a GPIO4-only clock-disabled test plan.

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
