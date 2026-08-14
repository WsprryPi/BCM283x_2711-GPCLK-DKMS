<!-- SPDX-License-Identifier: MIT -->

# Phase L1A legacy-operation decomposition execution prompt

Status: executed; see the linked execution record and adversarial assessment
Date: 2026-08-14
Scope: offline source analysis only

## Objective

Produce an exhaustive, source-addressable decomposition of the existing
BCM283x/BCM2711 WsprryPi GPIO backend before selecting any replacement kernel
mechanism. Inventory every DMA0, PWM, GPCLK0, GPIO, pad, mailbox, allocation,
startup, cancellation, recovery, and cleanup operation. For each operation,
state its behavioral purpose, ordering dependency, assumed owner, ownership
strength, failure behavior, and whether it expresses required waveform behavior
or only a historical implementation choice.

Record immutable source provenance. Do not implement, compile, install, load,
bind, configure, or exercise anything. Do not access a target, `/dev/vcio`,
`/dev/mem`, GPIO, clocks, DMA, PWM, a transmitter, or RF equipment.

## Authorities and immutable inputs

Read these in order:

1. The repository `AGENTS.md` and
   `docs/contracts/bcm-gpclk-dkms-module-contract.md`.
2. The immutable WsprryPi product contract at parent commit
   `440628a97fd12b0743c3e34db1879c46a00295c4`.
3. The historical WsprryPi parent at
   `d50dbf9447cdf72e49f8e94278516c6a08313ca6`, whose gitlinks identify:
   - `WSPR-Transmitter` at
     `747db7e5f8b857c432eb96b05e74944de6b58940`; and
   - `Mailbox` at `73943ec32448715a098b784368b74b6e315c2fcc`.
4. At those exact child commits, inspect at minimum:
   - `src/wspr_transmit_backend_rpi.cpp` and `.hpp`;
   - startup-quiesce implementation and tests;
   - backend/startup contract tests that assert hardware-facing semantics;
   - `Mailbox/src/mailbox.cpp`, `.hpp`, and `bcm_model.hpp`; and
   - relevant parent qualification records only to distinguish observed
     waveform requirements from implementation mechanics.

Never substitute a working-tree file or a moving branch for an immutable blob.
Use commit-qualified GitHub blob URLs, commit:path identities, and source line
ranges. Record the child gitlinks from the parent tree so the three identities
form one reproducible source set.

## Required method

1. Establish and record the destination Git state without changing it.
2. Verify every named Git object and both parent gitlinks locally.
3. Enumerate direct hardware and system operations by searching the immutable
   blobs for register access, mailbox calls, mapping, allocation, DMA control
   block mutation, sleeps/polls, thread lifecycle, stop checks, and cleanup.
4. Trace each public lifecycle entry through all helper calls. Cover normal
   startup, fresh-process quiesce, preparation, configuration, output enable,
   finite symbols, indefinite tones, stop, exception unwinding, watchdog fault,
   automatic recovery, explicit cleanup, and destruction.
5. Assign stable operation identifiers grouped by resource. Multiple writes in
   a required sequence remain individually visible; repeated instances may be
   grouped only when their addresses, values, purposes, ownership assumption,
   and failure semantics are identical.
6. For each item record:
   - exact source and lines;
   - operation and ordering;
   - behavioral purpose;
   - assumed pre-state and owner;
   - resulting state and cleanup counterpart;
   - stop/error behavior;
   - classification: `Required behavior`, `Conditional behavior`,
     `Historical mechanism`, `Safety intent`, or `Unresolved`.
7. Separately state required waveform behavior without naming a replacement
   API. At minimum examine tone frequency/spacing, fractional-divider behavior,
   dither proportions and cadence, symbol duration, RF gating, route, drive
   strength, startup quiescence, bounded cancellation, readback, and terminal
   safe state. Do not promote historical constants or algorithms to requirements
   unless the product contract or qualification evidence actually requires
   them.
8. Identify ownership assumptions explicitly. Snapshot-and-restore is not proof
   of ownership; a fixed channel number is not allocation; direct mapping is not
   arbitration; a warning or startup reset is not isolation.
9. Audit partial acquisition and every exit edge. Note resources that can remain
   acquired or altered when a later step fails, including conditions that gate
   cleanup.
10. Record uncertainties as findings. Do not infer register semantics,
    exclusivity, qualification, or replacement feasibility beyond the sources.

## Deliverables and acceptance gate

Create:

- `docs/research/phase-l1a-legacy-operation-decomposition.md` containing the
  immutable source set, lifecycle map, exhaustive operation inventory,
  ownership findings, behavior/mechanism separation, and unresolved questions;
- `docs/reviews/phase-l1a-adversarial-assessment.md` testing completeness,
  source identity, classification, ownership, partial-failure analysis, and
  scope compliance; and
- links from the phased plan to both records.

The first adversarial pass must assume the inventory is incomplete. Search for
uncatalogued accesses, test-only expectations, indirect mailbox behavior,
whole-register effects, missing inverse operations, destructor gaps, and
misclassified waveform properties. Re-inject every finding into this prompt's
requirements and execution record, then repeat affected checks. Completion is
allowed only when the final assessment has no unresolved blocking assertion.

Report exact documentation checks, Git state, and explicit confirmation that no
implementation, build, target, hardware, GPIO, transmission, or RF action was
performed. Do not stage, commit, push, publish, or change issue state.
