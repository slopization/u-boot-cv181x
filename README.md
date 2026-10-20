# SG2002 U-Boot and OpenSBI sources

Source-only repository intended for `slopization/u-boot-cv181x`, branch `master`.
Debian packaging lives separately in `slopization/u-boot-cv181x-debian`.
There is no `debian/`, submodule, or Debian workflow here. Build and manual-publish
callers live in the separate recipe repository on `main`; the build caller pins
a full immutable packaging commit SHA.

## Source provenance and layout

- Root: U-Boot v2026.04, https://github.com/u-boot/u-boot.git,
  peeled upstream commit `88dc2788777babfd6322fa655df549a019aa1e69`.
- `opensbi/`: vendored OpenSBI v1.8.1,
  https://github.com/riscv-software-src/opensbi.git,
  peeled upstream commit `74434f255873d74e56cc50aa762d1caf24c099f8`.
- Both trees were recovered from the existing recipe repository's unchanged
  upstream import `3a06acc694a90fafb5e28b61d2c733920f3996d7`
  (`upstream/2026.04+_1.8.1`), not downloaded again. Public tag references
  were checked during the split.
- Eight former quilt patches are individual source commits: SG2002 board
  configs/DTBs and extlinux defaults, reset handling, single OpenSBI firmware
  region, Ethernet PHY initialization, safe SD host properties and SDHCI
  bring-up, and NanoKVM PCIe support. These are firmware behavior, including
  distroboot defaults usable outside Debian, rather than Debian-only fixes.
- `firmware/board/`: OpenSBI board DTS files and vendored Linux DTS/header
  subset, originally from Linux commit
  `e774d5f1bc27a85f858bce7688509e866f8e8a4e`.
- `firmware/tools/fiptool`: existing BSD-2-Clause FIP assembly tool.
- `firmware/assets/`: existing vendor FSBL, RTOS and DDR blobs. Their
  redistribution terms remain undocumented; audit before redistribution.

The upstream `README`, `COPYING`, `Licenses/` and OpenSBI licensing files
remain in their original locations. No claim is made that the binary firmware
assets are covered by the source code licenses.

## Builds

Use the separate Debian recipe with a committed archive of this whole tree.
It compiles OpenSBI from `opensbi/`, then U-Boot from the root, and assembles
one `fip.bin` per board. Supported boards remain Milk-V Duo 256M, LicheeRV
Nano and NanoKVM PCIe. Outputs remain `fip.bin`, `u-boot.bin`,
`fw_dynamic.bin`, board OpenSBI DTB and `build.env`; installation and
`/boot/firmware/fip.bin` postinst handling belong to the recipe.

The GitHub App bridge observes pushes to `master` and version tags, then
dispatches the recipe’s `build.yml` with this source repository, its exact SHA
and optional raw tag. Publishing is a separate manual recipe workflow selecting
a successful build artifact, without rebuilding.
The existing GitHub repository was renamed to `slopization/u-boot-cv181x` and
configured as origin; no code was pushed. Its old combined history and this local
source snapshot history must be reconciled before pushing, not implicitly
force-pushed. Shared CI `v2`, the new recipe repo, and App installation still need
activation. Source-package creation/extraction passed locally; firmware compilation
still needs the recipe's cross-toolchain, device-tree compiler, and other dependencies.
