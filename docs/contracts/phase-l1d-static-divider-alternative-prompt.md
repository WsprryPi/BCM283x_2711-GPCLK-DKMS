<!-- SPDX-License-Identifier: MIT -->

# Phase L1D static-divider alternative execution prompt

Status: executed; see the linked execution record and adversarial assessment
Date: 2026-08-14
Scope: offline quantitative and ownership analysis only

## Objective

Determine what a finite, common-clock-only GPCLK0 executor could represent for
WSPR, QRSS, explicit finite TONE, FSKCW, and DFCW on BCM2835/2836/2837 and
BCM2711. Calculate frequency error and transition demand, characterize timing
and common-clock behavior, and compare every result with the qualified legacy
waveform contract.

This is a falsification study, not authority to adopt static division. A lower
resource count, valid clock request, successful rate change, or acceptable
single-tone result is not behavioral equivalence to the qualified legacy
divider-dither waveform.

## Governing evidence

1. Treat WsprryPi issue 413 and the immutable Pre-Pi 5 GPIO DKMS Feasibility
   Contract at `440628a` as product authority.
2. Use the legacy backend at WSPR-Transmitter `747db7e` as the waveform
   reference and its current execution-plan compiler only to describe mode
   event semantics. Do not transplant raw MMIO or DMA ownership.
3. Use Raspberry Pi Linux `rpi-6.12.y` at `f7b06ac` for reproducible
   `clk-bcm2835` behavior. Keep current-target observations corroborative.
4. Preserve the L1A-L1C findings: faithful dither is unavailable through the
   evaluated exported stock interfaces; direct divider access remains
   rejected; static common-clock execution remains conditional.

## Required execution

1. State the arithmetic model. For a fixed parent `P`, 12.12 divider word `D`,
   and requested output `f`, calculate `D = P * 4096 / f`, the selectable
   adjacent/selected word, `f_actual = P * 4096 / D`, absolute error, PPM
   error, and adjacent-word step. Separate idealized fixed-parent arithmetic
   from the rates selected by the common-clock framework.
   Publish selected and adjacent words, actual endpoints, absolute and PPM
   errors, and adjacent-word steps for the primary fixture, plus a reproducible
   deterministic check. State the exact centered-tone formula used.
2. Evaluate at least the legacy nominal 500 MHz pre-BCM2711 PLLD and 750 MHz
   BCM2711 PLLD assumptions, the BCM2711 54 MHz oscillator alternative, and
   the 20 m WSPR fixture at 14.097100 MHz. Include enough WSPR band fixtures to
   show where four tones collapse onto fewer divider words. Do not claim those
   nominal sources are fixed, owned, or current without target evidence.
3. For WSPR, calculate all four tones at 1.46484375 Hz spacing, 162 symbols,
   8192/12000 seconds per symbol, total keyed duration, transition upper bound,
   requested-versus-distinct static tones, and cumulative boundary behavior.
4. For QRSS, explicit finite TONE, FSKCW, and DFCW, distinguish RF gating from
   rate transitions. Analyze arbitrary operator durations and FSK shift rather
   than treating the 0.7 s/5 Hz qualification fixture as the whole contract.
   State event-boundary transition demand and what happens when requested
   tones quantize to the same static word.
   Give symbolic event-count, gate-edge, rate-operation, deadline, and
   cumulative-versus-absolute timing formulas for arbitrary valid plans.
5. Trace `clk_round_rate()`, `clk_set_rate_exclusive()`, `clk_set_rate()`,
   `clk_get_rate()`, prepare/enable reference counting, parent selection,
   provider locking, disable/reprogram/re-enable behavior, BUSY polling, and
   integer-Hz API reporting. Identify which calls may sleep and which timing
   contexts are consequently invalid.
   Treat integer-Hz request conversion as a separate quantizer. Distinguish
   same-parent rate changes from parent changes and claim only behavior proven
   by the exact callback path.
6. Model an absolute monotonic timer plus generation-aware sleepable work as
   the strongest static executor. Bound what source inspection proves and
   identify scheduler latency, provider transaction time, output pause, phase
   discontinuity, catch-up policy, cancellation cutoff, and accumulated-versus
   non-accumulated timing error as measurement obligations.
7. Compare frequency accuracy, WSPR tone spacing, spectral behavior, transition
   cadence, symbol/event duration, continuous-RF semantics, RF gaps, startup,
   stop, cancellation, route, drive, phase, jitter, and cleanup with the
   qualified legacy waveform. Mark absent evidence explicitly.
8. Evaluate ownership honestly. Rate exclusivity coordinates cooperating rate
   changes but does not exclusively lease prepare/enable state, the output
   route, or direct-MMIO writers. A clean dedicated host is policy evidence,
   not kernel-enforced absence of interference.
9. Classify static execution separately per mode and compatibility identity as
   `Conditional`, `Unavailable`, or `Rejected`. Do not infer across SoCs,
   source clocks, kernels, routes, bands, or modes.
   State the exact identity tuple and a rule or matrix that prevents generic
   mode results from promoting any unevaluated tuple.
10. State the product authority gate: behavioral-equivalence evidence under L4
    and an explicit interpretation or coordinated amendment of the immutable
    product contract are both required before static division can become a
    product path. Until then capability reporting and live output remain off.

## Mandatory falsification questions

- Does a 12.12 fractional field imply fractional-Hz static resolution at RF?
- Can four requested WSPR tones collapse to one or two static words?
- Can center-frequency accuracy conceal incorrect tone spacing?
- Does `clk_get_rate()` prove the requested parent, raw word, phase, or RF rate?
- Does rate exclusivity prevent another consumer from holding GPCLK0 enabled?
- Is `clk_set_rate()` continuous, phase-coherent, or bounded in duration?
- Can a timer callback invoke the required clock operation directly?
- Does absolute scheduling remove workqueue latency or only prevent drift?
- Are FSKCW continuous-RF transitions equivalent if rate changes pause GPCLK?
- Can QRSS/TONE success qualify WSPR, FSKCW, or DFCW?
- Can a single 20 m or GPIO4 result qualify other bands, GPIO20, or SoCs?
- Who has authority to accept a changed waveform contract?

## Deliverables and exit gate

Create the L1D research record and adversarial assessment, then update the
engineering contract, phased plan, compatibility identities, provenance, and
historical evidence index where the result changes their current statement.

The first adversarial pass must assume arithmetic was evaluated at the wrong
abstraction, common-clock parent selection was treated as fixed, center error
was confused with tone-spacing error, cadence counted only rate changes while
ignoring gates, absolute scheduling was called deterministic, or product
authority was inferred from technical feasibility. Reinject every failed
assertion into this prompt and the research record, repeat affected work, and
reassess until no unresolved blocking assertion remains.

L1D passes when the bounded determination withstands review. It cannot itself
pass the overall L1/product gate. Report files, exact checks, calculations,
target use, findings and resolutions, skipped validation, licensing impact,
prohibited work not performed, and Git commit/push state.
