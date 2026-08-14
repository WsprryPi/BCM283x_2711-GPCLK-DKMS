<!-- SPDX-License-Identifier: MIT -->

# BCM283x/BCM2711 stock-kernel DKMS phased plan

Date established: 2026-08-14
Foundation source: sibling `WsprryPi/RP1-GPCLK-DKMS` phase discipline
Current authority: execution sequence subordinate to the
[module engineering contract](bcm-gpclk-dkms-module-contract.md)

This plan adapts the sibling RP1 project's gated execution discipline to the
BCM feasibility result. Kernel-module work occurs in
`WsprryPi/BCM283x_2711-GPCLK-DKMS`; application integration and product qualification
remain in their owning WsprryPi repositories.

## Durable decision

Reject a custom-maintained Raspberry Pi kernel as the product architecture.
Pursue a stock-kernel-compatible, out-of-tree BCM provider module distributed
as source and built locally through DKMS. Treat DKMS build success as build
compatibility only, never as hardware, timing, cleanup, RF, or coexistence
qualification.

The stock-kernel design cannot reproduce the legacy raw-hardware ownership
model safely merely by moving it into a module. Common-clock exclusive-rate
protection does not grant sole ownership of clock enable state, direct divider
writes bypass the stock clock driver's lock, and the exported DMAengine
interfaces have not been shown to reproduce the alternating PWM-FIFO/GP0DIV
ring.
Support must be explicit opt-in, fail closed on unknown or incompatible
combinations, and place documented dedicated-host and cohabitation
responsibility on the operator.

## Phase 1 - Contract and feasibility design

Status: complete when the project foundation and both corollary contracts have
passed review. No module behavior is implemented by this phase.

- Preserve the existing bounded userspace/provider UAPI concepts where
  feasible.
- Define compatibility states: `Qualified`, `Experimental`,
  `Compatible-unqualified`, `Unavailable`, and `Rejected`.
- Keep names, APIs, structures, diagnostics, and configuration route-neutral.
- Model allowlisted routes rather than accepting arbitrary GPIO numbers.
- Reserve GPIO4 and GPIO20 as eventual explicit routes without implementing
  GPIO20 yet.
- Define rollback, uninstall, signing, kernel-update, and fail-closed behavior.
- Establish repository ownership, licensing, UAPI authority, artifact identity,
  and release ordering.

Exit gate: no custom-kernel dependency remains; interfaces do not embed GPIO4
in a way that forces later migration; repository and licensing boundaries are
explicit; and adversarial review finds no unresolved architectural blocker.

## Phase 2 - GPIO4 clock-disabled prototype

- Build an out-of-tree module against explicitly identified representative
  kernel headers and prepare it for DKMS integration.
- Use pinctrl for GPIO4 routing and supported common-clock APIs for GPCLK0
  preparation, static rate transitions, and balanced enable/disable.
- Prove whether finite static-divider transitions meet frequency and timing
  requirements. Keep PWM-DREQ divider dithering unavailable unless a separate
  exported-API ownership proof succeeds.
- Keep live output disabled.
- Prove source-level UAPI validation, ownership, lifetime, cancellation, stale
  callback, and partial-acquisition cleanup offline.
- Under separately authorized clock-disabled target administration, prove bind,
  unbind, process-death cleanup, unload constraints, conflict behavior,
  signing, and failed-kernel-update behavior.

Exit gate: every GPIO4 clock-disabled safety and lifecycle test passes on the
exact target. Compilation alone does not satisfy the gate.

## Phase 3 - GPIO20 injection before interface freeze

This is the deliberate point to add GPIO20: after the central GPIO4
stock-kernel feasibility result is known, but before freezing the UAPI, overlay
format, compatibility manifest, installer configuration, persisted selector,
or operator documentation.

- Verify GPIO20's authoritative BCM283x/BCM2711 pinmux, GPCLK routing, electrical
  capability, and device-tree representation.
- Add GPIO20 as a second allowlisted pinctrl-backed route using proven backend
  machinery.
- Reject unsupported and arbitrary GPIO selections.
- Confirm that selecting one route leaves the other safe and unclaimed.
- Keep GPIO20 compatibility and qualification distinct from GPIO4.

Exit gate: both routes pass independent clock-disabled selection, conflict,
cleanup, cancellation, mismatch, and safe-state tests, including repeated
administrative route changes.

## Phase 4 - Timing and controlled live-output qualification

This phase requires separately authorized target GPIO and RF operation.

- Measure scheduled common-clock enable/disable latency and jitter.
- Validate static-divider transition timing, rate error, and clock restoration.
- If a dither strategy has separately passed its feasibility gate, validate
  DMA sequencing and neighboring-register integrity as an independent path.
- Exercise initially enabled clocks and competing cooperative consumers; reject
  unsafe startup.
- Perform bounded live qualification independently for GPIO4 and GPIO20.
- Record exact Pi model, kernel, device tree, overlay, route, drive, frequency,
  mode, module artifact, UAPI, and evidence identity.
- Qualify each supported transmission mode separately.

Exit gate: every advertised route and mode has independent timing, cleanup,
recovery, and RF evidence. Do not generalize across routes or kernels.

## Phase 5 - Packaging and operator enablement

- Distribute source, Kbuild files, `dkms.conf`, tightly scoped overlays,
  compatibility metadata, diagnostics, signing guidance, rollback, removal,
  provenance, and operator warnings.
- Consume tagged, checksummed releases through an explicit WsprryPi
  compatibility manifest; never consume a moving branch.
- Default new and rebuilt installations to no live output unless the exact
  combination is qualified or an administrator explicitly enrolls in
  `Experimental` operation.
- Make the device node restrictive and require explicit administrator
  acceptance of dedicated-host and software-cohabitation responsibilities.
- On kernel updates, rebuild through DKMS but demote unknown combinations to
  `Compatible-unqualified` or `Unavailable`.
- Never fall back to `/dev/mem`, a custom kernel, or another physical backend.

Exit gate: installation, update, downgrade, removal, signing, and failure
recovery pass on representative target systems without weakening compatibility
or qualification boundaries.

## Hardware-control boundary

| Phase | No BCM283x/BCM2711 Pi access | BCM283x/BCM2711 administration with output disabled |
| --- | --- | --- |
| 1 - Contract and feasibility | Complete | Complete |
| 2 - GPIO4 clock-disabled prototype | Partial implementation only | Completable with exact target evidence |
| 3 - GPIO20 before interface freeze | Partial implementation only | Completable with exact target evidence |
| 4 - Controlled live qualification | Not completable | Not completable |
| 5 - Packaging and enablement | Partial implementation only | Mostly; representative lifecycle systems remain required |

Module binding and every target-Pi operation require explicit authorization,
even when output remains disabled. Clock-disabled administration is distinct
from live GPIO and RF authorization.

## Persistent non-goals and cautions

- No WsprryPi-maintained custom kernel.
- No claim of complete exclusion against direct-MMIO software.
- No assumption that exclusive-rate APIs lease clock enable state.
- No assumption that the stock DMAengine API can reproduce the legacy
  alternating-destination ring.
- No qualification inherited from DKMS compilation.
- No GPIO20 support or qualification inferred from GPIO4 results.
- No arbitrary GPIO selector.
- No automatic physical-backend fallback.
- No live hardware or RF work without separately bounded authorization.

## Provenance

This document was established for this module project on 2026-08-14. Its phase
discipline is adapted from the sibling RP1 project, while its hardware and
execution-strategy gates are BCM-specific.
