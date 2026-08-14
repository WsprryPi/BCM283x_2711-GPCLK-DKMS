<!-- SPDX-License-Identifier: MIT -->

# Phase L1E representative build and feasibility decision

Date: 2026-08-14
Prompt: [Phase L1E execution prompt](../contracts/phase-l1e-representative-build-feasibility-decision-prompt.md)

## Outcome

**L1 does not pass. Reject adoption on BCM2835, BCM2836, BCM2837, and
BCM2711.** The inert skeleton builds cleanly against locally installed
Raspberry Pi ARM64 `rpi-v8` 6.18.34 and 6.18.39 headers. Those successes are
`Compatible-unqualified` build evidence only. They do not repair the L1C
faithful-dither ownership/transaction failure or L1D's required-behavior
failure of the static alternative.

No credible stock-kernel design currently both materially improves ownership,
isolation, cleanup, and security and preserves required transmission behavior.
Functional L2 and every target/live phase therefore remain blocked.

## Reviewed source identity

| Item | Identity |
| --- | --- |
| Branch / commit | `main` / `ec4250314a4cf65716822e22fda3ef502a044689` |
| Tracked-source archive SHA-256 | `58ec96431c16d83081d82c804c31dc36f1276deb1f146a5607822c9acb046167` |
| Module | `bcm_gpclk_dkms`; inert Phase 2A skeleton; no device registered |
| Source license / loader declaration | `GPL-2.0-only OR MIT` / `Dual MIT/GPL` |
| UAPI | ABI `1`; header SHA-256 `ed2e29c48a4ffc8deee71d575d2e29358c4efe7286fdf4dcea2766a935f9bb67` |
| Identity-lock file SHA-256 | `6d14f14906b44e69bd4bd50ad1e01caee29c63abedbb48487f36936612bd697a` |

The build input was a `git archive` of that commit. Later documentation edits
were not included in the module build and cannot change its result.

The repository began on `main` synchronized with `origin/main` and with a clean
working tree. At phase exit, only the L1E prompt, evidence, review, and the
coordinated contract/plan status updates are modified or untracked. Nothing was
staged, committed, pushed, published, or used to change a GitHub issue.

## Host and toolchain

`wspr4` is a Raspberry Pi 4 running Debian 13.6 with
`6.18.39+rpt-rpi-v8 #1 SMP PREEMPT Debian 1:6.18.39-1+rpt1`, AArch64, and a
4096-byte page size. Host GCC is Debian GCC 14.2.0. Each header tree records
`aarch64-linux-gnu-gcc-14 (Debian 14.2.0-19) 14.2.0` and GNU ld 2.44. The
running kernel matched the 6.18.39 `rpi-v8` build; other trees were installed
headers only.

All configurations set `CONFIG_PREEMPT_BUILD=y`, `CONFIG_PREEMPT=y`,
`CONFIG_ARM64=y`, and `CONFIG_MODVERSIONS=y`; `CONFIG_MODULE_SIG` is unset.
Every artifact was unsigned, had no module dependencies, was ELF64
little-endian AArch64, and contained `__versions`.

The `rpi-v8` configurations set `CONFIG_ARM64_4K_PAGES=y` and
`CONFIG_PAGE_SIZE_4KB=y`; the out-of-scope `rpi-2712` configurations instead
set `CONFIG_ARM64_16K_PAGES=y` and `CONFIG_PAGE_SIZE_16KB=y`. All set
`CONFIG_PGTABLE_LEVELS=3`. The running `rpi-v8` host reported 4096 bytes through
`getconf PAGESIZE`; no `rpi-2712` kernel was booted, so its 16 KiB value is a
configuration identity rather than a runtime observation.

Static `modprobe --dump-modversions` inspection reported the same two imported
symbol identities in every artifact: `_printk` CRC `0x92997ed8` and
`module_layout` CRC `0x91d66ee9`. This is the complete symbol-version surface of
the inert skeleton, not evidence that future clock, DMA, pinctrl, lifetime, or
device interfaces are build-compatible.

## Representative build matrix

| Header / package | Scope | Config SHA-256 | `Module.symvers` lines / SHA-256 | Module SHA-256 | Build ID / vermagic | Result |
| --- | --- | --- | --- | --- | --- | --- |
| `6.18.34+rpt-rpi-v8`; headers `1:6.18.34-1+rpt1` | Relevant ARM64 flavor; not per-SoC runtime proof | `fc6c89fdcc7f60d15ea8063a5bfaf1fe02f5994f25fc0b7c35e3f143556f1e65` | 19,188 / `25bf08eeca2c0c10fd5eccc42cfe9231e6bbf8a62e259e886e6b48d971436420` | `269883ee0a30d0e011cd606a9a0ba8fe85817d7d13757c683a5e1074bf80d11b` | `d5c81284fb0aa5da9353c87902e2c63c568600a4`; `6.18.34+rpt-rpi-v8 SMP preempt mod_unload modversions aarch64` | Pass; `Compatible-unqualified` maximum |
| `6.18.39+rpt-rpi-v8`; headers `1:6.18.39-1+rpt1` | Relevant ARM64 flavor and running host kernel; not runtime proof | `077eac883241cb3a3d7bdcc995c5e4b4af678d7d46bbd53ad76569fe7715a0f3` | 19,221 / `25397d66cb3eeeb8c9d0f645b827d5c8f8b1758df18ea90c4124f5b88630a850` | `3d90db67250d403d826f3ff7111f6305fd0be2cd3a6096a803ccbf539446e469` | `11b9533c88f11ec4b26a8011a7934847b2fa8587`; `6.18.39+rpt-rpi-v8 SMP preempt mod_unload modversions aarch64` | Pass; `Compatible-unqualified` maximum |
| `6.18.34+rpt-rpi-2712`; headers `1:6.18.34-1+rpt1` | Out-of-scope Pi 5/BCM2712 control | `2a83d4324e9b47d418b4efac18d3af43d15cc956b71c5a8eb074060bf8383801` | 19,188 / `681e9fe5710e43c785b39c9e9f410a860cba6a6037e51af23a408cb5ccbe2426` | `4fc1b4083fc55996cb9c8a7ff93e8d34e72c69b3a1638118f425e91733479e1e` | `679b67747bdf79133487f9a072ab6567ca032a0f`; `6.18.34+rpt-rpi-2712 SMP preempt mod_unload modversions aarch64` | Pass as control; no BCM compatibility status |
| `6.18.39+rpt-rpi-2712`; headers `1:6.18.39-1+rpt1` | Out-of-scope Pi 5/BCM2712 control | `09289e9f2f33cce671c4ce4242ec0792b378d5e533d619abb1e7928785e5da3c` | 19,221 / `a840147b7ddf7e617e732c4fc7b37def0e2a81d5a6451b43bf9ddd034327eaa5` | `197c263078cddbb2ba4042237e0085bc193547c3e5e80484f831977bd65ea54f` | `04f0be73b8e82baa8494c1d2f8d5b0bea7144426`; `6.18.39+rpt-rpi-2712 SMP preempt mod_unload modversions aarch64` | Pass as control; no BCM compatibility status |

The source contains only inert seams returning `-EOPNOTSUPP`; it registers no
platform driver, character device, clock, DMA, or pinctrl consumer, or UAPI
endpoint. The artifacts prove only that these declarations compile and link.

No locally installed 32-bit ARM header tree was available. There is no build
result for 32-bit BCM2835, BCM2836, or BCM2837 configurations. Missing evidence
fails closed and cannot inherit from an ARM64 `rpi-v8` build.

## Reproduction procedure

The selected paths were `/lib/modules/<release>/build`, resolving to
`/usr/src/linux-headers-<release>`. The tracked input was produced with
`git archive --format=tar HEAD`, transferred over SSH, and extracted beneath a
fresh `/tmp/bcm-gpclk-l1e.*` directory. For each release the build was:

```sh
make -C "/lib/modules/$release/build" M="$source_dir" modules
```

Identity extraction used `dpkg-query -W "linux-headers-$release"`, `sha256sum`
on the artifact, header-tree `.config`, and header-tree `Module.symvers`,
`wc -l` on `Module.symvers`, `file`, `readelf -h`, `readelf -S`,
`modinfo`, and `modprobe --dump-modversions`. Kernel compiler identity came
from `include/generated/compile.h`. `modinfo` returned no `sig_id`, `signer`,
`sig_key`, or `sig_hashalgo` fields, consistent with each tree's
`# CONFIG_MODULE_SIG is not set`; this is recorded as unsigned, not as a
successful signing result. The matrix's config hashes are specifically hashes
of each header tree's `.config`.

## Candidate decision trace

### Faithful PWM-DREQ divider dither

This candidate would preserve the qualified waveform shape, but L1B/L1C found
no exported stock-kernel interface that can exclusively own and continuously
execute the required alternating PWM-FIFO/GP0DIV transaction. Direct or DMA
CPRMAN writes bypass the provider's private lock; raw MMIO, DMA0, mailbox
allocation, private symbols, and custom kernels are rejected. It fails
ownership, isolation, and security before runtime.

### Static common-clock divider

This candidate improves register serialization and removes legacy DMA/PWM/raw
MMIO dependencies. It still lacks an exclusive enable/route lease. More
importantly, L1D shows that quantization collapses all four representative 20 m
WSPR tones and the 20 m 5 Hz keyed pair. It does not preserve required WSPR,
FSKCW/DFCW, or qualified waveform behavior. Representable lower frequencies
remain unqualified and require explicit product authority.

## Complete L1 prerequisite and behavior disposition

| Mandatory property | Faithful dither | Static common-clock | Controlling disposition |
| --- | --- | --- | --- |
| Stock exported execution interface | No alternating-destination PWM-DREQ transaction exists | Yes for ordinary rate changes, not exclusive enable/route ownership | Faithful candidate blocked |
| Ownership and isolation | No exclusive supported PWM/GP0DIV chain; direct writes bypass provider lock | Rate writes serialized; shared enable counts and non-framework writers remain | Static improves but does not complete ownership |
| Cleanup and security | Legacy raw control rejected; no acceptable replacement transaction to clean up | Removes DMA/PWM/raw MMIO; exact lifetime and conflict cleanup unimplemented | Improvement is architectural only |
| WSPR tone identity | Waveform can be faithful only through unavailable transaction | Four 20 m tones collapse to one endpoint | Required behavior fails |
| QRSS / finite TONE gating | Required waveform path unavailable | Plausible for representable single tones, but gating edges, duration, spectrum, and cutoff unmeasured | Unestablished; cannot offset WSPR/keyed failure |
| FSKCW / DFCW differential shift | Required waveform path unavailable | Representative 20 m 5 Hz pair collapses | Required behavior fails |
| Timing, startup, phase, cancellation, terminal safe state | Legacy obligations identified; no supported implementation | Provider calls are sleepable with no bounded deadline or phase guarantee; all target behavior unimplemented | Unestablished for both |
| Exact SoC / architecture / kernel | No complete identity passes | ARM64 header evidence only; no per-SoC or 32-bit proof | Missing identities fail closed |
| DT / provider / parent / route / mode | Required resources mapped conceptually only | Exact parent, rate, GPIO4/GPIO20, and mode identities unproved | Missing identities fail closed |
| Module / UAPI | Inert module and ABI 1 build identity recorded | Same declarations; no live capability | `Compatible-unqualified` maximum |

Any single known behavior failure or missing mandatory prerequisite is enough to
reject adoption. The matrix records the remaining unknowns to prevent the
negative decision from being mistaken for runtime testing or a cleanup result.

## Per-platform recommendation

| Platform | Recommendation | Reason |
| --- | --- | --- |
| BCM2835 | **Reject** | No 32-bit representative build; faithful ownership path absent; static behavior not equivalent. |
| BCM2836 | **Reject** | No 32-bit representative build; faithful ownership path absent; static behavior not equivalent. |
| BCM2837 | **Reject** | ARM64 flavor compilation is not per-SoC evidence; faithful ownership path absent; static behavior not equivalent. |
| BCM2711 | **Reject** | Two relevant ARM64 builds reach only `Compatible-unqualified`; both designs fail complete L1. |

`Adopt`, `Adopt for selected platforms`, and `Retain as experimental` are not
selected. The last requires a credible design that plausibly preserves required
behavior; current candidates do not meet that threshold.

## Validation boundaries and next gate

Builds ran only under `/tmp` on `wspr4`. No DKMS installation/removal, module
installation/load/bind/unbind/unload, overlay, device endpoint, service, boot,
signing-policy, GPIO, clock, DMA, PWM, pad, transmission, or RF operation
occurred. No runtime, cleanup, coexistence, timing, route, or RF qualification
is claimed.

The next gated action is a product decision: accept the negative result and
stop this replacement path, or explicitly amend the product contract to
authorize a narrower, separately labelled static experiment whose platform,
band, and mode scope excludes collapsed behavior. Such an amendment starts a
new feasibility gate; it does not retroactively pass L1 or authorize output.

Independent exit review: [Phase L1E adversarial assessment](../reviews/phase-l1e-adversarial-assessment.md).
