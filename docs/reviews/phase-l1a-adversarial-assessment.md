<!-- SPDX-License-Identifier: MIT -->

# Phase L1A adversarial assessment

Date: 2026-08-14
Reviewed artifact: [legacy-operation decomposition](../research/phase-l1a-legacy-operation-decomposition.md)
Prompt: [Phase L1A execution prompt](../contracts/phase-l1a-legacy-operation-decomposition-prompt.md)

## Method

The review assumed the first inventory was incomplete. It independently traced
construction/destruction, fresh and mapped startup quiesce, prepare/configure,
tone and finite-symbol execution, cooperative stop, exception unwinding,
watchdog recovery, and explicit cleanup at immutable `WSPR-Transmitter`
`747db7e5f8b857c432eb96b05e74944de6b58940`. It separately searched that blob
for every `access_bus_address`, DMA register dereference, PWM/clock/GPIO/pad
constant, mailbox call, allocation/map/unmap, control-block field mutation,
stop check, and cleanup gate. Mailbox calls were followed into immutable
`Mailbox` `73943ec32448715a098b784368b74b6e315c2fcc`.

## First-pass findings and reinjection

| Assertion that failed | Reinjected correction |
| --- | --- |
| Every changed resource had an inverse operation. | Added P01/P05 and A01: PWM clock-manager and pad-bank state are not saved/restored. |
| Cleanup covered every acquisition edge. | Added L06/L08: `dma_setup_done_` is set late, so mailbox/peripheral/pool partial failures are not transactionally covered. |
| Destruction was equivalent to cleanup. | Added L07: destructor stops threads only. |
| Snapshot restoration was conservative. | Added C05/G03/P05: whole-register stale restoration affects unrelated/intervening owners, and PWM status semantics need authoritative review. |
| Stop directly quiesced hardware. | Added D07/L03/L04: stop is cooperative and depends on unwind through the execution guard. |
| DMA CB rewrite avoided all active hardware state. | Added D05 finding: current-CB comparison does not prove absence of prefetch. |
| Clock disable proved a terminal stopped clock. | Added C04: the final post-KILL poll result is ignored. |
| Cleanup success was observable. | Added L09: unconditional success plus `noexcept` cannot report a partial failure. |
| Mailbox allocation was the only hidden system dependency. | Expanded M01-M04 to cover global `/dev/vcio`, `/dev/mem`, DT fallback, CPU revision, flags, and mapping semantics. |
| Historical dither constants were waveform requirements. | Reclassified exact ring size, lead, PWM configuration, priorities, block size, and randomization as historical pending equivalence evidence. |

The prompt now explicitly requires searches for missing inverse operations,
whole-register effects, destructor gaps, partial acquisition, indirect mailbox
behavior, and misclassified waveform properties. The execution record contains
each correction above.

## Final assertions

| Assertion | Result | Evidence |
| --- | --- | --- |
| Source provenance is immutable and internally consistent. | Pass | Parent `d50dbf9` tree records the exact WSPR-Transmitter and Mailbox gitlinks; all three objects were locally verified. |
| Every requested resource family is covered. | Pass | M01-M09, D01-D10, P01-P05, C01-C05, G01-G03, A01, and L01-L09 cover mailbox/allocation, DMA0, PWM, GPCLK0, GPIO, pads, startup, cancellation/recovery, and cleanup. |
| Direct and indirect operations are distinguished. | Pass | Backend MMIO/control-block operations and Mailbox ioctl/map behavior have separate entries. |
| Behavioral purpose and ownership assumptions are explicit. | Pass | Every operation row contains both; the ownership conclusion rejects access/snapshot as proof of ownership. |
| Required behavior is separated from implementation. | Pass | The dedicated behavior section preserves observable frequency, timing, gating, route, drive, cancellation, and safe-state properties while labeling exact legacy mechanisms historical. |
| Failure and partial-cleanup edges are represented. | Pass | D07, C04, L03-L09 and findings 2-10 record the uncovered or weak edges without claiming they are fixed. |
| The record avoids a feasibility/adoption claim. | Pass | It stops before exported-interface mapping and makes no platform recommendation. |
| Licensing/provenance claims are bounded. | Pass | Legacy MIT sources are reference-only; no code was copied or relicensed. |
| Scope remained documentation-only. | Pass | No build, executable test, target/device access, module/DKMS action, GPIO, clock, DMA, PWM, transmission, or RF work occurred. |

## Final assessment

**Pass.** No unresolved blocking assertion remains for Phase L1A's
decomposition scope. The surfaced ownership and lifecycle weaknesses are
resolved as inventory findings and later design constraints; they are not
implementation defects repaired in this phase. Phase L1A does not pass the
overall L1 feasibility exit gate. The next separately authorized slice is the
exact exported-kernel-interface and ownership mapping for these operations.
