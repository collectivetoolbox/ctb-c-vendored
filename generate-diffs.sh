#!/usr/bin/env bash

packages=(
  "boa_engine"
  "boa_runtime"
  "capacity_builder"
  "ctrlc"
  "datasketches"
  "DefinitelyTyped-partial"
  "deno_semver"
  "egui"
  "egui_software_backend"
  "egui-winit"
  "freebsd-sysroot"
  "libc"
  "matchbox_socket"
  "regress"
  "RustPython-f51f27c949a5675a5902e55e32139abbf852dfc5"
  "seabios"
  "smithay-clipboard"
  "softbuffer"
  "sysinfo"
  "tantivy"
  "tinywasm"
  "tiny-xlib"
  "turso_core"
  "turso_sdk_kit"
#  "TypeScript" - see generate-typescript-diff.sh - separate file due to long time to generate
  "undici"
  "v86"
  "seabios"
  "voprf"
  "warcat"
  "wayland-scanner"
  "winit"
  "x11rb"
  "xkbcommon-rs"
  "yaxi"
  "zbus_xml"
)

find diff-tmp -exec chmod u+w {} \;
rm -r diff-tmp
mkdir diff-tmp
cd diff-tmp || exit 1

[[ -f ../vendor.diff ]] && rm ../vendor.diff
for pkg in "${packages[@]}"; do
    cp -r ../upstream-for-reference/"$pkg" ./original-"$pkg"
    cp -r ../"$pkg" ./"$pkg"
    find . -exec chmod u+w {} \;
    if [[ "$pkg" == "egui_software_backend" ]] ; then
        rm -r ./original-egui_software_backend/examples
    fi
    diff -uraN original-"$pkg" ./"$pkg"  >> ../vendor.diff || true
done
cd .. || exit 1
rm -r diff-tmp
