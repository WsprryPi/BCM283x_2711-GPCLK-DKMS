<!-- SPDX-License-Identifier: MIT -->

# Phase L1D static-divider alternative analysis

Date: 2026-08-14
Prompt: [Phase L1D execution prompt](../contracts/phase-l1d-static-divider-alternative-prompt.md)
Scope: offline arithmetic, source inspection, and contract comparison

## Outcome

**Static-divider execution is not an adopted substitute for faithful dither.**
It is technically coherent only as a conditional common-clock consumer and is
not behaviorally qualified for any requested mode, platform, route, or band.

The decisive 20 m WSPR result is that all four tones separated by
1.46484375 Hz select the same fixed 12.12 word under each evaluated nominal
source. Static output therefore has zero realized tone span, even though one
tone or the center might be calibrated acceptably. The same collapse occurs
for the 5 Hz 20 m keyed-mode fixture. This is a waveform failure, not merely a
center-frequency offset.

Common-clock rate changes improve provider coordination: they run under the
`clk-bcm2835` private register lock and avoid direct CPRMAN access. The calls
are sleepable. The pinned enabled same-parent callback performs its documented
stop/reprogram/restore sequence; parent changes require separate treatment.
Neither path supplies an exclusive enable lease, phase/cadence guarantee, or a
bound suitable for claiming equivalent FSK or symbol timing. No module, target,
GPIO, clock, transmission, or RF work was performed.

## Identities and method

- Product authority: WsprryPi Pre-Pi 5 contract at `440628a`.
- Legacy behavior: WSPR-Transmitter at `747db7e`.
- Clock source: Raspberry Pi Linux at `f7b06ac`, particularly
  `drivers/clk/bcm/clk-bcm2835.c`.
- Arithmetic: exact double-precision reproduction of fixed-parent 12.12
  endpoint selection. Values below are analytical endpoints, not measured RF
  and not promises of `clk_round_rate()` results.

For parent rate `P`, divider word `D` and output `f`:

```text
x = P * 4096 / f
Dfloor = floor(x)
f(D) = P * 4096 / D
adjacent step = |f(Dfloor) - f(Dfloor + 1)|
```

The provider's `choose_div` truncates the scaled divider for a chosen parent,
but its `determine_rate` evaluates all permitted parents and selects the
closest resulting rate. Thus a fixed-parent calculation is a resolution and
collapse test; it is not a prediction of parent identity or exact framework
readback. Calibration changes the assumed/requested rate relationship but does
not make one static divider word represent several simultaneous tone targets.

Every table uses `f_k = center + (k - 1.5) * 1.46484375` for `k = 0..3`.
`tests/check_l1d_static_divider.py` reproduces the primary fixture and asserts
the WSPR timing, collapse, endpoint, step, and 5 Hz keyed-fixture results.

## Quantitative WSPR result

WSPR uses 162 symbols, spacing `12000/8192 = 1.46484375 Hz`, and symbol time
`8192/12000 = 0.6826666667 s`. The keyed symbol interval is exactly
`110.592 s`; there are 161 internal boundaries and at most 161 requested tone
changes (fewer when adjacent encoded symbols repeat). Static execution would
perform at most one rate operation per changed boundary, but a collapsed tone
table performs no physical frequency transition at those logical boundaries.

At the 14.097100 MHz center fixture:

| Nominal parent | Four distinct selected endpoints | Realized tone-0 to tone-3 span | Maximum one-sided fixed-parent endpoint error |
| ---: | ---: | ---: | ---: |
| 500 MHz PLLD | 1 | 0 Hz | 12.565 Hz |
| 750 MHz PLLD | 1 | 0 Hz | 12.565 Hz |
| 54 MHz oscillator | 1 | 0 Hz | 34.128 Hz |

| Parent | Tone | Requested Hz | Selected / adjacent word | Actual Hz | Error Hz / PPM | Adjacent step Hz |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 500 MHz | 0 | 14,097,097.802734 | 145278 / 145279 | 14,097,110.367709 | +12.564974 / +0.891316 | 97.034743 |
| 500 MHz | 1 | 14,097,099.267578 | 145278 / 145279 | 14,097,110.367709 | +11.100131 / +0.787405 | 97.034743 |
| 500 MHz | 2 | 14,097,100.732422 | 145278 / 145279 | 14,097,110.367709 | +9.635287 / +0.683494 | 97.034743 |
| 500 MHz | 3 | 14,097,102.197266 | 145278 / 145279 | 14,097,110.367709 | +8.170443 / +0.579583 | 97.034743 |
| 750 MHz | 0 | 14,097,097.802734 | 217917 / 217918 | 14,097,110.367709 | +12.564974 / +0.891316 | 64.689977 |
| 750 MHz | 1 | 14,097,099.267578 | 217917 / 217918 | 14,097,110.367709 | +11.100131 / +0.787405 | 64.689977 |
| 750 MHz | 2 | 14,097,100.732422 | 217917 / 217918 | 14,097,110.367709 | +9.635287 / +0.683494 | 64.689977 |
| 750 MHz | 3 | 14,097,102.197266 | 217917 / 217918 | 14,097,110.367709 | +8.170443 / +0.579583 | 64.689977 |
| 54 MHz | 0 | 14,097,097.802734 | 15690 / 15691 | 14,097,131.931166 | +34.128432 / +2.420954 | 898.421511 |
| 54 MHz | 1 | 14,097,099.267578 | 15690 / 15691 | 14,097,131.931166 | +32.663588 / +2.317043 | 898.421511 |
| 54 MHz | 2 | 14,097,100.732422 | 15690 / 15691 | 14,097,131.931166 | +31.198744 / +2.213132 | 898.421511 |
| 54 MHz | 3 | 14,097,102.197266 | 15690 / 15691 | 14,097,131.931166 | +29.733901 / +2.109221 | 898.421511 |

The requested tone-0 to tone-3 span is `4.39453125 Hz`. Zero realized span
cannot encode WSPR, irrespective of decoder tolerance for a common center
offset.

Selected band fixtures further show that feasibility is band- and source-
specific. Counts are distinct words among four requested tones; error is the
largest absolute fixed-parent endpoint error.

| Center | 500 MHz: words / error | 750 MHz: words / error | 54 MHz: words / error |
| ---: | ---: | ---: | ---: |
| 137.500 kHz | 4 / 0.0074 Hz | 4 / 0.0014 Hz | 4 / 0.0526 Hz |
| 475.700 kHz | 4 / 0.0843 Hz | 4 / 0.0559 Hz | 4 / 0.6122 Hz |
| 1.838100 MHz | 4 / 1.110 Hz | 4 / 0.741 Hz | 2 / 13.818 Hz |
| 3.570100 MHz | 1 / 4.681 Hz | 2 / 3.826 Hz | 1 / 34.877 Hz |
| 7.040100 MHz | 2 / 23.935 Hz | 1 / 9.266 Hz | 1 / 167.023 Hz |
| 10.140200 MHz | 1 / 22.431 Hz | 1 / 22.431 Hz | 1 / 275.332 Hz |
| 14.097100 MHz | 1 / 12.565 Hz | 1 / 12.565 Hz | 1 / 34.129 Hz |
| 28.126100 MHz | 1 / 361.395 Hz | 1 / 103.879 Hz | 1 / 46.654 Hz |

These examples neither define a supported band list nor qualify the lower
bands where four words exist. Correct endpoints alone do not prove source
stability, timing, phase, spectral purity, gating, ownership, or cleanup.

## Mode-by-mode cadence and behavior

For an arbitrary finite list of `N` positive-duration events, there are
`N + 1` start/cutoff-inclusive boundaries and `N - 1` internal boundaries.
Let `G` count RF on/off state changes after including initial-off and
terminal-off state. Let `C` count selected-endpoint changes between successive
RF-on events and `R = 1 + C` include initial selection. Gate demand is `G`;
rate demand is `R`, and both are at most `N + 1`. Collapse reduces `C` but
destroys modulation identity.

With relative scheduling, `A_i = A_(i-1) + d_(i-1) + L_i`, so service/dispatch
latencies `L` accumulate. With absolute deadlines
`T_i = T_0 + sum(d_0..d_(i-1))`, error is `E_i = A_i - T_i`: prior error does
not redefine the deadline, but a busy worker can still make `E_i` grow. The
APIs supply no generic finite bound.

| Mode | Logical demand | Static result and missing evidence |
| --- | --- | --- |
| WSPR | `N=162`, 163 inclusive boundaries, 161 internal boundaries, `G=2`, `R<=162`; continuous RF for 110.592 s | Four-tone identity commonly collapses at HF. Symbol jitter, phase, spectrum, decode, startup alignment, and cancellation remain unmeasured. `Unavailable` where collapsed; otherwise `Conditional` and unqualified. |
| QRSS | `N` keyed/gap events; `G` is actual on/off changes (up to `N+1`); one fixed endpoint gives `R=1` | Gate latency, duration, transient, spectrum, route, drive, and cleanup remain unmeasured. `Conditional` and unqualified. |
| finite TONE | `N=1`, two inclusive boundaries, `G=2`, `R=1`, intended duration `d_0` | Exact source/rate, duration, stop/cancel, spectrum, route, drive, and cleanup remain unproved. `Conditional` and unqualified. |
| FSKCW | `N` continuous-RF events, `G=2`, `R=1+C` | The 20 m 5 Hz fixture has `C=0` and zero realized shift. Other shifts need continuity, phase, and timing evidence. `Unavailable` if collapsed; otherwise `Conditional` and unqualified. |
| DFCW | `N` dot/dash/gap events; `G` is actual on/off changes; `R=1+C` across RF-on elements | The 20 m 5 Hz fixture collapses. Programming while off may reduce artifacts but is not evidence. `Unavailable` if collapsed; otherwise `Conditional` and unqualified. |

At 20 m with the 5 Hz qualification fixture, each nominal fixed-parent model
selects one word for both endpoints and therefore produces 0 Hz shift. The
individual endpoint errors are source/parent dependent; the conclusive metric
is the missing differential shift.

## Strongest finite timing design

The credible static design is an absolute `CLOCK_MONOTONIC` event schedule,
generation identifiers, an hrtimer or equivalent wakeup, and sleepable worker
execution. The timer must not call common-clock rate-setting directly because
provider operations can wait and are not an atomic-context contract.

Absolute deadlines prevent a late event from redefining every later deadline;
they do not remove timer latency, worker dispatch latency, provider execution
time, or conflicts. A future implementation must define fail-closed behavior
when an event is already late: never compress or skip RF semantics silently,
never reorder, and never emit a stale generation. Measurements must record
requested deadline, worker start, rate-call start/end, framework readback,
actual RF transition/gate edge, terminal reason, and cutoff latency.

For pinned same-parent `bcm2835_clock_set_rate()`, the provider reads control
state under `regs_lock`; when enabled it clears `CM_ENABLE` and waits for BUSY,
then writes the saved control value with updated FRAC state (including the
prior enable bit) before writing the divider and releasing the lock
([pinned source](https://github.com/raspberrypi/linux/blob/f7b06ac140e17a0e6d30fcc9ddeebc0e60943cea/drivers/clk/bcm/clk-bcm2835.c#L1131-L1176)).
The set-rate-and-parent callback additionally changes the source selector. The
source calls a running update glitchless only
in the limited sense of no faster pulses and says the clock slows momentarily.
It does not prove a particular RF pause, phase discontinuity, or effective
control/divider ordering for every transition. Those, parent-change behavior,
and latency remain measurement obligations. Relative rescheduling accumulates
work time; absolute scheduling limits drift but remains unqualified.

## Integer-Hz common-clock boundary

Clock rate arguments and returns are `unsigned long`; the pinned provider
computes an integer-Hz result. Fractional-Hz tone requests therefore need an
explicit conversion before 12.12 selection. Truncation adds `[0, 1)` Hz
downward request error; round-to-nearest adds at most `0.5 Hz` (with a defined
tie rule). Two independently converted tones can acquire up to 1 Hz additional
differential-spacing error. This is separate from the 64.69-898.42 Hz adjacent
word steps in the primary table. L1D chooses no conversion policy; a future
contract must use one consistently in planning, acceptance, diagnostics, and
tests.

## Common-clock ownership limits

| Property | What the interface establishes | Residual limitation |
| --- | --- | --- |
| Rate selection | `clk_round_rate()`/determine-rate choose a framework rate and parent; `clk_set_rate()` invokes provider callbacks; `clk_get_rate()` reports integer-Hz framework rate. | Readback does not prove raw word, physical RF, phase, source stability, or absence of non-framework writes. Parent choice must be validated and compatibility-bound. |
| Rate ownership | `clk_set_rate_exclusive()` obtains exclusive rate protection and releases it with `clk_rate_exclusive_put()`. | It does not lease prepare/enable state, pinctrl route, or hardware against raw writers. |
| Register serialization | Provider rate changes use its private `regs_lock`. | Consumers cannot extend that lock across route/gate/event operations. Direct MMIO bypass remains rejected. |
| Enable state | Balanced `clk_prepare_enable()` and disable/unprepare manage this consumer's references. | Counts are shared; another consumer may keep output enabled. There is no exclusive enable lease or safe force-off authority. |
| Timing | Calls are valid from sleepable work and provider BUSY polling is internal. | No public worst-case transition time, deadline, phase, or atomic multi-clock/pinctrl transaction contract exists. |

A dedicated-host policy can reject observed conflicts and narrow deployment,
but a clean run cannot prove absence of firmware, another consumer, or direct
MMIO interference. Unknown provider, parent, rate result, initial enable state,
route, kernel, device tree, or timing result must fail closed.

## Comparison with qualified legacy waveform

The legacy mechanism continuously time-averages adjacent 12.12 words with
PWM-DREQ cadence. Its qualified product evidence is mode- and configuration-
specific; L1A preserves frequency, tone spacing, duration, gating, phase/jitter/
spectrum, startup, cancellation, route, drive, and safe-state behavior as the
replacement obligations.

Static division changes that waveform contract:

- it substitutes one quantized endpoint for a time-averaged requested tone;
- close tones may become identical or acquire wrong differential spacing;
- rate transitions are software/provider transactions rather than paced slots;
- an enabled rate change can pause the clock and introduce phase discontinuity;
- common-clock ownership is stronger for rate writes but weaker than an
  exclusive whole-output lease; and
- no current evidence compares RF spectrum, decoder behavior, event timing,
  cancellation, recovery, GPIO4/GPIO20, or drive state with the legacy path.

Therefore buildability, correct common-clock serialization, a close center
frequency, or even a passing finite TONE test cannot establish behavioral
equivalence.

## Decision and gates

The exact compatibility key is `(SoC, architecture, kernel, device tree,
provider, selected parent and measured rate, strategy, route, drive,
band/range, mode, module/UAPI)`. L1D classifies only the fixed-parent arithmetic
subcase:

| Exact tuple condition | WSPR | QRSS | finite TONE | FSKCW | DFCW |
| --- | --- | --- | --- | --- | --- |
| Active tones collapse | Unavailable | Conditional if its one tone is representable | Conditional if its one tone is representable | Unavailable | Unavailable |
| Active tones distinct | Conditional | Conditional | Conditional | Conditional | Conditional |
| Provider, parent, route, kernel, or timing evidence unknown | Unavailable | Unavailable | Unavailable | Unavailable | Unavailable |
| Direct-MMIO/non-provider strategy | Rejected | Rejected | Rejected | Rejected | Rejected |

No row promotes a complete runtime identity. All actual tuples remain
`Unavailable` for live capability until both gates below pass. Evidence cannot
transfer between SoCs, parents, kernels, bands, GPIO4/GPIO20, or modes.

L1D closes as a completed analysis with a negative result for the representative
20 m WSPR and 5 Hz keyed fixtures and a conditional-unqualified result for
representable static plans. It does **not** pass overall L1 and does not
authorize L2 functional implementation or any live output.

Before static division can become a product path, both gates are mandatory:

1. explicit WsprryPi product authority interprets or amends the immutable
   favorable-path contract to admit the separately labelled static waveform;
2. L4 behavioral-equivalence evidence passes independently for every claimed
   SoC, kernel, source, band/range, route, drive, and mode, including frequency,
   differential tone spacing, timing, jitter, phase, spectrum, gating,
   cancellation, cleanup, coexistence, recovery, and RF/decode behavior.

Until both occur, `BCM_GPCLK_CAP_STATIC` must not be reported available for
live product use, no compatibility identity may be promoted, the legacy
backend remains the qualified reference, and no automatic fallback is allowed.

## Validation and exclusions

The work used pinned-source inspection, a checked deterministic arithmetic
fixture, mode/event
contract tracing, link review, and an independent adversarial assessment. The
Pi was unnecessary, so `wspr4` was not contacted. Only an offline calculation
check was added; no module build was relevant. No install, DKMS action, module load/bind, overlay,
device-node access, DMA, PWM, GPIO, pad, clock operation, service change,
reboot, transmission, or RF activity occurred.
