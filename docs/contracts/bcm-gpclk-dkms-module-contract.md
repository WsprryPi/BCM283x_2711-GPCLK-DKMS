<!-- SPDX-License-Identifier: MIT -->

# BCM GPCLK DKMS module engineering contract

Status: architectural authority; product Phase L1 closed with negative feasibility decision
Project: [`WsprryPi/BCM283x_2711-GPCLK-DKMS`](https://github.com/WsprryPi/BCM283x_2711-GPCLK-DKMS)
Product tracker: [`WsprryPi/WsprryPi#413`](https://github.com/WsprryPi/WsprryPi/issues/413)
Product contract: [Pre-Pi 5 GPIO DKMS Feasibility Contract at `440628a`](https://github.com/WsprryPi/WsprryPi/blob/440628a97fd12b0743c3e34db1879c46a00295c4/docs/research/pre-pi5-gpio-dkms-feasibility-contract.md)
Shared precedent: issue 412 and `RP1-GPCLK-DKMS` supply lifecycle, UAPI,
compatibility, and fail-closed patterns only; they are not BCM product
authority and do not supply BCM hardware facts.

## 1. Purpose and authority

This document translates the immutable WsprryPi Pre-Pi 5 product contract into the engineering,
licensing, release, and evidence contract for the standalone kernel-module
project. It governs implementation inside `BCM283x_2711-GPCLK-DKMS`.

The WsprryPi product contract remains authoritative for feasibility and
adoption criteria, application behavior,
operator-facing policy, integration, and product qualification. This document
is authoritative for module internals, the canonical UAPI, DKMS packaging,
overlays, module compatibility metadata, and module release artifacts. If the
contracts conflict, work stops until both repositories receive a reviewed,
coordinated amendment; neither contract silently overrides the other.

This contract does not authorize installation, loading, binding, system
changes, GPIO output, transmission, or RF activity. Each target phase requires
separately bounded authorization.

## 2. Intended deliverable

The deliverable is source for a stock-kernel-compatible out-of-tree Linux
module, normally compiled locally for the operator's installed kernel through
DKMS. It consumes rather than replaces the stock Raspberry Pi `clk-bcm2835`
provider. WsprryPi will not distribute or maintain a custom kernel for this
feature.

The release unit eventually includes:

- module source and Kbuild files;
- `dkms.conf` and source-install packaging;
- canonical versioned UAPI headers;
- route-specific or safely parameterized device-tree overlay sources and
  reviewed build artifacts;
- compatibility, provenance, and artifact-integrity metadata;
- module-signing, install, update, downgrade, rollback, removal, and diagnostic
  support;
- restrictive device-node policy; and
- test definitions and exact evidence for claimed compatibility.

No item in that list is currently implemented merely because this contract
exists.

## 3. Repository ownership

### This repository owns

- loadable kernel-module source;
- kernel-facing validation, state, lifetime, and cleanup logic;
- Kbuild and DKMS configuration;
- device-tree overlay sources and module-specific route binding;
- the canonical additive UAPI and capability identifiers;
- module compatibility identities and artifact provenance;
- kernel-header builds, static checks, KUnit or equivalent kernel tests, and
  clock-disabled module-lifetime tests;
- module signing and lifecycle tooling; and
- module-specific releases, security reports, and kernel-compatibility issues.

### `WsprryPi/WSPR-Transmitter` owns

- its userspace provider adapter;
- transmission planning and conversion into the bounded UAPI;
- application-side lifecycle and terminal-reason handling;
- compatibility checks against reported module capabilities; and
- adapter tests using fakes or mocks rather than embedded kernel source.

### `WsprryPi/WsprryPi` owns

- physical-backend selection and fail-closed product policy;
- persisted GPIO4/GPIO20 selection;
- scheduling and integration;
- installer orchestration for an explicitly compatible tagged module release;
- operator enrollment, warnings, diagnostics, support bundles, and recovery
  workflow; and
- product qualification and release decisions.

Repositories keep separate branches, reviews, commits, releases, issue
lifecycle, and qualification claims. This repository must not vendor
WsprryPi's application source, and WsprryPi must not vendor this complete
module source tree.

## 4. Licensing contract

The project owner intends original work to remain MIT-licensed wherever
practical without misrepresenting Linux kernel integration or imported GPL
material.

- Original module and kernel-facing source uses
  `SPDX-License-Identifier: GPL-2.0-only OR MIT`.
- The module declares `MODULE_LICENSE("Dual MIT/GPL")`.
- Original userspace-visible UAPI headers use
  `SPDX-License-Identifier: (GPL-2.0-only WITH Linux-syscall-note) OR MIT`.
- Independent original tools, tests, documentation, schemas, and metadata use
  `SPDX-License-Identifier: MIT`.
- Original device-tree sources use `GPL-2.0-only OR MIT` unless their actual
  derivation requires a narrower license.
- Imported or adapted code retains its upstream license and provenance. Linux
  kernel or other GPL-only material must not be relabeled MIT.

The SPDX identifier in each file is authoritative. `MODULE_LICENSE()` is
loader metadata, not a substitute for source licensing. See the root
`LICENSE.md` and included license texts.

## 5. Stock-kernel ownership and execution limitation

The legacy WsprryPi backend maps peripheral registers, programs DMA channel 0,
paces a private control-block ring from the PWM FIFO DREQ, and writes
`CM_GP0DIV` directly. Moving that code into a module without changing its
ownership model would not make it a supported stock-kernel design.

Specifically:

- exclusive-rate protection does not grant exclusive clock-enable ownership;
- clock prepare and enable counts are shared;
- no supported consumer API closes every race between clock-state inspection
  and output-route selection;
- direct divider writes bypass the stock clock driver's private register lock;
- the demonstrated DMAengine slave and cyclic interfaces configure one device
  address and do not reproduce the legacy alternating PWM-FIFO/GP0DIV ring;
- direct-MMIO software can bypass common-clock, pinctrl, and DMAengine
  arbitration.

The product contract requires a favorable adoption path to acquire suitable
DMA through a kernel ownership interface, obtain defensibly isolated PWM
pacing, coordinate GPCLK0, and preserve required waveform behavior. The
faithful PWM-DREQ divider-dither path is therefore the primary feasibility
question and remains unavailable until an exported, exclusively owned
stock-kernel path is demonstrated.

Finite static-divider transitions through supported common-clock operations
remain a bounded alternative to investigate because they could eliminate DMA
and PWM rather than own them. They cannot silently satisfy the product
contract: proceeding with that alternative requires evidence of behavioral
equivalence and an explicit product-contract interpretation or coordinated
amendment. Neither strategy is currently available for live output.

Phase L1C's [feasibility record](../research/phase-l1c-faithful-dither-feasibility.md)
and [adversarial assessment](../reviews/phase-l1c-adversarial-assessment.md)
close this supported-interface investigation with a negative result.
Separately configured BCM DMAengine descriptors can capture different
destinations, but the provider starts successors through the completion
interrupt/software path rather than hardware-linking one PWM-DREQ-paced ring.
The dither capability must remain unavailable unless a later reviewed
stock-kernel interface closes every ownership and transaction-shape gap.

Phase L1D's [static-divider analysis](../research/phase-l1d-static-divider-alternative.md)
and [adversarial assessment](../reviews/phase-l1d-adversarial-assessment.md)
show that the bounded alternative is not a silent escape from that result. At
the representative 20 m WSPR center, all four tones collapse to one static
12.12 endpoint under every evaluated nominal parent; the 5 Hz keyed fixture
also collapses. Some lower-frequency plans have distinct endpoints, but remain
behaviorally unqualified. Static capability must remain unavailable for live
product use until explicit product authority and exact L4 equivalence evidence
both exist.

Phase L1E's [representative build and feasibility decision](../research/phase-l1e-representative-build-feasibility-decision.md)
records clean inert-skeleton builds against locally installed Raspberry Pi
ARM64 6.18.34 and 6.18.39 headers. Those results are no higher than
`Compatible-unqualified`; they do not supply a feasible execution mechanism.
The complete L1 gate therefore closes negatively, with adoption rejected for
BCM2835, BCM2836, BCM2837, and BCM2711 under the current product contract.

## 6. Component architecture

```text
WsprryPi planner and scheduler
             |
      bounded versioned UAPI
             |
     BCM283x_2711-GPCLK-DKMS module
        |          |          |
     pinctrl   common-clock   DMA/PWM
                    |          |
             stock GPCLK0   required only for the
                            faithful dither strategy
```

The module owns:

- version, size, bounds, route, state, and capability validation;
- one userspace owner and generation at a time;
- finite kernel-owned event work and, only for a separately proven dither
  strategy, an exclusively allocated DMA channel;
- selected-route pinctrl states;
- supported clock preparation, rate protection, and balanced enable
  references;
- cancellation, bounded drain, completion, and cleanup;
- file, device, callback, unbind, and module lifetime; and
- stable terminal states and diagnostics.

The module must not expose arbitrary physical addresses, DMA-channel
selection, raw register access, unrestricted programs, or general-purpose
BCM283x/BCM2711 control to userspace.

## 7. Resource derivation and exported-API rule

Production dependencies must be supported exported kernel APIs for the exact
compatibility identity. Visibility in one kernel build does not make an
internal symbol a product contract. Kprobes and private-symbol discovery may
inform bounded research but are rejected as production dependencies.

If the conditional static-divider alternative is implemented, it must:

1. parse and validate its clock phandle and arguments;
2. require an allowlisted `brcm,bcm2835-cprman` or
   `brcm,bcm2711-cprman` provider and exactly `BCM2835_CLOCK_GP0`;
3. acquire GPCLK0 through the consumer clock phandle and exported common-clock
   APIs rather than mapping the CPRMAN register block;
4. validate the SoC family, model, kernel, device tree, overlay, route, source
   clock, and execution strategy against an exact compatibility identity;
5. use pinctrl states supplied by the bound route-specific overlay; and
6. reject every unexpected provider, clock argument, route, source rate,
   capability, startup state, or timing result.

`clk_get_rate()` is sufficient only for the static common-clock strategy's
reported rate. It is not proof of an exact direct-divider write. Any future
dither strategy requires a new reviewed resource-derivation, ownership,
pacing, readback, and cancellation contract before implementation.

## 8. Route contract

Stable conceptual route identities are:

```text
BCM_GPCLK_ROUTE_GPIO4  = 1
BCM_GPCLK_ROUTE_GPIO20 = 2
```

Decision 0002 and the canonical V1 UAPI freeze these numeric administrative
identities. They are additive and must not be repurposed. Freezing GPIO20's
identity does not implement its pinmux, overlay, availability, compatibility,
or qualification.

Requirements:

- only explicit allowlisted routes are accepted;
- arbitrary GPIO numbers are rejected;
- code, UAPI, diagnostics, and packaging remain route-neutral;
- a capability query reports the bound route and relevant compatibility
  identity;
- application selection must match the administratively bound route;
- route changes are rejected while acquired, running, or draining;
- one route must not reserve the other without reviewed target evidence; and
- GPIO4 and GPIO20 have independent compatibility and qualification records.

The preferred boundary is one selected route per boot/admin overlay, exposing
only that route's pinctrl mapping. GPIO4 is the initial L1/L2 feasibility route.
GPIO20 implementation is a later, independently gated route task; its already
frozen numeric identity does not imply availability or qualification.

## 9. UAPI contract

The project starts a clean DKMS ABI under
[Decision 0001](../development/decisions/0001-clean-dkms-uapi.md). Historical
ioctl numbers and layouts are evidence rather than compatibility obligations;
no legacy dispatcher is part of the initial design.

The UAPI is bounded, versioned, additive, route-neutral, and canonical in this
repository. It includes:

- explicit API version and structure-size validation;
- capability and compatibility identity reporting;
- bounded tone/event tables and duration limits;
- single-owner acquisition and release;
- generation identifiers and stale-generation rejection;
- idle, running, draining, complete, and failed states;
- explicit STOP and RELEASE operations; and
- stable terminal-reason identifiers.

Released fields, values, flags, states, sizes, offsets, and meanings are never
silently reused. Reserved fields remain reserved until an additive reviewed
revision assigns them.

If `WSPR-Transmitter` requires a compatibility copy, CI must compare the
selected release's header bytes and semantic identity, including versions,
ioctls, sizes, offsets, flags, states, reasons, and capabilities. Any mismatch
fails; it is never normalized silently.

## 10. Lifetime and cancellation

The implementation explicitly protects:

- module versus open descriptor;
- platform device versus open descriptor;
- active generation versus owner close or process death;
- timer/work/DMA callback versus terminal generation;
- unbind or overlay removal versus active work; and
- managed resource lifetime versus provider-object lifetime.

The module owner field alone does not make platform unbind safe. Removal needs
a dead state, misc-device deregistration, synchronous hardware quiescence, and
reference-counted object lifetime until every open descriptor closes.

Cancellation uses a bounded no-successor model whose exact unit depends on the
advertised execution strategy:

1. latch STOP or failure;
2. prevent a successor descriptor;
3. permit at most the defined finite current transition or descriptor to drain;
4. stop pending timer/work and, when applicable, pacing and DMA in validated
   order;
5. restore clock state through supported common-clock operations;
6. place the selected pin in its defined safe state; and
7. publish exactly one terminal reason.

Cleanup releases only resources acquired by this module. It must not overwrite
another consumer's later state using an earlier snapshot.

## 11. Compatibility contract

States are:

- `Qualified`: the exact model, kernel identity, device tree, route, module,
  mode, timing, cleanup, recovery, and RF evidence passed;
- `Experimental`: clock-disabled gates passed and an administrator explicitly
  accepts residual coexistence risk;
- `Compatible-unqualified`: build and identity checks pass, but live output is
  disabled;
- `Unavailable`: required headers, APIs, build, signature, resource, overlay,
  or hardware contract is absent; and
- `Rejected`: a known unsafe layout, conflict, startup state, self-test,
  cleanup, or compatibility result exists.

A successful build never promotes beyond `Compatible-unqualified`. Unknown
kernel, device-tree, overlay, module, or relevant firmware identities demote a
combination unless an explicit compatibility rule covers them. Cleanup failure
latches `Rejected` until remediated. Only complete recorded evidence can mark
an exact combination `Qualified`.

## 12. DKMS, signing, and release contract

DKMS builds the module locally for each installed kernel. GLIBC is not the
controlling compatibility boundary; headers, kernel configuration, exported
symbols, compiler expectations, architecture, vermagic, module ABI, signing,
device tree, firmware, and runtime behavior are.

Kernel updates may trigger a rebuild. Build success does not preserve
qualification automatically. Build, signing, or load failure leaves the module
unavailable and must not select another physical backend.

Strict module-signing systems require a documented trusted local signing and
key-enrollment workflow. A valid signature demonstrates provenance and load
eligibility, not behavioral safety.

Every consumable release must be tagged and include:

- exact source and UAPI versions;
- cryptographic checksums and artifact provenance;
- supported build identities and explicit exclusions;
- compatibility-state implications;
- installation, rollback, and complete-removal instructions; and
- security and behavioral release notes.

WsprryPi consumes only an explicitly allowed release artifact through its
compatibility manifest. Module publication precedes the dependent WsprryPi
release, which records the allowed module/UAPI range and exact artifact
identity.

## 13. Security and operator responsibility

- The device node is root-owned and restrictive, normally mode `0600`.
- Only one process owns an acquired generation.
- Live output defaults disabled.
- Experimental operation requires durable explicit administrator acceptance.
- Installation must not silently blacklist or disable unrelated drivers.
- Known resource conflicts are diagnosed and rejected where possible.
- Runtime overlay removal is unsupported until removal lifetime is proven.
- Operators must exclude uncoordinated software that manipulates BCM GPCLK0,
  the selected pinmux, and any execution-strategy resources through direct
  MMIO or uncoordinated kernel consumers.

Warnings must describe the limits of conflict detection. They are not a
substitute for technical ownership and cannot promise safe cohabitation.

## 14. Failure-test minimum

At minimum, test:

- unsupported provider, compatible, clock ID, resource, or offset;
- arithmetic overflow and invalid divider/rate conversion;
- unavailable timer/work resource, pinctrl state, or clock;
- selected pin or GPCLK0 rate already claimed;
- GPCLK0 initially enabled or retained by another consumer;
- every allocation, mapping, preparation, and submission failure point;
- cancellation at every transition or descriptor boundary;
- stale callbacks after completion, failure, and owner loss;
- invalid UAPI version, size, route, state, duration, and table bounds;
- process death, descriptor close, unbind, and removal while open or active;
- prohibited overlay removal;
- signing rejection and DKMS build/install failure;
- kernel upgrade and downgrade;
- cleanup or readback failure; and
- direct-MMIO interference as explicitly not exhaustively detectable.

Every test defines expected terminal reason, maximum residual activity, final
pin and clock state, owned-resource release, retained failure latch, and exact
evidence identity.

## 15. Phased execution and gates

The authoritative sequence is maintained in the repository's
[phased plan](./phased-plan.md):

1. L1 research and feasibility decision;
2. L2 offline prototype and deterministic tests;
3. L3 clock-disabled target loading and lifecycle evidence;
4. L4 controlled timing, waveform, cleanup, and RF qualification; and
5. L5 migration, packaging, rollback, and operator enablement.

Offline work may implement portions of later phases but cannot close a target
gate without its required target evidence. Module binding requires explicit
authorization even while output remains disabled. Phase 4 inherently requires
separate GPIO and RF authorization.

## 16. Adversarial review rule

At every phase exit, conduct a separate assessment attempting to falsify:

- exported API availability and stability;
- provider, clock argument, source-rate, execution-strategy, and optional DMA
  identity;
- claimed ownership and absence of conflicts;
- clock prepare, enable, rate, restoration, and readback assumptions;
- route isolation and GPIO20 independence;
- UAPI bounds, additive compatibility, and cross-repository identity;
- cancellation, callback, cleanup, unbind, and open-file lifetime;
- signing, DKMS, update, rollback, and removal safety;
- release provenance and manifest integrity; and
- every compatibility and qualification claim.

Inject each failed assertion into the phase specification and repeat affected
work. A passing review validates only the evidence actually examined; it does
not qualify untested hardware behavior.

## 17. Persistent non-goals

- No maintained custom kernel.
- No replacement of the stock `clk-bcm2835` provider through DKMS.
- No `/dev/mem`, raw userspace MMIO, or private-symbol production dependency.
- No complete exclusion claim against direct-MMIO or hostile kernel software.
- No arbitrary GPIO routing.
- No qualification inferred from build success or another route/kernel.
- No automatic fallback to another physical transmitter backend.
- No raw transplant of the existing mailbox/DMA/PWM/MMIO backend into kernel
  space.
- No claim that the legacy dither strategy is available through DMAengine
  until the alternating-destination pacing and ownership problem is proven.
- No live GPIO, transmission, or RF work without separately bounded
  authorization.

## 18. Next implementation gate

The next actual slice is product Phase L1 source and kernel-interface
feasibility research. It must remain offline and read-only with respect to
targets and must:

- decompose every legacy DMA0, PWM, GPCLK0, GPIO, pad, mailbox, and cleanup
  operation;
- identify exact exported DMAengine, PWM, pinctrl, common-clock, coherent-DMA,
  timer/work, and lifetime mechanisms for BCM2835, BCM2836, BCM2837, and
  BCM2711 on supported 32-bit and 64-bit kernels;
- classify ownership strength and conflicts for each resource, including
  `snd_bcm2835` and other PWM/audio consumers;
- determine whether an exported interface can reproduce the alternating
  PWM-FIFO/GP0DIV pacing path without broad uncoordinated register access;
- calculate static-divider frequency and timing error across intended modes as
  a separately labeled alternative, without treating it as adopted;
- build the inert skeleton against explicitly identified representative local
  kernel headers when available; and
- produce an evidence-backed `Adopt`, `Adopt for selected platforms`, `Retain
  as experimental`, or `Reject` feasibility recommendation per platform.

The L1 exit gate is at least one credible stock-kernel design that could
materially reduce direct peripheral access while preserving required behavior.
This slice stops before functional resource acquisition, DKMS installation,
module loading or binding, overlay application, target-system changes, GPIO or
clock output, transmission, or RF activity.
