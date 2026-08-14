<!-- SPDX-License-Identifier: MIT -->

# BCM GPCLK DKMS

> **Historical reference — negative feasibility result.** Phase L1 is closed.
> This repository is retained to preserve the contracts, evidence, inert
> skeleton, representative build records, and adversarial reviews that led to
> rejection of a stock-kernel DKMS replacement for BCM2835, BCM2836, BCM2837,
> and BCM2711. It is not an active implementation project or a supported
> installable module.

`BCM283x_2711-GPCLK-DKMS` investigated a stock-kernel, out-of-tree Linux module
for bounded control of Raspberry Pi BCM GPCLK0 resources on behalf of WsprryPi.

The project was created to investigate whether WsprryPi could replace its
legacy userspace mailbox, `/dev/mem`, fixed-DMA-channel, PWM-pacing, and raw
GPCLK register path on BCM2835, BCM2836, BCM2837, and BCM2711 Raspberry Pis
without distributing or maintaining a custom kernel. The investigation found
no acceptable path under that contract.

## Current status

The feasibility investigation ended with a **Reject** recommendation for
BCM2835, BCM2836, BCM2837, and BCM2711. The faithful PWM-DREQ divider-dither
design could not obtain the required transaction shape and exclusive ownership
through supported exported stock-kernel interfaces. The safer static
common-clock alternative did not preserve required transmission behavior:
representative 20 m WSPR tones and a 5 Hz keyed pair collapsed to single static
divider endpoints.

The inert skeleton compiled against identified Raspberry Pi ARM64 6.18.34 and
6.18.39 header flavors. Those results establish no more than
`Compatible-unqualified` build evidence. They do not establish a functional
module, target compatibility, cleanup, timing, transmission, or RF behavior.

Phase 2A public contracts and an inert kernel source skeleton remain preserved.
The canonical UAPI and compatibility-manifest schema are declarations only:
the skeleton registers no platform driver or device, exposes no ioctl
dispatcher, and performs no clock, DMA, pinctrl, device-tree, GPIO, or other
hardware operation. No device-tree overlay, DKMS package, installer, or
qualified GPIO output is implemented.

Nothing in this repository authorizes module installation, target
binding, system configuration, GPIO operation, transmission, or RF activity.

No DKMS package, supported release, migration path, or live capability will be
published from the completed investigation. Further work requires a new,
explicit product decision and feasibility contract; it must not infer approval
or qualification from this historical repository.

## Investigated scope

The proposed project boundary would have owned:

- the loadable BCM GPCLK kernel-module source;
- Kbuild and DKMS packaging;
- route-specific device-tree overlay sources;
- the canonical bounded and versioned UAPI;
- compatibility and provenance metadata;
- module signing, installation, update, rollback, removal, and diagnostics;
- kernel-header, lifecycle, static-contract, and target safety tests; and
- tagged source releases with checksums.

The initial feasibility route was GPIO4. GPIO20 remains only a separate frozen
administrative UAPI identity; no route implementation or qualification exists.
It was treated as a separate allowlisted route whose numeric UAPI identity was
frozen, but its pinctrl implementation, availability evidence, compatibility,
and qualification were never completed. Neither route inherits the other's
qualification.

## Project boundary

- [`WsprryPi/BCM283x_2711-GPCLK-DKMS`](https://github.com/WsprryPi/BCM283x_2711-GPCLK-DKMS)
  owns kernel-facing implementation and releases.
- [`WsprryPi/WSPR-Transmitter`](https://github.com/WsprryPi/WSPR-Transmitter)
  owns its userspace adapter and translation into the UAPI.
- [`WsprryPi/WsprryPi`](https://github.com/WsprryPi/WsprryPi) owns backend
  policy, configuration, scheduling, installer orchestration, operator
  workflow, and product qualification.

The projects coordinate through tagged artifacts, a canonical UAPI, explicit
compatibility manifests, and cross-repository checks. WsprryPi must not build
from this project's moving default branch.

See the [module engineering contract](docs/contracts/bcm-gpclk-dkms-module-contract.md),
the BCM product tracker in
[`WsprryPi/WsprryPi#413`](https://github.com/WsprryPi/WsprryPi/issues/413), and
the immutable WsprryPi
[Pre-Pi 5 GPIO DKMS Feasibility Contract](https://github.com/WsprryPi/WsprryPi/blob/440628a97fd12b0743c3e34db1879c46a00295c4/docs/research/pre-pi5-gpio-dkms-feasibility-contract.md).
Issue #412 and `RP1-GPCLK-DKMS` are shared design precedent, not the BCM
product authority.

Product Phase L1 is closed with a negative feasibility decision. Functional L2
and all target/live phases remain blocked. The final
[Phase L1E decision](docs/research/phase-l1e-representative-build-feasibility-decision.md)
and [independent adversarial assessment](docs/reviews/phase-l1e-adversarial-assessment.md)
record the controlling result. Earlier preparation is retained in the
[historical evidence index](docs/evidence/historical-evidence-index.md),
[source provenance policy](docs/development/provenance.md),
[UAPI conceptual baseline](docs/development/uapi-baseline.md),
[compatibility identities](docs/development/compatibility-identities.md), and
[historical artifact inventory](docs/development/historical-artifact-inventory.md).
The first architecture decision was to
[start a clean DKMS UAPI](docs/development/decisions/0001-clean-dkms-uapi.md).
The Phase 2A declaration choices are preserved in
[Decision 0002](docs/development/decisions/0002-phase2a-public-contracts.md),
and the exact bounded slice is preserved in the
[Phase 2A execution prompt](docs/contracts/phase2a-public-contracts-execution-prompt.md).

The canonical header is
[`include/uapi/linux/bcm_gpclk.h`](include/uapi/linux/bcm_gpclk.h). The strict,
deny-by-default compatibility format is
[`schema/bcm-gpclk-compatibility-manifest-v1.schema.json`](schema/bcm-gpclk-compatibility-manifest-v1.schema.json).
Run the offline historical contract suite with `make check`. Building the inert module
requires an explicitly supplied local kernel build directory, for example
`make KERNEL_BUILD=/path/to/kernel/build`; it is never installed or loaded by
the repository build.

## Safety model

The design is fail-closed. Unknown or unsupported kernel, hardware, device-tree,
resource, signing, route, capability, execution strategy, or cleanup states
must leave BCM283x/BCM2711 output
unavailable. It will not fall back to `/dev/mem`, raw userspace MMIO, a custom
kernel, or another physical transmitter backend.

The stock common-clock interfaces do not grant sole ownership of every clock
enable or exclude direct-MMIO interference. Cooperative kernel resource
ownership and explicit operator exclusions reduce risk but cannot prove the
absence of uncoordinated software. The legacy PWM-DREQ divider-dither ring is
not an implemented or available module capability.

## Licensing

Original project work is MIT licensed wherever that is practical. Kernel-facing
module source is dual-licensed under `GPL-2.0-only OR MIT`, and the module will
declare `MODULE_LICENSE("Dual MIT/GPL")`. Userspace-visible UAPI headers are
intended to use `(GPL-2.0-only WITH Linux-syscall-note) OR MIT`.

See [LICENSE.md](LICENSE.md) for the authoritative per-file policy. Third-party
or adapted material retains its original license and attribution.

## Historical-use guidance

Read [AGENTS.md](AGENTS.md) and the module contract before working in this
repository. The evidence may be used to understand why the proposed path was
rejected or to inform a newly authorized investigation. It must not be cited as
a supported module, product capability, or qualification result.

Any new development and validation must remain offline,
unprivileged, hardware-free, and safe to repeat unless an exact target action
is separately authorized.

Compilation demonstrates build compatibility only. It does not qualify module
loading, GPIO timing, coexistence, cleanup, transmission, RF behavior, or an
operator installation path.
