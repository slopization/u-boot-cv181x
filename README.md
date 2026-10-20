# Debian recipe for SG2002 U-Boot/OpenSBI

This repository retains its existing recipe path, `main` branch and Git history.
It contains Debian packaging only. Firmware sources now live in the separate
`slopization/u-boot-cv181x` repository, branch `master` (local sibling
[u-boot-cv181x](../u-boot-cv181x/README.md)). The triggering source commit
selects the source version; this recipe’s build caller pins the packaging commit.

The source is one vendored tree: U-Boot v2026.04 at the root, OpenSBI v1.8.1
under `opensbi/`, and board DTS inputs, FIP assembly tool and existing vendor
blobs under `firmware/`. All eight former quilt patches are firmware changes
and became individual source commits. Future Debian-only source changes belong
in `debian/patches`; the package remains `3.0 (quilt)` with no patches currently
required. No multi-component orig tarball or upstream import is needed.

## Local source package validation

From the workspace root, using the current shared helper checkout:

```sh
bash repos/debian-ci/scripts/prepare-source-tree.sh \
  --source "$PWD/repos/u-boot-cv181x" \
  --recipe "$PWD/repos/u-boot-cv181x-debian" \
  --workspace "$PWD/build/u-boot/source" --suite unstable
(cd build/u-boot/source && dpkg-source -b .)
```

The helper archives committed source, generates a single orig tarball, overlays
`debian/`, and adds a snapshot changelog entry only in the disposable build
tree. Use immutable full source and recipe SHAs in CI. `debian/watch` is advisory
tracking of the intended new source repository, not a build-time network fetch.
The repository has not been created or pushed by this local split.

## Preserved outputs

The recipe still builds all three packages:

- `u-boot-sg2002-milkv-duo256m-distroboot`
- `u-boot-sg2002-licheerv-nano-distroboot`
- `u-boot-sg2002-nanokvm-pcie-distroboot`

Each retains `fip.bin`, `u-boot.bin`, `fw_dynamic.bin`, its OpenSBI DTB and
`build.env` under `/usr/lib/u-boot/<board>/`. Postinst still copies the board FIP
into `/boot/firmware/fip.bin`; board-specific u-boot-menu fragments and default
DTB selections are unchanged. The build compiles vendored OpenSBI before U-Boot.
Component versions are independent of generated CI snapshot package versions.

Build and manual-publish callers live here, not in the source repository.
Shared CI `v2` is not published yet.

Source-package creation and extraction passed locally. Firmware binary compilation
was not tested because the host lacks `device-tree-compiler`,
`gcc-riscv64-linux-gnu`, and `swig`. Vendor blob redistribution terms remain
unknown; see [copyright](debian/copyright) before redistributing firmware.

## Recipe-driven CI

The GitHub App bridge dispatches [build.yml](.github/workflows/build.yml) on this
repository’s default `main` branch for source `master` pushes and version tags.
It supplies string inputs `source-repository`, `source-sha` (full 40-character
commit SHA), and optional `source-tag` (raw tag, empty for snapshots). The caller
allowlists `slopization/u-boot-cv181x`; arbitrary source repositories are skipped.
Sources contain no Debian workflows. The shared workflow verifies the checked-out
source SHA, exports committed source, and overlays the pinned recipe; changelog
updates exist only in the temporary build tree.

The literal packaging pin is `c118c109d6f9d8901acd361671b0d86ff4d6b184`. To change packaging,
commit it first, then manually update the caller to that existing SHA in a second
commit. A packaging pin preceding caller-only changes is intentional; do not
attempt a cyclic self-reference to the caller commit.

[Publish](.github/workflows/publish.yml) is manual with `build-run-id` and
`artifact-name` from a successful build in this recipe repository; it never
rebuilds. Default build artifacts are `debs-<source-sha>-trixie`. Provenance records
build/source/recipe repositories, source and recipe SHAs, raw source tag, suite,
and run ID. Source SHA is not the recipe workflow run’s `head_sha`.

Builds have no publishing secrets. Publication uses repository variable
`DEB_S3_COMPONENT` and organization secret `DEB_CREDENTIALS`. Default checkout
supports public sources; private sources require explicitly wiring the optional
shared `SOURCE_READ_TOKEN` secret in the recipe caller (never a bridge token in
workflow inputs). No remote, secret, or push is configured by this local migration;
release shared CI `v2` and deploy the bridge before remote use.
