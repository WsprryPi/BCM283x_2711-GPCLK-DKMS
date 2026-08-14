<!-- SPDX-License-Identifier: MIT -->

# Contributing

BCM283x_2711-GPCLK-DKMS is retained as a historical reference for a negative
feasibility result. It is not accepting ordinary implementation work,
compatibility expansion, packaging, or qualification claims under the closed
Phase L1 plan.

Corrections that preserve the historical record should:

1. Read [AGENTS.md](AGENTS.md), the
   [module contract](docs/contracts/bcm-gpclk-dkms-module-contract.md), and
   [licensing policy](LICENSE.md).
2. Clearly distinguish correction of the record from a new feasibility effort.
3. Preserve fail-closed behavior and the negative adoption decision.
4. Add deterministic, hardware-free checks when changing executable artifacts.
5. Record exact kernel-header, toolchain, architecture, and compatibility
   identities for build evidence.
6. Perform no target installation, module loading, GPIO, transmission, or RF
   testing under the historical project authority.

Original contributions are accepted under the SPDX expression already assigned
to the destination file. New files should follow the matrix in
[LICENSE.md](LICENSE.md). Identify copied, generated, or adapted material and
its provenance in the contribution.

A new implementation attempt requires a separate, explicit product decision
and feasibility contract. It must not use this repository's build results as
runtime, transmission, or RF qualification.
