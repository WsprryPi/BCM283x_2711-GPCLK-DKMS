<!-- SPDX-License-Identifier: MIT -->

# BCM GPCLK DKMS module engineering contract

Status: Phase 1 architectural authority
Project: [`WsprryPi/BCM283x_2711-GPCLK-DKMS`](https://github.com/WsprryPi/BCM283x_2711-GPCLK-DKMS)
Product tracker: [`WsprryPi/WsprryPi#412`](https://github.com/WsprryPi/WsprryPi/issues/412)
Product context: issue 412 and the sibling RP1 module establish the stock-kernel,
DKMS, fail-closed, and tight-seam direction; this document specializes that
direction for BCM283x/BCM2711 hardware.

## 1. Purpose and authority

This document translates the WsprryPi product contract into the engineering,
licensing, release, and evidence contract for the standalone kernel-module
project. It governs implementation inside `BCM283x_2711-GPCLK-DKMS`.

The WsprryPi contract remains authoritative for application behavior,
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

The first feasibility strategy is therefore finite static-divider transitions
through supported common-clock operations. High-rate PWM-DREQ divider
dithering remains unavailable until an exported, exclusively owned stock-kernel
path is demonstrated. The module must reject every conflict it can observe and
must never claim that a clean run proves the absence of competing software.

## 6. Component architecture

```text
WsprryPi planner and scheduler
             |
      bounded versioned UAPI
             |
     BCM283x_2711-GPCLK-DKMS module
             |          |
          pinctrl   common-clock
                         |
                stock clk-bcm2835 GPCLK0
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

The static-divider module must:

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

The numeric values remain proposed until the canonical UAPI is reviewed and
frozen. Once released, they are additive and must not be repurposed.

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
only that route's pinctrl mapping. GPIO4 is the Phase 2 feasibility route.
GPIO20 enters during Phase 3, after GPIO4 feasibility and before interfaces,
overlays, manifests, installation, or documentation are frozen.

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

1. contract and feasibility design;
2. GPIO4 clock-disabled prototype;
3. GPIO20 injection before interface freeze;
4. timing and separately controlled live qualification; and
5. packaging and operator enablement.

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

The next authorized slice should be offline-only Phase 2 foundation work:

- route-neutral source layout;
- additive canonical UAPI and capability contract;
- GPLv2/MIT SPDX enforcement and provenance checks;
- tagged-release compatibility-manifest schema;
- automated UAPI identity verification for the userspace consumer;
- exported-kernel-API adapter boundaries;
- portable lifecycle and validation tests;
- representative kernel-header builds; and
- a clock-disabled target test plan.

It stops before DKMS installation, module loading, binding, overlay application,
target system changes, GPIO operation, transmission, or RF activity.
