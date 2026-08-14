<!-- SPDX-License-Identifier: MIT -->

# Phase L1B stock-kernel API and ownership mapping execution prompt

Status: executed; see the linked execution record and adversarial assessment
Date: 2026-08-14
Scope: offline source and interface research only

## Objective

Map every Phase L1A legacy operation and cleanup edge to the exact exported
stock-kernel DMAengine, PWM, common-clock, pinctrl, coherent-DMA,
timer/workqueue, device-tree, and lifetime mechanisms that could replace it.
Evaluate BCM2835, BCM2836/BCM2837, and BCM2711 independently on 32-bit and
64-bit Raspberry Pi kernels. Determine whether the faithful PWM-DREQ-paced,
alternating PWM-FIFO/GP0DIV divider program can be expressed with defensible
ownership, whether it can coexist with `snd_bcm2835` and other consumers, and
whether GPCLK0 can be coordinated without bypassing `clk-bcm2835` private
locking.

Classify every dependency as `Supported`, `Conditional`, `Unavailable`, or
`Rejected`. Produce an evidence-backed per-platform result without treating
source visibility, configuration, compilation, or cooperating-framework
arbitration as hardware qualification.

## Authorities and pinned inputs

Read these in order:

1. `AGENTS.md` and
   `docs/contracts/bcm-gpclk-dkms-module-contract.md`.
2. The immutable WsprryPi Pre-Pi 5 GPIO DKMS Feasibility Contract at parent
   commit `440628a97fd12b0743c3e34db1879c46a00295c4`.
3. The Phase L1A prompt, execution record, and adversarial assessment.
4. Raspberry Pi Linux `rpi-6.12.y` pinned at
   `f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea`, including exact consumer APIs,
   exported symbols, BCM drivers, configurations, and device trees.
5. Kernel documentation and source at the same pinned identity. Any older or
   newer source is comparative context only and must not silently widen the
   conclusion.

Use commit-qualified source links and file/line identities. Record absence as
an explicit search result rather than assuming that a desired interface exists.
An exported symbol is only one gate: also prove that the provider implements
the required operation, that device tree can bind it, and that the operation's
ownership and transaction shape match the legacy behavior.

## Required method

1. Record the repository state without altering existing work. Verify the
   pinned kernel object and governing immutable Git objects.
2. Carry forward every L1A operation ID (M01-M09, D01-D10, P01-P05, C01-C05,
   G01-G03, A01, and L01-L09). Map each operation and inverse cleanup action;
   do not omit historical operations merely because their production
   dependency is prohibited.
3. For each mapping record: candidate API or mechanism, exact header/provider
   implementation, export status and license class, configuration and DT
   prerequisite, ownership strength, transaction-shape fit, architecture/SoC
   scope, failure/cleanup behavior, interference boundary, and classification.
4. Audit DMAengine end to end: DT channel request and DREQ selection, exclusive
   channel allocation, slave configuration, coherent program memory, supported
   descriptor types, destination-address semantics, cyclic callbacks, residue,
   termination, synchronization, address translation, channel masks, and
   BCM2711 40-bit differences. Determine whether public preparation APIs can
   alternate PWM FIFO and GP0DIV destinations under one PWM-paced cyclic
   program without client-authored hardware control blocks or raw MMIO.
5. Audit PWM end to end: per-channel request arbitration, shared registers and
   clock, stock `pwm-bcm2835` capabilities, FIFO/serializer mode, DREQ setup,
   thresholds, range, status, clock-rate ownership, teardown, and whether any
   exported consumer interface exposes pacing-only FIFO/DREQ control. Treat a
   per-channel PWM lease as insufficient unless shared FIFO, DREQ, clock, and
   whole-register effects are also isolated.
6. Audit sound and competing consumers. Trace `snd_bcm2835` through its actual
   firmware/VCHI path and DT relationship; distinguish kernel resource claims
   from firmware-side use invisible to Linux PWM/DMA arbitration. Also cover
   `pwm-bcm2835`, PWM sysfs/character consumers, overlays/HATs, I2S/ASoC DMA,
   firmware, and direct-MMIO programs. Determine which conflicts return an
   error, which are observable but racy, and which require operator policy.
7. Audit GPCLK0 end to end: DT clock phandle and ID, provider compatibility,
   `devm_clk_get`, rate exclusivity, rate setting/readback, prepare/enable
   reference semantics, balanced cleanup, and provider locking. Determine
   whether any exported API permits DMA-timed divider updates or shares the
   provider's private lock with a consumer. Reject direct writes that bypass
   that lock even if executed in kernel space.
8. Audit pinctrl and pad control: route-specific default/safe states, exclusive
   pinmux ownership, GPIO4/GPIO20 independence, free-to-input behavior,
   pinconf drive-strength support, and conflicts with GPIO or another mux
   owner. Do not infer route availability from the frozen UAPI identity.
9. Audit coherent DMA and architecture: use the DMA API with the DMAengine
   controller device and its mask; never derive bus addresses manually.
   Distinguish BCM2835, BCM2836/2837, BCM2711, 32-bit ARM, 64-bit ARM, HIGHMEM,
   and BCM2711 40-bit channels. State what source proves and what still needs
   representative headers or target evidence.
10. Audit timing and lifetime: hrtimer/timer/workqueue mechanisms, sleeping
    versus atomic clock calls, bounded finite work, cancellation, stale
    callback rejection, `dmaengine_terminate_sync`, `cancel_work_sync`,
    `timer_shutdown_sync`/`hrtimer_cancel`, device references, open-file
    references, dead state, unbind, and module removal. Managed allocation is
    not sufficient for open-descriptor lifetime.
11. Apply these classifications:
    - `Supported`: exported, implemented, expressible, and kernel-arbitrated for
      the stated source identity and limited purpose; target qualification may
      still be required.
    - `Conditional`: exported and potentially usable only after an explicitly
      named DT, configuration, provider, conflict, timing, or target-evidence
      condition passes.
    - `Unavailable`: an essential interface or evidence is absent, so the
      dependency cannot currently be constructed for that identity.
    - `Rejected`: the mechanism is known to violate the product or module
      contract, bypass arbitration/locking, restore unowned state, or create an
      unsafe production dependency.
12. Produce separate matrices for BCM2835, BCM2836/2837, and BCM2711 crossed
    with 32-bit and 64-bit kernels. Use `Unavailable` for combinations not
    represented by the pinned stock configurations or not safely supportable;
    never inherit one row's evidence into another.
13. Give explicit results for faithful `pwm-dreq-dither` and conditional
    `static-divider`. A static common-clock design may be credible for later
    behavioral study but cannot satisfy the favorable faithful-path gate or
    amend the product contract by implication.
14. State unsupported assumptions, residual direct-MMIO/firmware interference,
    skipped checks, and exact next gates. Stop before implementation, build,
    installation, module loading/binding, overlays, target access, GPIO,
    clocks, DMA/PWM operation, transmission, or RF work.

## Deliverables and acceptance gate

Create:

- `docs/research/phase-l1b-stock-kernel-api-ownership-mapping.md` with the
  pinned evidence, operation mapping, dependency ledger, sound/PWM and GPCLK
  conclusions, architecture matrix, ownership model, and feasibility result;
- `docs/reviews/phase-l1b-adversarial-assessment.md` with first-pass failures,
  reinjected corrections, repeated assertions, and the final assessment; and
- links/status updates in the phased plan and provenance record.

The first adversarial pass must assume that an exported symbol was mistaken for
an adequate ownership contract. Attempt to falsify every export, configuration,
DT, transaction-shape, sound-coexistence, clock-locking, architecture,
cancellation, lifetime, and per-platform claim. Search specifically for APIs
that are inline wrappers rather than exports, driver operations that cannot
express FIFO/DREQ or alternating destinations, shared resources hidden behind
per-channel claims, firmware paths invisible to arbitration, and impossible
32/64-bit combinations.

Re-inject every failed assertion into this prompt and execution record, repeat
the affected research, and repeat the assessment until no unresolved blocking
assertion remains. A clean assessment closes only L1B. The overall L1 exit gate
passes only if at least one credible stock-kernel design preserves required
behavior; otherwise record the precise blocked decision and the authority
needed to study an alternative.

## Exit report

Report files changed, exact checks and results, first-pass adversarial findings
and their resolution, final dependency/platform classifications, L1 gate
status, remaining validation, licensing/documentation impact, all prohibited
hardware/system activity not performed, and final Git publication state.
