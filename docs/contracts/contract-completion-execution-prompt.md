<!-- SPDX-License-Identifier: MIT -->

# Contract-completion execution prompt

## Objective

Complete and internally reconcile the BCM283x/BCM2711 DKMS contract set without
implementing functional kernel behavior. Correct the authority chain, route
freeze language, phase status, and next gate, then perform iterative
adversarial review until no unresolved contract inconsistency remains.

## Authorities

Read and reconcile, in order:

1. `AGENTS.md`;
2. WsprryPi's immutable
   `pre-pi5-gpio-dkms-feasibility-contract.md` at product commit
   `440628a97fd12b0743c3e34db1879c46a00295c4` and issue 413;
3. `docs/contracts/bcm-gpclk-dkms-module-contract.md`;
4. `docs/contracts/phased-plan.md`;
5. accepted decisions, the canonical UAPI, ABI contract, compatibility schema,
   licensing policy, and provenance record; and
6. issue 412 and `RP1-GPCLK-DKMS` only as shared precedent, never BCM product
   authority.

Stop on a conflict. Do not silently weaken the product contract.

## Required corrections

- Name issue 413 and the immutable Pre-Pi 5 contract as BCM product authority.
- Characterize issue 412 and RP1 only as reusable lifecycle/UAPI precedent.
- Reconcile the already frozen GPIO4=1 and GPIO20=2 ABI identities with the
  still-unimplemented and unqualified GPIO20 route.
- Replace the undefined “both corollary contracts” Phase 1 gate with named,
  existing evidence.
- Map repository phases explicitly to product phases L1-L5 and state actual
  progress without inferring completion from Phase 2A declarations.
- Replace the stale Phase 2A next gate with the next actual research-only
  feasibility slice.
- Reconcile the static-divider candidate with the product contract's required
  DMA/PWM ownership and preservation decision rule. Static execution must not
  silently become an adoption path unless evidence and the product authority
  permit it.
- Make the smallest consistent changes across README, contracts, decisions,
  compatibility/provenance records, evidence prompts, and the Phase 2A review.

## Boundaries

Documentation and contract changes only. Do not change UAPI bytes, schema
semantics, inert module behavior, WsprryPi, or RP1-GPCLK-DKMS unless an
objective contradiction makes a separately reviewed change unavoidable. Do
not build against downloaded headers, install/load/bind a module, apply an
overlay, access a target, change GPIO/clock/DMA/PWM state, transmit, or produce
RF. Do not stage, commit, push, publish, or alter an issue.

## Validation and iterative review

Run `make check`, documentation-link, SPDX, whitespace, UAPI identity, manifest
and inertness checks. Search for stale authority, proposed-route, corollary,
phase-status, and next-gate language. Compare the product contract, module
contract, phased plan, Decision 0002, UAPI ABI contract, canonical header, and
schema.

Perform a separate adversarial assessment attempting to falsify authority,
ownership, phase status, ABI freeze state, route availability, static-versus-
dither feasibility, safety boundaries, and next-gate truthfulness. Append each
objective finding below, reinject it into the affected contract, rerun checks,
and repeat until no unresolved finding remains.

## Reinjected findings

This section is append-only during execution. Each cycle records the finding,
resolution, and affected evidence.

### Cycle 1

1. **Authority drift:** README and the module contract treated issue 412/RP1
   as the product tracker and did not pin the actual WsprryPi contract.
   **Resolution:** issue 413 and the immutable product-contract commit are now
   authoritative; issue 412/RP1 are explicitly precedent only.
2. **Route-state contradiction:** several documents called GPIO20's value
   proposed or scheduled it before an interface freeze even though Decision
   0002 already froze GPIO4=1 and GPIO20=2. **Resolution:** the numeric identity
   is frozen while GPIO20 implementation, availability, compatibility, and
   qualification remain independently gated.
3. **False phase progress and stale next gate:** repository Phase 2/2A wording
   could be read as closing product work and repeated already completed
   declarations. **Resolution:** the plan now maps directly to product L1-L5,
   states L1 in progress and L2 only partially prepared, and names the remaining
   research-only L1 work.
4. **Decision-rule inversion:** static-divider-first guidance displaced issue
   413's favorable DMA/PWM waveform-preservation question. **Resolution:** the
   faithful dither path is the primary feasibility question; static division is
   a bounded alternative requiring equivalence evidence and explicit product
   authority before it can satisfy adoption criteria.
5. **Historical text presented as current:** intake documents still required
   an uninitialized repository and described settled ABI choices as unfrozen.
   **Resolution:** those records are explicitly historical, their later
   superseding decisions are linked, and current ABI dispositions are stated.
6. **Execution-limit ambiguity:** Decision 0002 described tick divider 511 as
   universal although static UAPI execution requires zero. **Resolution:** the
   decision now distinguishes static tick 0 from dither tick 511 without
   changing canonical UAPI bytes.

### Cycle 2

1. **Residual static-first architecture:** the historical artifact inventory,
   required-evidence list, and module architecture sketch still privileged or
   exclusively depicted static common-clock execution. **Resolution:** they now
   lead with the faithful kernel-owned DMA/PWM/GPCLK feasibility question,
   retain static division only as a conditional measured alternative, and show
   strategy-specific resources explicitly.
