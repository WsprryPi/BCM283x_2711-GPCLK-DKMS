<!-- SPDX-License-Identifier: MIT -->

# Phase L1C faithful dither feasibility

Date: 2026-08-14
Prompt: [Phase L1C execution prompt](../contracts/phase-l1c-faithful-dither-feasibility-prompt.md)
Scope: supported-interface research plus read-only `wspr4` corroboration

## Outcome

**The faithful `pwm-dreq-dither` capability remains unavailable.** Stock
interfaces can exclusively allocate a DMAengine channel, select a DT DREQ,
allocate coherent memory, prepare one-destination slave/cyclic transfers, and
synchronously terminate and quiesce callbacks. They cannot form one continuous
PWM-DREQ-paced hardware program alternating PWM FIFO and GP0DIV destinations
while owning PWM pacing and coordinating divider writes with `clk-bcm2835`.

The strongest overlooked construction also fails. Separate preparation calls
can capture different channel destination configurations, but the BCM provider
does not hardware-link those descriptors. Its completion IRQ completes the
current virtual descriptor and starts the next from software. That boundary
cannot preserve the legacy PWM-slot-relative timing.

Client control blocks, DMA/memcpy writes to raw peripheral addresses, direct
PWM/CPRMAN mapping, private-symbol discovery, kprobes, or a duplicate clock
provider only relocate broad uncoordinated register manipulation into kernel
space. They are rejected. No functional dither code was implemented.

## Evidence identities and limits

The repository began clean at `main`/`origin/main`, commit
`6b13186c8280c4df2c6337c280775272eb2ffe98`. WsprryPi issue 413 remained open,
with no comments or scope change.

Immutable source evidence is Raspberry Pi Linux `rpi-6.12.y` at
[`f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea`](https://github.com/raspberrypi/linux/tree/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea).
An isolated sparse checkout under `/private/tmp` supplied exact source.

Read-only target corroboration used `wspr4`:

- Raspberry Pi 4 Model B, `brcm,bcm2711`, AArch64;
- Debian 13.6; kernel `6.18.39+rpt-rpi-v8`; package
  `1:6.18.39-1+rpt1`, built 2026-07-29;
- DMAengine, BCM DMA, common-clock, BCM pinctrl, and PWM configured; and
- live BCM preparation symbols for slave-SG, cyclic, and memcpy, but none for
  interleaved, peripheral-vector, or immediate-data preparation.

The running package source was not fetched. Target evidence corroborates the
provider surface; it proves no runtime behavior, cleanup, timing, or RF result.

## Minimum faithful transaction

The required mechanism is a finite or cyclic hardware sequence where PWM FIFO
consumption supplies continuous DREQ cadence, divider updates occupy
predetermined pacing slots, and no interrupt/scheduler boundary intervenes.
Cancellation must latch no successor, stop bounded in-flight work, quiesce
callbacks, and release only owned state.

The legacy 1024-entry ring, fixed DMA0, direct addresses, and mutable future
CBs are not requirements. Uninterrupted PWM-slot-relative ordering is the
behavior to preserve; frequency, phase, jitter, and spectrum would still need
later equivalence evidence.

## Allocation, routing, and memory

| Dependency | Evidence and semantics | Result |
| --- | --- | --- |
| DT channel request | `dma_request_chan()` is GPL-exported; OF xlate exclusively takes an available BCM slave channel and stores the DT request argument as DREQ ([core](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/dma/dmaengine.c#L820-L928), [xlate](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/dma/bcm2835-dma.c#L1230-L1251)). Exact overlay/controller/DREQ identity remains required. | Conditional; channel-exclusive among DMAengine clients |
| DREQ routing | BCM applies stored DREQ to each started descriptor. PWM DREQ selection proves neither PWM ownership nor thresholds. | Conditional |
| Coherent storage | `dma_alloc_coherent()`/`dma_free_coherent()` use the owning DMA device, its mask, and returned DMA address. | Supported for client data only |
| Provider CB storage | BCM allocates private CBs from its DMA pool. Layout, next links, addresses, and mutation remain provider-owned. | Client access Rejected |
| BCM2711 40-bit path | Separate 40-bit CB/address logic remains behind architecture-neutral APIs. Exact DT channel/mask evidence is required. | Conditional; no shape improvement |
| Release | Quiesce transfer/callback activity, release the channel, then free client coherent storage with the same device. | Supported ordering |

Coherent allocation solves memory ownership and translation. It grants no PWM,
CPRMAN, or provider-control-block ownership.

## Transaction-shape falsification

| Attempt | BCM behavior | Determination |
| --- | --- | --- |
| Slave single / SG | Preparation captures one `c->cfg.dst_addr`; SG filling changes only memory-side sources. All CBs keep one peripheral destination ([source](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/dma/bcm2835-dma.c#L1001-L1051)). | Unavailable for alternating destinations |
| Cyclic | One peripheral destination is captured and the provider links its last private CB to its first ([source](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/dma/bcm2835-dma.c#L1054-L1145)). | Unavailable |
| Interleaved/repeat | DMAengine has generic wrappers, but BCM registers no interleaved hook; it registers only cyclic, slave-SG, and memcpy preparation ([table](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/dma/bcm2835-dma.c#L1300-L1327)). | Unavailable |
| Peripheral vector / immediate | BCM registers neither optional hook. | Unavailable |
| Multiple configurations | Configuration is copied and each preparation captures its current address, so separate destinations are expressible. Descriptors remain separate; the completion IRQ completes one and calls `bcm2835_dma_start_desc()` for the next ([path](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/dma/bcm2835-dma.c#L738-L824)). | Unavailable faithful cadence: CPU/IRQ gap |
| Dependencies / reuse | Dependencies and reuse operate across completion/resubmission. They do not splice private BCM CB chains or expose safe mutation. | Unavailable |
| DMA memcpy | It is not a PWM slave/DREQ ownership path. Supplying register addresses is arbitrary raw-register reachability. | Rejected |
| Client CB chain | No public API accepts per-CB destinations, TI, or next pointers. | Rejected |

The generic API surface is broader than the implemented BCM provider surface,
and descriptor queuing is not hardware chaining.

## PWM pacing and GPCLK ownership

The PWM framework leases ordinary logical channels; `pwm-bcm2835` exposes
period, duty, polarity, and enable. It does not lease pacing-only FIFO service,
serializer mode, DREQ, thresholds, shared status, ranges, or the whole
peripheral. Firmware analog audio uses VCHI and can be invisible to Linux
PWM/DMA claims. Whole-PWM pacing ownership is therefore unavailable.

Common-clock calls invoke `clk-bcm2835` under its private lock for static
changes. No exported call submits DREQ-timed divider updates or lets DMA share
that lock. DMA/CPU GP0DIV writes bypass provider locking and cached state.
Kernel placement changes privilege, not this ownership defect.

Thus two independent blockers remain: pacing ownership is `Unavailable`, and
provider-coordinated paced GP0DIV updates are `Unavailable` while direct/DMA
writes are `Rejected`.

## Cancellation, drain, and cleanup

`dmaengine_terminate_async()` terminates active/pending descriptors without
waiting. `dmaengine_synchronize()` waits for previous transfers/callbacks, with
no intervening issue-pending call. `dmaengine_terminate_sync()` combines them,
must run in sleepable non-callback context, and guarantees transfer/callback
quiescence ([contract](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/include/linux/dmaengine.h#L1141-L1220)).

BCM termination removes the active descriptor, aborts, disposes pending
descriptors, and synchronizes callbacks. Abort polling is bounded to 100
iterations ([abort](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/dma/bcm2835-dma.c#L647-L738),
[termination](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/dma/bcm2835-dma.c#L1157-L1184)).
However, some stuck paths log or reset after the bound and termination still
returns zero. The API proves bounded software return and memory/callback safety,
not observable clean peripheral drain. A future admitted strategy needs
clock-disabled target failure injection and post-stop checks.

Required hypothetical cleanup is: latch no successor and advance generation;
terminate synchronously; prove callbacks quiescent; release only proven owned
PWM state; select safe pinctrl only for the route; balance only this consumer's
clock references; release its DMA channel; free coherent storage; and retain a
dead/refcounted object until files, work, timers, and callbacks are gone. Never
restore stale whole-register snapshots.

## Complete decision

| Essential link | Classification | Ownership result |
| --- | --- | --- |
| DMA allocation | Conditional | Exclusive among cooperating DMAengine clients |
| DT PWM DREQ routing | Conditional | Routing only |
| Coherent client memory | Supported | Device-scoped DMA API |
| One-destination paced transfer | Conditional | DMA owned; PWM pacing not fully owned |
| Alternating FIFO/GP0DIV hardware program | Unavailable | No BCM public transaction shape |
| Whole PWM FIFO/DREQ lease | Unavailable | Per-channel lease insufficient |
| Provider-coordinated paced GP0DIV | Unavailable | No exported clock operation |
| Direct/DMA register access | Rejected | Bypasses providers |
| Synchronous termination/callback quiescence | Supported | Acquired DMA channel only |
| Observable clean drain | Conditional | Target failure injection required |
| File/device/callback lifetime | Supported design primitives | Implementation pending |

The unavailable/rejected essential links prevent composition of individually
sound allocation, memory, and cancellation primitives into a credible path.

## Explicitly rejected designs

- direct PWM/CPRMAN `ioremap()` and legacy replay;
- physical/bus addresses in UAPI or manufactured DMA aliases;
- client construction/mutation of BCM hardware CBs;
- DMA memcpy/private hooks aimed at arbitrary registers;
- kprobes, kallsyms/private-symbol discovery, or internal-lock access;
- a duplicate/replacement clock provider;
- fixed DMA0 or reset of unacquired channels;
- operator policy presented as PWM/firmware exclusion; and
- stale whole PWM/GPIO/pad/DMA/clock snapshot restoration.

## Phase and safety result

`BCM_GPCLK_CAP_DITHER` remains a stable declared bit but must not be reported as
available on any evaluated BCM2835/2836/2837/2711 identity. The blocker is in
shared provider transactions and ownership, not build architecture.

L1C closes with a resolved negative result. Overall L1 remains **not passed**;
functional dither implementation and L2/L3 promotion remain blocked. Product
authority may retain the unavailable path, reject it, or explicitly authorize
a separately labelled static-divider contract interpretation and equivalence
study. Static execution is outside L1C and inherits no dither qualification.

Checks comprised exact source inspection, hook/registration searches,
descriptor/IRQ tracing, abort/termination tracing, read-only `wspr4`
kernel/config/DT/symbol inspection, link review, whitespace checks, and a
separate adversarial review.

No executable build was warranted because documentation alone changed and no
functional design survived. No module/DKMS install/load/bind/unbind/unload,
overlay/system change, DMA request/execution, device-node access, GPIO/pad/PWM/
clock operation, service stop, reboot, transmission, or RF activity occurred.
