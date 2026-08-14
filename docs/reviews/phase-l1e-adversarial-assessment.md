<!-- SPDX-License-Identifier: MIT -->

# Phase L1E adversarial assessment

Date: 2026-08-14
Reviewed artifact: [representative build and feasibility decision](../research/phase-l1e-representative-build-feasibility-decision.md)
Prompt: [Phase L1E execution prompt](../contracts/phase-l1e-representative-build-feasibility-decision-prompt.md)

## Method

An independent reviewer inspected the authoritative contract, L1A-L1D records,
Kbuild and inert source, prompt, evidence, plan, and Git diff. The reviewer
assumed a generic ARM64 compile had been mislabeled as per-SoC proof, Pi 5
evidence had leaked into BCM scope, required build identities were incomplete,
an inert compile had been promoted above `Compatible-unqualified`, safety or
behavioral unknowns were hidden, or the conclusion had been softened despite a
failed exit gate. The reviewer made no repository edits.

## First-pass findings and reinjection

| Finding | Reinjected resolution |
| --- | --- |
| No durable independent L1E review existed while the plan claimed one. | Added this review, linked it from the evidence and phased plan, and retained review independence. |
| The decision did not explicitly disposition every behavior and exact-identity prerequisite required by its prompt. | Added a complete L1 matrix covering both strategies, all modes, timing/startup/cancellation/safe state, ownership/cleanup/security, and exact runtime/build identities. |
| L2 wording still said representative builds were absent and implied ordinary advancement after negative L1 closure. | Distinguished inert-declaration builds from functional-module builds and made L2 conditional on a new authorized feasibility gate. |
| Build identities lacked exact reproduction paths/commands and precise signature/config sources. | Added resolved header paths, build and inspection commands, checksum sources, compiler source, and unsigned-module interpretation. |
| Runtime page size was recorded once, not page-size configuration per header. | Added 4 KiB `rpi-v8` and 16 KiB `rpi-2712` configuration identities and separated them from the running-host observation. |

## Repeated-assessment findings and reinjection

| Finding | Reinjected resolution |
| --- | --- |
| The review record itself was still absent after the technical corrections. | Created this durable record with first-pass findings, corrections, repeated results, and final assertions. |
| Initial and final dirty state were not recorded. | Added a scoped Git-state statement: initially clean and synchronized; only L1E documentation/status files changed at exit; nothing staged, committed, pushed, published, or used to alter an issue. |

## Final assertions

| Assertion | Result |
| --- | --- |
| Source, kernel, config, compiler, architecture, page-size, symbol-version, vermagic, module, signature, and UAPI identities are reproducible and scoped. | Pass |
| `rpi-v8` build evidence is not called per-SoC or runtime evidence. | Pass |
| `rpi-2712` evidence remains an out-of-scope control and creates no BCM status. | Pass |
| Missing 32-bit evidence fails closed for earlier families. | Pass |
| No build result exceeds `Compatible-unqualified`. | Pass |
| Inert declarations are not mistaken for implemented ownership, lifetime, cleanup, or UAPI behavior. | Pass |
| Faithful dither fails its supported stock-kernel ownership/transaction prerequisite. | Pass |
| Static common-clock execution improves some safety properties but fails required representative transmission behavior. | Pass |
| QRSS/TONE and all timing, startup, cancellation, terminal, route, and exact-identity unknowns remain explicit. | Pass |
| Reject is supported independently for BCM2835, BCM2836, BCM2837, and BCM2711. | Pass |
| L2 and every target/live phase remain blocked; no prohibited operation occurred. | Pass |
| Documentation links, offline checks, and whitespace checks pass after reinjection. | Pass |

## Final assessment

**Pass for Phase L1E with a negative feasibility decision.** Every first-pass
and repeated-pass finding was reinjected, and the affected evidence was
reassessed. No unresolved assertion remains.

This validates the evidence and the rejection decision, not a functional
module or target behavior. The maximum positive build result remains
`Compatible-unqualified`. L1 closes negatively because neither candidate both
materially improves ownership, isolation, cleanup, and security and preserves
the required transmission behavior.
