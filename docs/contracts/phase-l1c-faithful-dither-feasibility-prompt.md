<!-- SPDX-License-Identifier: MIT -->

# Phase L1C faithful dither feasibility execution prompt

Status: executed; see the linked execution record and adversarial assessment
Date: 2026-08-14
Scope: supported-interface feasibility and read-only target inspection

## Objective

Determine whether supported stock-kernel interfaces can faithfully reproduce
the legacy PWM-DREQ-paced DMA sequence that alternates writes to the PWM FIFO
and `CM_GP0DIV`. Prove or falsify the complete ownership path: DMA allocation,
DT request routing, coherent-memory ownership and address translation,
uninterrupted pacing, PWM FIFO/DREQ isolation, GPCLK0 provider coordination,
cancellation, bounded drain, callback quiescence, and cleanup.

Reject any proposal that merely moves broad or uncoordinated register access
from privileged userspace into a kernel module. Keep
`BCM_GPCLK_CAP_DITHER` unavailable unless every essential link has a supported,
credible ownership contract and preserves the legacy timing relationship
without bypassing provider arbitration or private locking.

## Authorities and evidence

Read and apply, in order:

1. `AGENTS.md` and the BCM GPCLK DKMS module engineering contract.
2. WsprryPi issue 413 and the immutable Pre-Pi 5 GPIO DKMS Feasibility
   Contract at `440628a97fd12b0743c3e34db1879c46a00295c4`.
3. Phase L1A's legacy decomposition and Phase L1B's exported-API mapping,
   including both adversarial assessments.
4. Raspberry Pi Linux `rpi-6.12.y` at immutable commit
   `f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea`. Inspect provider source, not
   only generic headers or documentation.
5. A current supported Pi 4 stock-kernel snapshot when available. Record exact
   model, SoC, kernel package, architecture, configuration, DT identity, and
   live symbols. This corroborates source; it is not qualification.

Use immutable source links. Distinguish wrappers, exports, provider hooks,
configuration, live symbols, transaction shape, ownership, and qualification.
Record absence as a named search result.

## Required analysis

1. Define the minimum faithful transaction: a finite or cyclic hardware
   sequence where PWM FIFO consumption supplies continuous DREQ pacing and
   GP0DIV writes occur at predetermined slots without CPU scheduling gaps.
2. Trace `dma_request_chan()` through OF xlate. Prove channel exclusivity,
   DREQ selection, controller identity, channel masks, release, and BCM2711
   40-bit differences. Channel ownership is not peripheral ownership.
3. Audit slave-single, slave-SG, cyclic, interleaved, peripheral-vector,
   immediate-data, memcpy, descriptor reuse, dependency chaining, and multiple
   queued descriptors. For each, prove the BCM provider hook, destination
   capture, hardware linking or software start, DREQ behavior, and ability to
   alternate destinations.
4. Attempt the strongest multi-descriptor construction: configure and prepare
   one destination, reconfigure and prepare another, submit both, and issue
   pending. Reject it as faithful if a completion IRQ, callback, tasklet,
   workqueue, or scheduler boundary replaces one continuous hardware ring.
5. Prove coherent-memory ownership: mapping device, mask, returned DMA address,
   allocation/free symmetry, immutability, and safe-free point. Reject mailbox
   allocation, manufactured bus aliases, client hardware CBs, and mutation of
   provider-owned descriptors.
6. Prove PWM pacing ownership for the whole shared FIFO, serializer, DREQ,
   thresholds, range, clock, status, and cross-channel effects. Trace firmware
   analog audio and non-framework consumers. A logical PWM channel lease is
   insufficient.
7. Prove that DREQ-timed GP0DIV updates participate in `clk-bcm2835`'s private
   lock and state. Reject direct CPU/DMA writes, CPRMAN mapping, kprobes,
   private-symbol lookup, or a duplicate clock provider.
8. Trace `dmaengine_terminate_async()`, `dmaengine_synchronize()`,
   `dmaengine_terminate_sync()`, and the BCM abort path. Record context rules,
   callback restrictions, hardware poll bounds, outstanding transactions,
   error observability, descriptor disposal, and callback quiescence.
9. Define cleanup: latch no successor and advance generation; synchronously
   terminate DMA; prove callbacks stopped; release only owned PWM, pinctrl,
   clock, channel, and coherent-memory state; retain the dead device object
   until open files and callbacks release references. Never restore stale
   whole-register snapshots.
10. Classify each dependency `Supported`, `Conditional`, `Unavailable`, or
    `Rejected`, with ownership strength separate. One essential unavailable or
    rejected link makes the complete capability unavailable.
11. Use `wspr4` only for bounded read-only evidence. Do not install/load/bind
    modules, apply overlays, request DMA, access device nodes, alter GPIO/pads/
    clocks/PWM, stop services, reboot, transmit, or perform RF activity.

## Mandatory falsification questions

- Can SG vary the peripheral destination or only memory addresses?
- Can separately configured descriptors be hardware-linked without a CPU
  completion boundary?
- Does BCM implement optional generic interleaved, vector, immediate, or repeat
  hooks?
- Can memcpy use PWM DREQ without becoming arbitrary register access?
- Does descriptor reuse expose safe in-flight CB mutation?
- Does channel/DREQ allocation grant PWM FIFO or CPRMAN ownership?
- Can firmware audio be excluded by kernel arbitration?
- Can GP0DIV writes participate in the clock provider's private lock?
- Can bounded termination return success without proof of clean drain?
- Can unbind, release, or process death race callbacks or managed teardown?

## Deliverables and exit gate

Create the L1C research record and adversarial assessment, then update the
phased plan, engineering contract, compatibility identities, and provenance.
The research record must include dependency proofs, transaction-shape attempts,
cancellation/drain analysis, cleanup/lifetime, target corroboration, rejected
designs, skipped checks, and a binary capability decision.

The first adversarial pass must assume a generic DMA shape was overlooked,
descriptor queuing was mistaken for hardware chaining, termination was
overstated, or channel allocation was confused with peripheral ownership.
Reinject every failed assertion here and into the execution record, repeat the
affected research, and reassess until no unresolved blocking assertion remains.

L1C passes when its determination withstands review. The overall L1/product
gate passes only if the entire faithful path is credible. A proven negative
closes L1C while leaving dither unavailable and L1 blocked.

Report changed files, exact checks, target evidence, first-pass findings and
resolutions, decisions, skipped validation, licensing impact, prohibited work
not performed, and Git commit/push state.
