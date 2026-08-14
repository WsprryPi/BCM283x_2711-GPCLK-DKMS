<!-- SPDX-License-Identifier: MIT -->

# Source provenance and reuse policy

## Foundation origin

The repository foundation was adapted on 2026-08-14 from the local
`WsprryPi/RP1-GPCLK-DKMS` project snapshot. That sibling repository supplied
the organizational pattern, licensing policy, bounded UAPI lifecycle model,
manifest structure, inert kernel skeleton, test harness, phase gates, and
review discipline. RP1 hardware claims were not intentionally adopted as BCM
facts; BCM-specific contracts must be independently reviewed and evidenced.

The source snapshot was dirty and included in-progress Phase 2A work. It was
used read-only and was not modified, staged, or committed by this preparation.
The destination records this origin so later Git history does not imply an
independent clean-room creation of the common infrastructure.

## Inspected BCM sources

| Repository | Inspection identity | Use |
| --- | --- | --- |
| `WsprryPi/WsprryPi` | `d50dbf9447cdf72e49f8e94278516c6a08313ca6` | Product policy, historical qualification, and integration boundary. |
| `WsprryPi/WSPR-Transmitter` | `747db7e5f8b857c432eb96b05e74944de6b58940` | Legacy BCM mailbox/DMA/PWM/GPCLK behavior and tests. |
| `WsprryPi/Mailbox` | `73943ec32448715a098b784368b74b6e315c2fcc` | Legacy allocation and mapping dependency to remove. |
| Raspberry Pi Linux | `rpi-6.12.y` at `f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea` | Phase L1B stock `clk-bcm2835`, BCM DMAengine, PWM, pinctrl, sound, configuration, device-tree, timing, and lifetime interface evidence. This source identity is not build or target qualification. |
| `wspr4` stock kernel | Pi 4/BCM2711, Debian package `1:6.18.39-1+rpt1`, kernel `6.18.39+rpt-rpi-v8`, inspected 2026-08-14 | Phase L1C read-only corroboration of configuration, DT identity, and live BCM DMA provider symbols. No source, build, runtime-operation, cleanup, timing, or RF qualification is inferred. |

Inspection identities show what was reviewed, not qualification.

Phase L1D reused the pinned Linux clock-provider source and immutable legacy
backend only for formulas, provider semantics, and waveform comparison. Its
frequency table is original deterministic analysis; it copied no kernel or
legacy implementation code. `wspr4` was not needed or contacted for L1D.

## Licensing policy

- Infrastructure adapted from the sibling project retains its file-level SPDX
  identifiers and common authorship basis.
- Original kernel-facing work uses `GPL-2.0-only OR MIT`.
- Original UAPI uses
  `(GPL-2.0-only WITH Linux-syscall-note) OR MIT`.
- Independent tools, schemas, fixtures, and documentation use MIT.
- Linux-derived material retains its upstream license and notices.
- Legacy WSPR-Transmitter and Mailbox source is reference material; no
  implementation fragment is copied without recording source path, commit,
  marking, destination, and resulting license here.

## Safe conceptual reuse

Bounded validation, single ownership, lease-scoped generations, finite work,
no-successor cancellation, terminal states, compatibility states, manifest
gating, and adversarial tests may be shared semantically with the RP1 project.
BCM clock geometry, pinctrl, DMA, timing, cleanup, and qualification are not
shared facts.

## Current implementation provenance

The UAPI, schema, Kbuild/source skeleton, tests, and documentation were adapted
from the sibling Phase 2A infrastructure and renamed for this project. The
kernel skeleton remains inert and contains no BCM hardware implementation.
BCM-specific values presently declared—12 fractional bits, ioctl namespace,
provider identities, SoC identities, and separate static/dither capabilities—
were added during this preparation and remain subject to the repository's phase
gates and the issue 413 product feasibility contract.
