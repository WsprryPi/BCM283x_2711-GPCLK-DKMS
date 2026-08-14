<!-- SPDX-License-Identifier: MIT -->

# Phase L1E representative-build and feasibility-decision execution prompt

Execute this prompt in `WsprryPi/BCM283x_2711-GPCLK-DKMS`. The engineering
contract, WsprryPi issue 413, and the immutable Pre-Pi 5 GPIO DKMS Feasibility
Contract remain authoritative. L1A through L1D are required inputs rather than
claims to rediscover or silently weaken.

## Objective

Build the tracked inert skeleton against every relevant, identified Raspberry
Pi stock-kernel header tree already available on an authorized host. Record
reproducible build identities, then issue exactly one recommendation for each
BCM2835, BCM2836, BCM2837, and BCM2711 platform: `Adopt`, `Adopt for selected
platforms`, `Retain as experimental`, or `Reject`.

The recommendation concerns advancement of the stock-kernel GPCLK replacement
design, not whether an inert ELF object can compile. A successful build is no
higher than `Compatible-unqualified` and cannot establish runtime, route,
cleanup, timing, transmission, or RF compatibility.

## Safety and scope

1. Inspect every command before running it.
2. Use only compilation, static inspection, hashing, and offline tests.
3. Do not install through DKMS; install, load, bind, unbind, or unload a
   module; apply an overlay; open a device endpoint; change a service or boot
   configuration; use `sudo` for a mutation; touch GPIO, clock, DMA, PWM, or
   pad state; key a transmitter; or produce RF.
4. Temporary source and build artifacts may be placed under `/tmp` on `wspr4`.
   Build only the tracked source identity under review. Do not copy build
   artifacts into the repository or treat a Pi 5 header flavor as BCM evidence.
5. Preserve the working tree. Do not stage, commit, push, publish, or alter
   issue state.

## Required inputs

- current Git branch, commit, dirty state, and archive checksum;
- module contract, phased plan, and L1A-L1D evidence and reviews;
- Kbuild, module source, canonical UAPI, identity lock, compatibility rules,
  licensing/provenance record, and offline checks; and
- locally installed header trees, running host identity, compiler, and package
  metadata.

## Build procedure and identity record

For each locally available header tree selected, record:

1. host and whether the header kernel is running or merely installed;
2. kernel release/flavor and header package/version;
3. architecture, ELF class/data/machine, page size where observable, and
   preemption configuration;
4. build compiler and the compiler recorded by the kernel headers;
5. configuration checksum and relevant `CONFIG_*` values;
6. `Module.symvers` line count and checksum, `CONFIG_MODVERSIONS`, and presence
   of the module `__versions` section;
7. source commit and archive checksum;
8. module name, description, license, dependencies, artifact checksum, build
   ID, vermagic, and signature result;
9. canonical UAPI ABI and header checksum; and
10. exact build result and first diagnostic on failure.

Do not infer a SoC from an architecture or generic header flavor. An
`rpi-v8` build is an ARM64 Raspberry Pi kernel-flavor build, not separate
BCM2835/2836/2837/2711 runtime evidence. An `rpi-2712` build is an out-of-scope
control for this repository unless product authority expands the boundary.

## Feasibility decision

Trace each candidate through the complete L1 gate:

1. Does it use stock-kernel exported interfaces and avoid custom kernels,
   `/dev/mem`, raw CPRMAN writes, private symbols, and arbitrary physical
   control?
2. Does it materially improve ownership, isolation, cleanup, and security?
3. Does it preserve qualified transmission behavior, including WSPR tone
   identity, QRSS/TONE gating, FSKCW/DFCW differential shifts, timing, startup,
   cancellation, and safe terminal behavior?
4. Are prerequisites established for the exact SoC, architecture, kernel,
   device tree, provider, parent, strategy, route, mode, module, and UAPI?

The faithful dither candidate fails if no exported stock interface can form and
own its alternating-destination PWM-DREQ-paced transaction. The static candidate
fails adoption if it changes the waveform contract or collapses required tones;
lower-frequency arithmetic representability is not behavioral equivalence.
Buildability cannot repair either failure.

Recommendation semantics:

- `Adopt`: the complete L1 gate passes for that platform.
- `Adopt for selected platforms`: it passes only for explicitly named platform
  identities; every other platform fails closed.
- `Retain as experimental`: a credible stock-kernel design materially improves
  all four safety properties and plausibly preserves required behavior, but
  exact clock-disabled/timing/RF qualification remains. This is not live
  eligibility.
- `Reject`: no credible design clears L1, a mandatory prerequisite is absent,
  or a known design cannot preserve required behavior.

L1 closes only if at least one credible stock-kernel design materially improves
ownership, isolation, cleanup, and security while preserving required
transmission behavior. Otherwise close L1 negatively and do not authorize
functional L2, L3, L4, or L5 work.

## Independent adversarial exit assessment

Use a reviewer independent of the primary execution. Assume that a generic
ARM64 compile was mislabeled as per-SoC proof; `rpi-2712` leaked into BCM scope;
vermagic, modversions, signature, or UAPI identity was omitted; a build was
promoted above `Compatible-unqualified`; the inert skeleton was mistaken for
implemented ownership; common-clock serialization was mistaken for exclusive
output ownership; static representability was mistaken for equivalence;
missing 32-bit headers were treated as passing evidence; or the decision was
softened to preserve momentum despite a failed gate.

Reinject every finding into this prompt, the evidence, tests, or decision as
applicable. Repeat affected checks and assessment until every assertion passes
or the work is explicitly blocked. Record first-pass findings, resolutions,
repeated-assessment results, and the final independent verdict.

## Required handoff

Lead with the L1 outcome. Identify files changed; exact checks and results;
per-platform recommendation; maximum build status; hardware/system/GPIO/
transmission/RF work performed or not performed; licensing and documentation
impact; unresolved validation; next gated step; and final Git state, including
whether anything was staged, committed, pushed, or published.
