<!-- SPDX-License-Identifier: MIT -->

# Historical BCM283x/BCM2711 evidence index

## Purpose

This index records the legacy implementation and qualification evidence that
informs the DKMS design. It does not import qualification into the new module.
The WsprryPi parent was inspected at
`d50dbf9447cdf72e49f8e94278516c6a08313ca6`; WSPR-Transmitter at
`747db7e5f8b857c432eb96b05e74944de6b58940`; and Mailbox at
`73943ec32448715a098b784368b74b6e315c2fcc`.

## Core evidence

| Evidence | Immutable source | Supported claim | Limitation |
| --- | --- | --- | --- |
| Legacy backend | [WSPR-Transmitter backend](https://github.com/WsprryPi/WSPR-Transmitter/blob/747db7e5f8b857c432eb96b05e74944de6b58940/src/wspr_transmit_backend_rpi.cpp) | WsprryPi allocates mailbox memory, maps peripherals, programs DMA0/PWM/GPCLK0, and alternates PWM-FIFO and divider control blocks. | This is the behavior to replace, not code or an ownership model to transplant. |
| Backend contract | [header](https://github.com/WsprryPi/WSPR-Transmitter/blob/747db7e5f8b857c432eb96b05e74944de6b58940/src/wspr_transmit_backend_rpi.hpp) | Fixed bus addresses, GPIO4/GPIO20 handling, watchdog state, and PWM cadence are explicit. | Raw MMIO and fixed DMA ownership are prohibited production dependencies for the DKMS path. |
| Mailbox implementation | [Mailbox source](https://github.com/WsprryPi/Mailbox/blob/73943ec32448715a098b784368b74b6e315c2fcc/src/mailbox.cpp) | Legacy allocation and mapping depend on the firmware mailbox and memory mapping. | Mailbox must leave the transmission path rather than move into this module. |
| Startup safety tests | [startup test](https://github.com/WsprryPi/WSPR-Transmitter/blob/747db7e5f8b857c432eb96b05e74944de6b58940/src/startup_quiesce_test.cpp) | Existing tests describe DMA, PWM, GPCLK0, GPIO4/GPIO20, source-rate, and cleanup expectations. | Reuse test concepts; do not infer kernel-resource ownership or module qualification. |
| Conducted qualification procedure | [report](https://github.com/WsprryPi/WsprryPi/blob/d50dbf9447cdf72e49f8e94278516c6a08313ca6/docs/research/issue-379-conducted-qualification-procedure.md) | Records a disciplined evidence format for BCM2711 GPIO/GPCLK0 output. | Applies only to its exact legacy backend, hardware, route, mode, and run. |
| Mode qualification record | [report](https://github.com/WsprryPi/WsprryPi/blob/d50dbf9447cdf72e49f8e94278516c6a08313ca6/docs/research/issue-390-transmitter-qualification.md) | Demonstrates why output modes require separate evidence. | Does not qualify this module or static-divider execution. |

## Required new evidence

The project still requires exact stock-kernel header builds; authoritative
clock, DMA, PWM, and pinctrl identities; a feasibility determination for
faithful kernel-owned dithering; framework and measured static-divider timing,
phase, spectrum, gating, and differential-frequency evidence for any
product-authorized conditional alternative; clock-disabled bind, process-death, unbind,
and cleanup evidence; signing and DKMS lifecycle evidence; and independent
route/mode/RF qualification.

Nothing in this index qualifies a DKMS build, module load, GPIO route, timing,
installation, update survival, coexistence, or RF output.
