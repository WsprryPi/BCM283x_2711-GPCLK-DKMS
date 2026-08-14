<!-- SPDX-License-Identifier: MIT -->

# Phase L1B stock-kernel API and ownership mapping

Date: 2026-08-14
Prompt: [Phase L1B execution prompt](../contracts/phase-l1b-stock-kernel-api-ownership-mapping-prompt.md)
Scope: offline source and interface research only

## Outcome

**The faithful `pwm-dreq-dither` strategy is unavailable on every evaluated
BCM2835, BCM2836/2837, and BCM2711 32/64-bit combination in the pinned stock
kernel.** DMAengine provides exclusive channel allocation, DREQ selection, and
synchronous termination, but the BCM slave and cyclic preparation paths use one
configured peripheral address for the whole descriptor. The PWM framework and
`pwm-bcm2835` expose ordinary per-channel waveform state, not pacing-only FIFO,
DREQ, thresholds, serializer mode, or whole-peripheral ownership. No exported
interface constructs the legacy alternating PWM-FIFO/GP0DIV ring. Client-built
BCM control blocks or direct PWM/CPRMAN mapping would bypass the required
ownership or the clock provider's private lock and are rejected.

The separately labelled `static-divider` strategy is **conditional** on each
represented platform: an overlay can supply route-specific pinctrl states and
a GP0 clock phandle; exported common-clock APIs invoke `clk-bcm2835` while it
holds its private register lock. Rate exclusivity protects cooperating rate
changes, but it is not an exclusive enable lease and cannot exclude firmware or
direct-MMIO writers. Static transitions also remain behaviorally unqualified
and do not satisfy the product contract's faithful waveform gate.

Therefore Phase L1B closes, but the overall L1 exit gate does **not** pass. No
credible faithful stock-kernel design at the pinned source identity preserves
the required dither behavior with defensible PWM and clock ownership. Product
authority must either retain/reject this path or explicitly authorize a
static-divider interpretation and later behavioral-equivalence study.

## Evidence identity and limits

The destination began clean at `main`/`origin/main`, commit
`4aaf8eec7685ddaceb4ebf2b79a7eaba637a732e`. The
kernel evidence is Raspberry Pi Linux `rpi-6.12.y` at immutable commit
[`f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea`](https://github.com/raspberrypi/linux/tree/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea).
The WsprryPi product contract remains parent commit
`440628a97fd12b0743c3e34db1879c46a00295c4`; L1A's immutable legacy source set
is unchanged.

The inspected Raspberry Pi defconfigs are evidence of configured source
support, not installed-package, module-signing, DT, runtime, timing, cleanup,
or RF qualification. No representative Raspberry Pi header tree was available
locally and no kernel build was attempted. Older supported Raspberry Pi kernel
series may differ and are `Unavailable` until separately pinned and mapped.

## Classification and ownership vocabulary

- **Supported:** exported and implemented for the narrow stated purpose, with
  cooperating-kernel arbitration. Target validation may still remain.
- **Conditional:** usable only after the named configuration, DT, provider,
  conflict, timing, or target condition passes.
- **Unavailable:** the essential API, transaction shape, platform, or evidence
  is absent.
- **Rejected:** violates the governing contract or bypasses ownership/locking.

Ownership strength is recorded separately: kernel-enforced exclusive,
cooperating-framework arbitration, detectable but racy, operator-policy only,
or unprotected.

## Exported API and ownership ledger

| Dependency / operation | Exact pinned mechanism | Ownership and limitation | Classification |
| --- | --- | --- | --- |
| DT DMA channel and DREQ | `dma_request_chan()` is GPL-exported; the BCM OF xlate exclusively takes an available slave channel and sets the DT argument as its DREQ ([DMAengine core 820-928](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/dma/dmaengine.c#L820-L928), [BCM xlate 1230-1251](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/dma/bcm2835-dma.c#L1230-L1251)). | Kernel-enforced among DMAengine clients; requires a route device node with a reviewed `dmas`/`dma-names` entry and PWM DREQ value. Firmware or raw MMIO is outside arbitration. | Conditional |
| Slave/cyclic transfer to one peripheral | `dmaengine_slave_config()`, `dmaengine_prep_slave_sg()`, and `dmaengine_prep_dma_cyclic()` are public wrappers. BCM translates one `cfg.dst_addr` and applies it to every MEM_TO_DEV frame ([1001-1051](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/dma/bcm2835-dma.c#L1001-L1051), [1054-1145](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/dma/bcm2835-dma.c#L1054-L1145)). | Channel is exclusive, but transaction shape cannot alternate PWM FIFO and GP0DIV destinations. SG varies source segments, not the configured peripheral destination. | Supported for one destination; Unavailable for faithful ring |
| Client-authored BCM control blocks | No public preparation API accepts hardware CBs, per-frame TI fields, per-frame destinations, or `next_cb`. | Would couple the client to private controller formats and broad peripheral addresses, bypassing provider ownership. | Rejected |
| DMA completion/status | `dmaengine_submit()`, `dma_async_issue_pending()`, callbacks, and `dmaengine_tx_status()`; BCM reports burst-granularity residue. | Cooperating-framework status; exact current legacy CB/prefetch semantics are not exposed. | Supported for framework descriptors; Unavailable for legacy watchdog equivalence |
| DMA stop/drain | `dmaengine_terminate_sync()` combines termination and synchronization; BCM aborts the active vchan and synchronizes callbacks ([1157-1184](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/dma/bcm2835-dma.c#L1157-L1184)). | Kernel-enforced for the acquired channel. Residual hardware timing still needs target failure injection. | Supported |
| Coherent DMA storage | `dma_alloc_coherent()`/`dma_free_coherent()` wrap exported `dma_alloc_attrs()`/`dma_free_attrs()` ([DMA mapping 606-665](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/kernel/dma/mapping.c#L606-L665)). | Correct only with the bound module/device DMA mask and DMA API address; do not manufacture bus addresses. CPU/DMA coherent storage does not make provider registers owned. | Supported |
| BCM2711 40-bit DMA | The provider has a separate `brcm,bcm2711-dma` match and 40-bit CB handling; DT exposes separate channel masks/ranges ([match/probe 1230-1380](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/dma/bcm2835-dma.c#L1230-L1380)). | Architecture-neutral DMA API is supported, but exact controller, channel, DREQ, address translation, and mask need DT/target evidence. No transaction-shape improvement. | Conditional |
| PWM channel lease | `pwm_get()`/`devm_pwm_get()` returns `-EBUSY` when the selected framework PWM channel is already requested ([PWM core 366-414](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/pwm/core.c#L366-L414)). | Kernel-enforced only per logical PWM channel among framework consumers. It is not a lease of both channels, shared FIFO, DREQ, status, or firmware use. | Supported for ordinary channel output; Unavailable for pacing ownership |
| PWM waveform apply | `pwm_apply_atomic()`/`pwm_apply_might_sleep()`; `pwm-bcm2835` exposes period, duty, polarity, enable for two channels ([driver 37-103](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/pwm/pwm-bcm2835.c#L37-L103)). | The provider programs mark-space PWM registers only. It exposes no FIFO, serializer, DMAC, DREQ threshold, status-clear, or pacing-only contract. | Supported for ordinary PWM; Unavailable for P01-P05 faithful pacing |
| PWM clock | `pwm-bcm2835` obtains and enables the PWM clock and takes rate exclusivity at probe ([105-145](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/pwm/pwm-bcm2835.c#L105-L145)). | Provider-held clock rate protection does not grant a PWM consumer control over rate or exclusive whole-peripheral use. | Conditional for stock PWM; Unavailable for legacy pacing rate control |
| `snd_bcm2835` resources | The ALSA driver opens an `AUDS` VCHI service and sends CONFIG/START/STOP/WRITE messages to VideoCore ([VCHI 127-210](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/staging/vc04_services/bcm2835-audio/bcm2835-vchiq.c#L127-L210), [272-380](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/staging/vc04_services/bcm2835-audio/bcm2835-vchiq.c#L272-L380)). | It does not request Linux PWM channels, PWM DREQ, GP0, or a BCM DMAengine channel. Analog-audio firmware use can therefore be invisible to those frameworks and cannot reliably produce `-EBUSY`. HDMI-only operation may avoid analog PWM, but exact firmware behavior needs target evidence. | Conditional coexistence; Unavailable as kernel-enforced PWM isolation |
| Other PWM/HAT consumers | DT PWM consumers using `pwms` are arbitrated per channel; overlays that bind the PWM platform device may conflict at device/resource probe. | Detectable for cooperating consumers, not complete for firmware, legacy char/sysfs paths outside a claimed mapping, or direct MMIO. | Conditional |
| GPCLK0 acquisition | Route device `clocks = <&clocks BCM2835_CLOCK_GP0>` plus `devm_clk_get()`; pinned DT declares `brcm,bcm2835-cprman`, and the provider registers GP0 for all its supported SoCs ([DT 86-98](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/arch/arm/boot/dts/broadcom/bcm283x.dtsi#L86-L98), [GP0 2164-2173](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/clk/bcm/clk-bcm2835.c#L2164-L2173)). | Cooperating-framework handle and provider identity; exact phandle, ID, compatible, parents, source rate, and overlay are fail-closed conditions. | Conditional |
| GPCLK0 static rate | GPL-exported `clk_set_rate_exclusive()` or `clk_set_rate()` plus `clk_get_rate()`. The provider selects the 12.12 divider and holds its private `regs_lock` while disabling, programming, and re-enabling ([1027-1047](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/clk/bcm/clk-bcm2835.c#L1027-L1047), [1131-1167](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/clk/bcm/clk-bcm2835.c#L1131-L1167)). | Rate exclusivity blocks cooperating rate changes. `clk_get_rate()` reports framework rate, not proof of a DMA-written divider. Clock calls may sleep and cannot implement PWM-DREQ cadence. | Supported for static changes; Unavailable for faithful dither |
| GPCLK0 enable/gate | `clk_prepare_enable()` and balanced disable/unprepare use shared framework counts. | No exclusive enable lease; one consumer cannot determine that all enable references are its own or force the hardware off without harming another consumer. Initial state/conflict checks remain incomplete and racy. | Conditional for static dedicated-host policy |
| Provider private lock | `clk-bcm2835` owns `regs_lock`; common-clock callbacks use it for GP0 control/divider writes. The lock object and raw divider operation are not exported to consumers. | Static common-clock calls coordinate correctly. DMA/direct GP0DIV writes cannot participate in the lock and race/bypass cached state. | Supported through common-clock; Rejected for direct/DMA divider writes |
| Pinmux state | `devm_pinctrl_get()`, `pinctrl_lookup_state()`, and `pinctrl_select_state()` are GPL-exported; pinmux core rejects a pin already owned by another mux consumer and frees it on state change. | Kernel-arbitrated among pinctrl consumers. BCM provider does not set `.strict`, so GPIO-versus-mux coexistence needs explicit target conflict tests. Direct MMIO bypasses it. | Conditional |
| GPIO4 route | Pinned DT defines `gpclk0_gpio4` as ALT0 ([163-166](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/arch/arm/boot/dts/broadcom/bcm283x.dtsi#L163-L166)). | A route-specific overlay can claim only GPIO4; base-DT/HAT conflicts and safe-state transition require target proof. | Conditional |
| GPIO20 route | No `gpclk0_gpio20` pinctrl node exists in the pinned tree search. BCM pinctrl generically accepts function selectors rather than validating each pin/function combination. | A new ALT5 route state is constructible but source acceptance alone does not prove hardware route, independence, drive, or safe state. | Conditional, separately unqualified |
| Pad drive strength | Pinned BCM2835/BCM2711 pinconf implementations support bias and GPIO output but not `PIN_CONFIG_DRIVE_STRENGTH` ([1025-1121](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/pinctrl/bcm/pinctrl-bcm2835.c#L1025-L1121)). | No exported route pinconf mechanism reproduces legacy pad-bank drive selection. Raw pad MMIO changes a shared bank and is prohibited. | Unavailable through pinctrl; Rejected through raw MMIO |
| Finite timing | `hrtimer_start_range_ns()`/`hrtimer_cancel()`, kernel timers with `timer_shutdown_sync()`, and workqueues with `cancel_work_sync()` are exported. | Kernel lifetime primitives support bounded generation-aware static transitions. Common-clock changes belong in sleepable work, not hrtimer hard/soft interrupt context. Scheduler jitter and equivalence need measurement. | Conditional |
| Callback and object lifetime | `get_device()`/`put_device()`, `kref`/`refcount`, dead state, file-held object reference, generation checks, synchronous work/timer/DMA cancellation, then owned-resource release. | Kernel-enforced if explicitly implemented. `devm` alone ends at unbind and does not protect objects retained by open files. | Supported design pattern; implementation pending |
| Direct-MMIO, kprobes, private-symbol lookup | None is an acceptable production ownership API. | Unprotected or deliberately bypasses providers; cannot establish absence of interference. | Rejected |

## L1A operation-by-operation mapping

Every L1A identifier is retained. “Unavailable” here can be the correct safe
replacement for a historical destructive operation.

| L1A IDs | Required purpose or historical action | Stock-kernel mapping and result |
| --- | --- | --- |
| M01, M02, M03, M04 | Mailbox open/allocation/lock and `/dev/mem` mapping | Replace DMA-visible allocation with `dma_alloc_coherent()` on the bound device: Supported. Mailbox allocation, base-address discovery, fixed bus aliases, and broad peripheral mapping: Rejected. |
| M05, M06, M07, M08, M09 | Pool mapping, address conversion, register pointer construction, validation, teardown | DMA API returns CPU and DMA addresses and owns translation: Supported. Manual CPU/bus/physical conversion and raw register pointers: Rejected. Balanced coherent free: Supported; target mask/range identity: Conditional. |
| D01, D02, D03, D04, D05, D06 | Circular CB ring, PWM DREQ 5 pacing, alternating FIFO/GP0DIV writes, future-CB mutation | Exclusive DMAengine channel/DREQ: Conditional. Single-destination slave/cyclic transfers: Supported for ordinary use. Alternating destination, exposed CB mutation, and DMA writes to GP0DIV: Unavailable through supported APIs; direct-CB/MMIO variant Rejected. |
| D07, D08, D09, D10 | Cooperative stop, watchdog register reads, abort/reset, startup DMA0 reset | Framework cookie/status and callbacks: Supported but not legacy current-CB/prefetch equivalence. `dmaengine_terminate_sync()` on the acquired channel: Supported. Resetting fixed DMA0 or another owner's channel: Rejected. Unknown inherited raw activity cannot be safely reset and must fail closed. |
| P01, P02, P03 | Own PWM clock, configure FIFO/DREQ/ranges/thresholds, calculate pacing | PWM clock/provider and ordinary channel waveform: Supported for their narrow contracts. FIFO/DREQ pacing and whole-peripheral lease: Unavailable. Firmware/audio isolation: Conditional and not kernel-enforced. |
| P04, P05 | Whole-register stop and snapshot restoration | Disable only a requested PWM channel with `pwm_apply_*`, then `pwm_put()`: Supported. Whole CTL/DMAC/status reset or stale snapshot restore: Rejected. PWM clock restoration belongs to the provider, not this module. |
| C01, C02, C03 | GP0 control/divider snapshots and direct divider sequencing | `devm_clk_get()`, rate exclusivity, static `clk_set_rate()`, and `clk_get_rate()`: Conditional/Supported for static execution. Direct or DMA divider writes: Rejected because they bypass `regs_lock`. Faithful cadence: Unavailable. |
| C04, C05 | Kill/disable GP0 and stale snapshot restoration | Balanced disable/unprepare only for this consumer's references: Supported. Force-kill or restore an earlier provider snapshot: Rejected. Exclusive final disable proof remains Conditional because enable counts are shared. |
| G01, G02 | Select GPIO4 ALT0/GPIO20 ALT5 and return selected route to input | Route-specific default/safe pinctrl states: Conditional; GPIO4 has pinned DT precedent, GPIO20 needs a new independently validated state. Pinctrl release makes a freed mux pin input in this provider, but exact unbind/safe-state behavior needs target proof. |
| G03 | Restore whole GPIO function registers | Pinctrl restores only the selected owned route: Supported design. Whole-register snapshot restoration: Rejected. |
| A01 | Change shared pad-bank drive strength and leave it altered | No pinned pinconf drive-strength API: Unavailable. Shared pad register MMIO: Rejected. Preserving an administratively preconfigured drive setting is Conditional and cannot claim legacy equivalence without evidence. |
| L01, L02 | Fresh quiesce and ordered setup | Validate exact compatible/DT/route/provider/start state; acquire pinctrl, clock, optional DMA transactionally; fail closed on unknown inherited activity: Conditional. Destructive fresh-process reset: Rejected. |
| L03, L04, L05 | Stop, exception unwind, watchdog recovery | Latch no successor; synchronously cancel work/timers/DMA; release only acquired references; one terminal reason: Supported primitives, implementation pending. Hardware timing and callback race proof: Conditional. |
| L06, L07, L08, L09 | Partial acquisition, destructor, late cleanup gate, unobservable cleanup failure | Explicit reverse-order unwind plus dead state, refcounted device object, synchronous quiescence, and observable failure latch: Supported design primitives. `devm`-only/open-file teardown and unconditional-success cleanup: Rejected. |

## PWM pacing and sound coexistence determination

The required isolation is not available. The PWM core can return `-EBUSY` for
one requested framework channel, and `pwm-bcm2835` itself holds exclusive rate
protection for the PWM clock. Neither fact owns the shared FIFO, DREQ selector,
DMAC thresholds, serializer mode, status register, or both channels as one
pacing resource. The provider does not export those operations at all.

`snd_bcm2835` is not a DMAengine/PWM-framework consumer. It submits audio over
VCHI to VideoCore, so Linux cannot rely on a PWM request, DMA request, or
common-clock conflict to expose firmware-side analog-audio activity. Disabling
only firmware analog/headphones while retaining HDMI audio may eventually be a
more precise operator policy than blacklisting all of `snd_bcm2835`, but the
pinned source alone cannot prove that isolation. Blacklisting is therefore not
adopted, and its absence is not a coexistence claim.

Other ASoC/I2S DMA users are arbitrated for their own DT DMA channels and DREQs;
ordinary PWM consumers are arbitrated per PWM channel. Overlays, firmware,
legacy interfaces, and direct-MMIO programs must still be inventoried on each
target. Operator warnings cannot convert invisible firmware or direct-MMIO use
into technical ownership.

## GPCLK0 coordination determination

GPCLK0 can be coordinated without bypassing private locking **only for ordinary
common-clock operations**. A consumer clock phandle using exactly GP0 invokes
the provider callbacks. The provider takes `regs_lock` around control/divider
updates and performs its own disable/wait/program/reenable sequence. Rate
exclusivity protects the rate against cooperating consumers.

There is no exported operation to share `regs_lock` with a client-supplied DMA
write, and DMA cannot call common-clock callbacks. A DMA write to GP0DIV would
race provider state, bypass its lock, and invalidate framework readback even if
the DMA channel itself were legitimately allocated. That dependency is
rejected. Shared prepare/enable counts also mean a static consumer has no
exclusive enable lease; dedicated-host policy and fail-closed initial-state
checks reduce but do not eliminate that residual risk.

## Platform and architecture matrix

The transaction-shape and PWM-interface failures are source-common and do not
change with pointer width. Architecture still matters for whether a platform is
representable and for DMA masks/ranges.

| SoC family | 32-bit pinned configuration | 64-bit pinned configuration | Faithful `pwm-dreq-dither` | Conditional `static-divider` |
| --- | --- | --- | --- | --- |
| BCM2835 | `bcmrpi_defconfig`/`bcm2835_defconfig` configure BCM DMA and PWM: Conditional pending exact headers/DT/target. | ARM1176 is not an AArch64 CPU: Unavailable. | Unavailable on 32-bit; 64-bit combination Unavailable. | Conditional on 32-bit only; route, clock, drive, timing, cleanup unqualified. |
| BCM2836 | `bcm2709_defconfig`: Conditional pending exact headers/DT/target. | Cortex-A7 is not an AArch64 CPU: Unavailable. | Unavailable on 32-bit; 64-bit combination Unavailable. | Conditional on 32-bit only. |
| BCM2837 | `bcm2709_defconfig` for 32-bit and ARM64 defconfig family for 64-bit: each Conditional pending exact package/DT/target identity. | Representable on AArch64; Conditional, not inherited from 32-bit. | Unavailable on both architectures. | Conditional separately on 32-bit and 64-bit. |
| BCM2711 | `bcm2711_defconfig` configures HIGHMEM, BCM DMA and PWM: Conditional. | `arch/arm64/configs/bcm2711_defconfig` configures BCM DMA and PWM: Conditional. | Unavailable on both; 40-bit DMA changes address/control formats but not the one-destination API. | Conditional separately on 32-bit and 64-bit. |

No row is `Qualified`, `Experimental`, or even established
`Compatible-unqualified` runtime support. Those compatibility states require
later build/identity evidence. “Conditional” describes an API candidate, not a
product compatibility promotion.

## Candidate ownership model that remains expressible

Only the static alternative has a coherent supported-API outline:

1. Bind one allowlisted route-specific platform device from DT.
2. Validate exact SoC, provider compatible, GP0 argument, kernel/DT identity,
   route, and source-rate conditions.
3. Acquire only the selected route's default and safe pinctrl states.
4. Acquire GP0, take rate exclusivity, and use balanced common-clock references.
5. Execute a bounded generation-aware finite event list through sleepable work;
   hrtimer/timer callbacks only schedule work and reject stale generations.
6. On stop/failure/close, latch no successor, cancel timer/work synchronously,
   disable only owned clock references, select the safe state, publish one
   terminal reason, and retain the refcounted object until open files close.

This design removes mailbox allocation, `/dev/mem`, fixed DMA0, PWM takeover,
and direct GP0DIV writes. It is materially safer in ownership terms but has not
preserved the required fractional waveform behavior, exact drive strength, or
exclusive enable state. It is not an adopted replacement.

## Unsupported assumptions and next gate

- Do not assume a configured driver is built into every supported package.
- Do not assume a PWM channel lease owns FIFO/DREQ/clock/firmware use.
- Do not assume `snd_bcm2835` is harmless because it does not call PWM or
  DMAengine APIs; that is precisely why its firmware-side use is invisible.
- Do not assume rate exclusivity is an exclusive enable lease.
- Do not assume `clk_get_rate()` detects a direct divider writer.
- Do not assume BCM2711 40-bit DMA enables arbitrary destination sequences.
- Do not infer GPIO20 route or drive behavior from GPIO4.
- Do not infer scheduling/timing equivalence from available hrtimer/work APIs.
- Direct-MMIO and hostile or legacy kernel code remain incompletely detectable.

The next gated decision belongs to WsprryPi product authority: either record
the faithful stock-kernel path as rejected/retained legacy, or explicitly
interpret/amend the product contract to permit offline static-divider error and
behavioral-equivalence research. L2 functional implementation must not start
from this record alone. Any later representative build remains offline and
establishes at most build compatibility.

## Scope and activity record

This work inspected immutable source and wrote documentation. It did not build
or implement functional kernel behavior; install, load, bind, unbind, or unload
a module; run DKMS; apply an overlay; access a Raspberry Pi or device node;
change a kernel, service, boot setting, GPIO, pad, clock, DMA, or PWM state;
transmit; or produce RF output.
