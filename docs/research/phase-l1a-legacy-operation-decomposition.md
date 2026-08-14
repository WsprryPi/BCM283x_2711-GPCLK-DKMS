<!-- SPDX-License-Identifier: MIT -->

# Phase L1A legacy-operation decomposition

Status: complete for the immutable legacy source set; replacement-interface
mapping remains later Phase L1 work
Date: 2026-08-14
Execution prompt: [Phase L1A prompt](../contracts/phase-l1a-legacy-operation-decomposition-prompt.md)

## Scope and provenance

This is source analysis, not implementation or qualification. The exact source
set is:

| Repository | Immutable identity | Relationship |
| --- | --- | --- |
| `WsprryPi/WsprryPi` | [`d50dbf9447cdf72e49f8e94278516c6a08313ca6`](https://github.com/WsprryPi/WsprryPi/tree/d50dbf9447cdf72e49f8e94278516c6a08313ca6) | Parent historical/qualification snapshot. Its tree records both child gitlinks below. |
| `WsprryPi/WSPR-Transmitter` | [`747db7e5f8b857c432eb96b05e74944de6b58940`](https://github.com/WsprryPi/WSPR-Transmitter/tree/747db7e5f8b857c432eb96b05e74944de6b58940) | Legacy backend implementation and contract tests. |
| `WsprryPi/Mailbox` | [`73943ec32448715a098b784368b74b6e315c2fcc`](https://github.com/WsprryPi/Mailbox/tree/73943ec32448715a098b784368b74b6e315c2fcc) | Mailbox allocation, device-tree discovery, and `/dev/mem` mapping implementation. |

The product authority remains the immutable
[Pre-Pi 5 GPIO DKMS Feasibility Contract at `440628a`](https://github.com/WsprryPi/WsprryPi/blob/440628a97fd12b0743c3e34db1879c46a00295c4/docs/research/pre-pi5-gpio-dkms-feasibility-contract.md).
The legacy source is MIT-marked reference material. No source fragment was
copied into this repository.

Primary line citations below refer to the immutable
[backend implementation](https://github.com/WsprryPi/WSPR-Transmitter/blob/747db7e5f8b857c432eb96b05e74944de6b58940/src/wspr_transmit_backend_rpi.cpp),
[backend header](https://github.com/WsprryPi/WSPR-Transmitter/blob/747db7e5f8b857c432eb96b05e74944de6b58940/src/wspr_transmit_backend_rpi.hpp), and
[Mailbox implementation](https://github.com/WsprryPi/Mailbox/blob/73943ec32448715a098b784368b74b6e315c2fcc/src/mailbox.cpp).

## Lifecycle map

1. Construction starts a recovery thread; destruction stops and joins that
   thread and stops the watchdog, but does not call hardware cleanup
   ([backend lines 626-661](https://github.com/WsprryPi/WSPR-Transmitter/blob/747db7e5f8b857c432eb96b05e74944de6b58940/src/wspr_transmit_backend_rpi.cpp#L626-L661)).
2. Startup quiesce either resets an existing mapping or opens and maps fresh
   peripheral access, clears DMA0/PWM, disables GPCLK0, makes GPIO4/20 input,
   then unmaps/closes (lines 849-1100).
3. Preparation opens `/dev/vcio`, identifies the SoC clock assumption, maps a
   16 MiB peripheral window through `/dev/mem`, snapshots selected registers,
   allocates/maps 1025 mailbox pages, constructs a 1024-CB cyclic ring,
   configures PWM pacing, and starts fixed DMA channel 0 (lines 1294-1299,
   2708-2922).
4. Configuration selects GPIO4/20, derives source and adjacent 12.12 divider
   words, and populates the coherent constant page (lines 2924-3110).
5. Output enable selects pinmux, writes pad drive, enables GPCLK0 with MASH 3,
   and verifies source plus divider readback (lines 2328-2375).
6. Emission stays ahead of the live cyclic ring and rewrites future CB source
   addresses and transfer lengths to apportion PWM-clock intervals between the
   adjacent divider words (lines 2383-2674).
7. Stop is cooperative: it sets the controller stop request. Loop checks and
   interruptible waits unwind to a guard that stops watchdog, aborts DMA0,
   disables PWM/DREQ, and disables GPCLK0 (lines 734-847, 1102-1110,
   2377-2381).
8. Cleanup additionally restores selected register snapshots, unmaps/frees
   memory, closes the mailbox, and clears local state (lines 2007-2047).
9. A watchdog can declare a stalled or faulted ring and request rate-limited
   recovery; recovery force-resets hardware and asks the owner to restart the
   current configuration (lines 1375-1577, 1579-2005).

## Operation inventory

`Purpose` describes observed intent. `Ownership` describes what the legacy code
assumes, not what it proves. `Class` separates behavior from mechanism.

### Mailbox, mapping, and allocation

| ID | Operation and source | Purpose | Ownership and cleanup | Class |
| --- | --- | --- | --- | --- |
| M01 | Open shared `/dev/vcio` fd; idempotent global object ([Mailbox 101-142](https://github.com/WsprryPi/Mailbox/blob/73943ec32448715a098b784368b74b6e315c2fcc/src/mailbox.cpp#L101-L142)); retry close/reopen at backend 2830-2868 | Submit firmware property requests and retry transient allocation failure. | Assumes process-global mailbox serialization is sufficient. Close releases only fd, not allocations. | Historical mechanism |
| M02 | Read `/proc/device-tree/soc/ranges`, accepting common layouts and falling back to `0x20000000` (Mailbox 423-477) | Find physical peripheral base for mapping. | Discovery, not ownership; fallback assumes an older BCM map. | Historical mechanism |
| M03 | Open `/dev/mem`, `mmap(MAP_SHARED)` physical range, then close fd (Mailbox 342-382) | Direct CPU access to peripherals and mailbox-backed pages. | Provides access with no resource lease or conflict arbitration. `munmap` is its inverse (395-411). | Historical mechanism |
| M04 | Read `/proc/cpuinfo` revision and choose mailbox allocation flag `0x0c` for BCM2835 or `0x04` for BCM2836/37/2711 (Mailbox 491-530) | Select firmware memory coherency/cache behavior. | Assumes revision parsing and flag mapping identify the platform; unknown fails. | Historical mechanism |
| M05 | Property ioctl `0x3000c` allocate, `0x3000d` lock, convert bus to physical, and map 1025 pages (backend 2203-2232; Mailbox 156-195, 253-282) | Obtain DMA-visible constant and CB storage. | Firmware handle/lock is treated as exclusive allocation. Failure after alloc frees; failure after lock unlocks/frees. | Historical mechanism |
| M06 | Slice mapped pool into one constant page plus 1024 CB locations (backend 2234-2249, 2708-2769) | Supply stable CPU and DMA bus addresses for the ring. | Backend assumes pool bounds, alignment, 32-bit bus addresses, and cache semantics are valid. | Historical mechanism supporting required finite work |
| M07 | `munmap`, property unlock `0x3000e`, property free `0x3000f`, reset counters (backend 2251-2270; Mailbox 208-240, 294-327) | Release DMA memory. | Releases the recorded handle only; return values are not validated. | Safety intent implemented historically |
| M08 | Temporary RAII allocation/map/unmap/unlock/free probe before real allocation (backend 113-176, 2830-2876) | Exercise mailbox allocation and retry timeouts before creating the real pool. | Assumes a successful probe predicts immediate real allocation. It owns its temporary handle only. | Historical mechanism |
| M09 | Map peripheral base for `4096 * 4096` bytes and snapshot registers (backend 2814-2828) | Create one broad MMIO aperture and save selected pre-state. | No peripheral ownership is acquired. Snapshot assumes later whole-register restoration is safe. | Unresolved ownership |

### DMA0 and control-block ring

| ID | Operation and source | Purpose | Ownership and cleanup | Class |
| --- | --- | --- | --- | --- |
| D01 | Construct 1024 CBs as a circular list; even CBs write PWM FIFO, odd CBs write GP0DIV (backend 2733-2771) | Make PWM DREQ pace alternating delay and divider-update operations indefinitely. | Assumes private ownership of all CB memory, DMA0, PWM FIFO/DREQ, and direct GP0DIV writes. | Historical mechanism for required fractional-frequency behavior |
| D02 | PWM CB: source constant-page offset 2048, destination `PWM_BUS_BASE+0x18`, length 4, TI includes destination DREQ, PERMAP 5, no wide bursts (2742-2748) | Consume a paced FIFO write as a timing unit. Source value itself is not RF data. | Assumes PWM DREQ 5 and FIFO are available and exclusively usable. | Historical mechanism |
| D03 | Divider CB: destination `CM_GP0DIV_BUS`, stride 4, unpaced/no-DREQ TI (2750-2755) | Apply a passworded GPCLK0 divider immediately after each paced delay block. | Assumes DMA writes can bypass the clock provider and its private lock safely. | Historical mechanism; ownership conflict |
| D04 | Reset DMA0, clear initial CB/TI, point `CONBLK_AD` to ring, set ACTIVE and priority/panic priority 255 (2802-2806) | Start the cyclic sequencer with maximum priority. | Channel 0 is fixed, not allocated; prior user is neither identified nor preserved. | Historical mechanism; ownership conflict |
| D05 | Read live `CONBLK_AD`; keep a 64-CB lead; wait until a target CB is not active (2383-2456) | Avoid mutating the CB currently fetched/executed by DMA. | Assumes address readback is coherent and a non-current CB is safe to rewrite despite prefetch. | Safety intent with unresolved sufficiency |
| D06 | Rewrite four future CB fields per dither block: divider source, PWM transfer length, other divider source, other length (2500-2533, 2639-2669) | Schedule lower/upper adjacent dividers for chosen clock counts. | Assumes CPU/DMA coherence and that each length is consumed as intended. | Required fractional average; historical ring mutation |
| D07 | On excessive wait, log, signal cooperative stop, and return (2412-2451) | Bound a stuck-ring wait and avoid deadlock. | Does not itself abort DMA; relies on stack unwinding/controller execution path reaching output-off. | Safety intent; lifecycle dependency |
| D08 | Watch DMA registers including `CONBLK_AD`, `TXFR_LEN`, `NEXTCONBK`, `DEBUG`, and CS, plus PWM/clock state (backend 1579-1944) | Detect no-progress, invalid ring position, or hardware fault and latch HUNG/fault state. | Read-only observation does not establish ownership; watchdog and emission share state without a kernel lifetime domain. | Safety intent |
| D09 | Normal off writes DMA0 CS abort, disables PWM control/DMA, then clock (2272-2325) | Stop further CB execution and RF output. | Assumes any DMA0 activity belongs to this backend. Does not drain or verify terminal DMA state. | Safety intent via historical mechanism |
| D10 | Force reset writes RESET+ABORT, waits 10 us, writes ABORT, zeros all exposed DMA0 registers, writes DEBUG=7 (1971-2005; duplicated in fresh startup 965-986) | Clear a hung/inherited channel comprehensively. | Destructive fixed-channel assumption: no token proves the state belongs to WsprryPi. | Historical recovery mechanism; ownership conflict |

### PWM pacing

| ID | Operation and source | Purpose | Ownership and cleanup | Class |
| --- | --- | --- | --- | --- |
| P01 | Disable PWM clock, wait 1 ms, set divider `0x2000`, select/enable PLLD clock, wait 1 ms (2773-2781) | Establish the PWM pacing clock. | Directly assumes ownership of the shared PWM clock manager registers; original PWM clock state is not saved. | Historical mechanism; missing inverse state |
| P02 | Disable PWM, clear status with all ones, wait, set RNG1/RNG2=32, write CTL all ones, wait, set DMAC enable and thresholds `0x0707` (2783-2797) | Initialize FIFO/DREQ pacing. | Assumes both PWM channels, FIFO, status, ranges, and DREQ may be overwritten. | Historical mechanism; ownership conflict |
| P03 | Read PWM clock divider, derive pacing rate from assumed corrected PLLD, validate divisor/rate (2879-2921; repeated 2975-2985) | Convert requested duration to PWM clock counts and bound timeout. | Readback validates a value, not provider source or exclusive control. | Conditional timing behavior plus historical clock assumption |
| P04 | Disable PWM CTL and DMAC during stop/reset/startup (992-995, 1995-1996, 2309-2310) | Remove DREQ pacing and FIFO operation. | Whole-register writes can disrupt other consumers; no ownership test. | Safety intent via historical mechanism |
| P05 | Restore saved CTL, STA, RNG1, RNG2, DMAC in cleanup (2027-2031) | Attempt to return PWM to pre-setup state. | Snapshot restoration is not a lease; status may have write-to-clear semantics, and the PWM clock registers are not restored. | Unresolved/unsafe historical cleanup assumption |

### GPCLK0, GPIO route, and pad

| ID | Operation and source | Purpose | Ownership and cleanup | Class |
| --- | --- | --- | --- | --- |
| C01 | Infer 500 MHz PLLD for BCM2835/36/37, 750 MHz for BCM2711; optionally select 54 MHz oscillator for representability (backend 2116-2200, 491-562) | Establish source-rate model for divider planning. | CPU revision and nominal constants are assumed sufficient; no provider rate lease/readback proves physical source rate. | Conditional behavior; historical source model |
| C02 | Build two adjacent password-free 12.12 divider words per tone, then store passworded words in constant page (564-583, 2987-3108) | Bracket each requested tone for time-domain fractional averaging; avoid integer-boundary mismatch by adjusting center. | Mathematics is backend-owned; ability to write the provider directly is assumed. | Required frequency behavior, historical encoding/mechanism |
| C03 | Set GP0CTL source, ENAB, and MASH=3 with password; read back source, enable, and an allowlisted divider; disable and fail if mismatch (2328-2373) | Start RF clock only on a validated plan and detect stale/arbitrary divider. | Assumes control of GPCLK0 enable/source and that readback closes races. | Required safe startup/readback; historical access |
| C04 | Disable ENAB, poll BUSY for up to 200 ms, set KILL if still busy, poll again (178-211, 2315-2325; analogous fresh startup 998-1043) | Reach clock-off state with a bounded fallback. | Assumes GPCLK0 is exclusively this backend's output and KILL is safe. Final poll result after KILL is ignored. | Safety intent with unresolved confirmation |
| C05 | Restore saved GP0DIV then GP0CTL at cleanup (2022-2023) | Attempt to return clock registers to entry state. | Whole-register stale snapshot can overwrite intervening state and re-enable another/old configuration; ordering may expose restored output. | Unresolved/unsafe historical cleanup assumption |
| G01 | Configure GPIO4 GPFSEL0 bits 12-14 to ALT0 or GPIO20 GPFSEL2 bits 0-2 to ALT5 (2083-2114) | Route GPCLK0 to the selected administrative pin. | Read-modify-write assumes no concurrent writer; no pinctrl/gpio ownership. | Required route behavior, historical mechanism |
| G02 | Startup/off safety clears selected function bits to input (1046-1076, 1087-1100) | Disconnect GPCLK0 from the external pin. | Only GPIO4/20 accepted; read-modify-write still lacks ownership. | Required terminal route state, historical mechanism |
| G03 | Snapshot GPFSEL0/1/2 and restore all three whole registers (2821-2823, 2024-2026) | Attempt to preserve preexisting GPIO functions. | Restores unrelated pins and stale state; GPFSEL1 is saved/restored although neither supported route is there. | Historical mechanism; ownership conflict |
| A01 | Write `PADS_GPIO_0_27 = 0x5a000018 + power_level` (2332) | Select output drive strength/power for GPIO bank 0-27. | Mutates the entire bank pad control; no original pad value is saved or restored. | Required configurable drive intent; historical mechanism with missing cleanup |

### Startup, cancellation, recovery, and cleanup edges

| ID | Operation and source | Purpose | Ownership and cleanup | Class |
| --- | --- | --- | --- | --- |
| L01 | Fresh startup validates platform/route, discovers base, opens/maps, then performs D10, P04, C04, G02, unmap, close (892-1084) | Quiesce output inherited from a crashed prior process before normal preparation. | Cannot distinguish stale WsprryPi state from another DMA0/PWM/GPCLK/GPIO user. | Required startup-safe intent; historical destructive mechanism |
| L02 | Existing-map startup stops watchdog, force-resets, and sets configured pin input (849-890) | Quiesce a still-constructed backend. | Same fixed-resource assumption; does not free allocations. | Safety intent |
| L03 | `stop()` only requests controller stop without join (1102-1105); loops and waits poll stop (734-835, 2389-2674) | Cooperative, interruptible cancellation. | Correct shutdown depends on caller retaining backend lifetime and unwinding through `TxOffGuard`. | Required bounded cancellation behavior; historical coordination |
| L04 | Execution-scope guard always calls `transmit_off()` (749-757) | Ensure exception/stop disables output. | Covers execution scope only, not preparation/configuration failure or object destruction. | Required cleanup behavior |
| L05 | Watchdog recovery force-resets, then invokes owner restart; rate limits attempts and preserves selected logical terminal states (1375-1577) | Recover from DMA stalls without infinite rapid restart. | Restart may reacquire/rewrite all resources; no external ownership revalidation is visible here. | Historical recovery policy and safety intent |
| L06 | `dma_cleanup` acts only when `dma_setup_done_` is true, disables hardware, restores snapshots, unmaps peripheral window, deallocates pool, closes mailbox, resets locals (2007-2047) | Explicit final teardown. | The flag is set only after `create_dma_pages`; earlier partial acquisition is outside this cleanup gate. | Safety intent with partial-failure gap |
| L07 | Destructor joins recovery thread and stops watchdog only (650-661) | Avoid live helper threads after destruction. | Does not call `dma_cleanup` or output-off; assumes higher-level cleanup already occurred. | Historical lifecycle assumption |
| L08 | Setup sequence can fail after mailbox open/peripheral map/snapshots or during pool/ring/PWM/DMA setup before/after the cleanup flag transition (2708-2922) | N/A: failure-edge audit. | Before `dma_setup_done_`, explicit cleanup is gated off; after it is set, later validation failure requires caller cleanup. This is not transactional acquisition. | Unresolved safety finding |
| L09 | Cleanup returns success unconditionally after `cleanupTransmission()` despite cleanup helpers being able to throw (1107-1110) | Present a generic cleanup result. | `noexcept` plus an escaping throw would terminate; success cannot represent partial cleanup. | Unresolved lifecycle finding |

## Required waveform and lifecycle behavior

These are the behaviors a candidate must preserve or explicitly reject through
the product gate. They do not require preserving the legacy implementation:

- Emit the planned center/tone frequencies with source-rate correction and
  per-mode spacing/duration semantics; keep WSPR, QRSS/TONE, FSKCW, and DFCW
  evidence distinct.
- When the requested frequency lies between representable divider values,
  reproduce the qualified time-average/spectral behavior, not merely the same
  nominal arithmetic. The legacy lower/upper proportion is error-accumulating
  and bounded per block; finite symbols also randomize block length. Whether
  either exact algorithm is required remains a Phase L4 evidence question.
- Preserve a continuous carrier across a continuous CW event. Repeated clock
  disable/re-enable slices caused startup transients in the legacy behavior
  (backend 2676-2700).
- Gate RF at event boundaries, never enable an unvalidated divider, support
  bounded cooperative cancellation, and reach a verified terminal state with
  DMA/PWM/clock inactive and the selected pin non-output.
- Support only explicitly allowed GPIO4/GPIO20 administrative routes, with
  independent evidence. Route identity does not transfer pinmux qualification.
- Apply a bounded configured drive level. The product behavior is output level,
  not the legacy whole-bank pad-register write.
- Detect stalled execution and fail closed. Automatic restart is historical
  policy, not yet a required module behavior.
- Preserve finite precomputed execution and the timing relationship between
  divider transitions and symbol/event durations. The 1024-CB ring, DMA0,
  64-CB lead, PWM range 32, PWM divider 2, DREQ thresholds 7, priorities 255,
  nominal 1000-clock block, randomization formula, and direct register encodings
  are historical details unless later equivalence evidence makes a parameter
  part of an acceptance envelope.

## Ownership conclusions

The backend owns its C++ objects, threads, mailbox allocation handle, mapped
virtual ranges, constant table, and CB memory within its process. It does not
demonstrate exclusive ownership of DMA channel 0, PWM/PWM clock/DREQ, GPCLK0,
GPIO function selection, or the bank-wide pad register. Direct `/dev/mem`
access supplies reachability, not arbitration. Saving a register before writing
it does not make the backend its owner, and restoring a stale whole-register
snapshot can damage an intervening owner.

The most important decomposition result is that waveform purpose and ownership
mechanism are separable. The alternating PWM-paced divider sequence represents
the legacy fractional-frequency intent. Fixed DMA0, direct GP0DIV access, broad
MMIO, PWM takeover, whole-register restoration, and pad-bank mutation are not
requirements and cannot be transplanted into the module.

## Findings and later gates

1. **Fixed-resource destruction:** startup and recovery reset DMA0/PWM/GPCLK0
   without proving they are stale WsprryPi resources.
2. **Incomplete restoration:** the PWM clock-manager state and pad-bank state
   are altered but not snapshotted/restored.
3. **Overbroad restoration:** whole GPIO/PWM/clock snapshots can overwrite
   unrelated or intervening state; PWM status restoration is especially
   suspect and requires authoritative register-semantics review.
4. **Partial-acquisition gap:** setup is not transactional and cleanup is gated
   by a late boolean.
5. **Destructor gap:** object destruction alone does not quiesce/free hardware.
6. **Cancellation dependency:** a stop request is safe only if control reaches
   an output-off guard while object and mapping lifetimes remain valid.
7. **Unproven CB mutation safety:** checking only the currently reported CB does
   not establish that DMA has not prefetched a future CB.
8. **Clock-off confirmation gap:** the post-KILL poll result is ignored.
9. **Source/rate assumptions:** nominal PLLD/oscillator selection and PWM-rate
   derivation are models, not authoritative provider ownership/rate evidence.
10. **Cleanup observability gap:** the generic cleanup result cannot truthfully
    express partial teardown failure.

These findings are inputs to later exported-interface mapping and lifecycle
design. They do not establish whether the faithful stock-kernel path is
feasible, and this record makes no adoption recommendation.

## Scope confirmation

The work inspected immutable Git objects and edited documentation only. It did
not build or test executable code, access a Raspberry Pi or device node, install
or load a module, apply an overlay, alter GPIO/pads/clocks/DMA/PWM, transmit, or
perform RF activity.
