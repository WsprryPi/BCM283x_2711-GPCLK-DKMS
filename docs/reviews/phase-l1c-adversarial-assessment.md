<!-- SPDX-License-Identifier: MIT -->

# Phase L1C adversarial assessment

Date: 2026-08-14
Reviewed artifact: [faithful dither feasibility](../research/phase-l1c-faithful-dither-feasibility.md)
Prompt: [Phase L1C execution prompt](../contracts/phase-l1c-faithful-dither-feasibility-prompt.md)

## Method

The review assumed the negative result followed from an incomplete DMAengine
search, that separate descriptors were confused with one destination, that
generic wrappers implied provider support, or that synchronous termination was
overstated as proof of clean peripheral drain.

It retraced the pinned BCM hook table, configuration capture, SG behavior,
cyclic links, virtual-descriptor queue, IRQ completion/successor start, memcpy,
reuse, OF xlate, 40-bit path, abort, termination return, and synchronization.
It compared those with read-only live provider symbols on current Pi 4 host
`wspr4`, then attempted every public preparation category.

## First-pass findings and reinjection

| Incomplete assertion | Reinjected correction |
| --- | --- |
| One channel configuration meant separate descriptors could not capture separate destinations. | Added the strongest construction: configuration is copied and consumed during each preparation, so destinations may differ. The next descriptor starts from the completion IRQ/software path, not a continuous hardware ring. |
| `dmaengine_terminate_sync()` proved clean bounded hardware drain. | Split bounded return/callback quiescence from peripheral cleanliness. BCM polls finitely, but may log/reset and still return zero; clean drain remains Conditional on target fault evidence. |
| Generic header searches sufficiently dismissed optional preparations. | Verified the provider registration table and current live symbols. BCM implements no interleaved, peripheral-vector, or immediate-data preparation hook. |
| Descriptor reuse might expose a mutable ring. | Reuse permits resubmission after completion; it exposes no private CB mutation and preserves completion boundaries. |
| DMA memcpy could be ignored. | Tested it: it has no PWM slave/DREQ contract, and aiming it at registers is arbitrary raw access, therefore Rejected. |
| A current kernel might invalidate the pinned conclusion. | Inspected `wspr4` at `6.18.39+rpt-rpi-v8`; configured frameworks and live preparation symbols corroborate the same narrow provider surface without proving qualification. |

These corrections were reinjected into the prompt and research record before
the repeated assessment.

## Repeated final assertions

| Assertion | Result |
| --- | --- |
| Pinned source and current target evidence remain distinct. | Pass |
| Every generic preparation shape is checked against BCM implementation. | Pass |
| SG varies only the memory side, not peripheral destination. | Pass |
| Multiple configurations are treated in their strongest form. | Pass |
| Virtual descriptor queuing is not called hardware CB chaining. | Pass |
| Coherent memory ownership is complete but not overstated. | Pass |
| DMA allocation is separate from PWM and GPCLK ownership. | Pass |
| Kernel relocation does not legitimize broad register manipulation. | Pass |
| Software quiescence is separate from observable clean hardware drain. | Pass |
| Cleanup releases only owned resources and protects file/callback lifetimes. | Pass |
| Capability availability follows the complete chain. | Pass |
| L1C closure is not presented as product-gate success. | Pass |
| `wspr4` and hardware scope remained read-only/non-operational. | Pass |

## Final assessment

**Pass for Phase L1C.** No unresolved blocking assertion remains in the
feasibility record. Adversarial alternatives strengthen the negative result:
separate descriptors can vary destinations only across an interrupt-driven
software boundary; optional generic hooks are not implemented; PWM pacing lacks
whole-peripheral ownership; and paced divider writes cannot participate in
`clk-bcm2835` locking.

The faithful dither capability remains unavailable. This is a completed
research determination, not a passed product adoption gate.
