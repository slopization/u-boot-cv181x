# Debian recipe for SG2002 U-Boot/OpenSBI

This repository retains its existing recipe path, `main` branch and Git history.
It contains Debian packaging only. Firmware sources now live in the separate
`slopization/u-boot-cv181x` repository, branch `master` (local sibling
`../u-boot-cv181x`). Initial source commit:
`72a958c09b5d16aaa7f7de1ae89d944a51af27ca`.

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

Existing workflow callers are left for the coordinated CI migration. Shared CI,
root documentation, publishing configuration and credentials were not changed
by this split. Vendor blob redistribution terms remain unknown; see
`debian/copyright` and the source README before redistributing firmware.
