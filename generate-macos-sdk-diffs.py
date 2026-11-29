#!/usr/bin/env python3
# SPDX-License-Identifier: AGPL-3.0-or-later
#
# This file is part of Collective Toolbox, a database and document workspace and utilities.
# Copyright (C) 2026 Collective Toolbox Developers
# Contact: info@collectivetoolbox.com
#
# This program is free software: you can redistribute it and/or modify it under
# the terms of the GNU Affero General Public License as published by the Free
# Software Foundation, either version 3 of the License, or (at your option) any
# later version.
#
# This program is distributed in the hope that it will be useful, but WITHOUT ANY
# WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
# A PARTICULAR PURPOSE.  See the GNU Affero General Public License for more details.
#
# You should have received a copy of the GNU Affero General Public License along
# with this program.  If not, see <https://www.gnu.org/licenses/>.

"""Generate vendor/vendor-macos-sdk.diff from vendor/macos-minimal-sdk-patches/."""

import os
import shutil
import stat
import subprocess
import sys
import tempfile


def slice_additional_mac_sysroot_licenses(license_consts_path):
    with open(license_consts_path, "r", encoding="utf-8") as fp:
        consts_src = fp.read()
    marker = "pub const LICENSES_ADDITIONAL_MAC_SYSROOT: &str ="
    pos = consts_src.find(marker)
    if pos == -1:
        sys.exit(f"error: {marker!r} not found in {license_consts_path}")
    rest = consts_src[pos + len(marker) :].lstrip()
    if not rest.startswith("r"):
        sys.exit(
            f"error: expected raw string literal for LICENSES_ADDITIONAL_MAC_SYSROOT in {license_consts_path}"
        )
    hashes = 0
    idx = 1
    while idx < len(rest) and rest[idx] == "#":
        hashes += 1
        idx += 1
    if idx >= len(rest) or rest[idx] != '"':
        sys.exit(
            f"error: malformed raw string literal for LICENSES_ADDITIONAL_MAC_SYSROOT in {license_consts_path}"
        )
    open_end = idx + 1
    close_delim = '"' + ("#" * hashes) + ";"
    close_pos = rest.find(close_delim, open_end)
    if close_pos == -1:
        sys.exit(
            f"error: closing delimiter {close_delim!r} not found in {license_consts_path}"
        )
    return rest[open_end:close_pos]


def make_tree_writable(root_dir):
    if not os.path.exists(root_dir):
        return
    for dirpath, dirnames, filenames in os.walk(root_dir):
        if not os.path.islink(dirpath):
            os.chmod(dirpath, stat.S_IRWXU | stat.S_IRGRP | stat.S_IXGRP | stat.S_IROTH | stat.S_IXOTH)
        for fname in filenames:
            full = os.path.join(dirpath, fname)
            if not os.path.islink(full):
                os.chmod(full, stat.S_IRUSR | stat.S_IWUSR | stat.S_IRGRP | stat.S_IROTH)
        for dname in dirnames:
            full_d = os.path.join(dirpath, dname)
            if not os.path.islink(full_d):
                os.chmod(full_d, stat.S_IRWXU | stat.S_IRGRP | stat.S_IXGRP | stat.S_IROTH | stat.S_IXOTH)


def main():
    vendor_dir = os.path.dirname(os.path.realpath(__file__))
    workspace_root = os.path.realpath(os.path.join(vendor_dir, ".."))
    patches_src = os.path.join(vendor_dir, "macos-minimal-sdk-patches")
    freebsd_src = os.path.join(vendor_dir, "freebsd-sysroot")
    cleaned_src = os.path.join(vendor_dir, "macos-minimal-sdk-cleaned")
    license_consts_path = os.path.join(
        workspace_root, "src/build_support/license_consts.rs"
    )
    out_diff = os.path.join(vendor_dir, "vendor-macos-sdk.diff")

    additional_licenses = slice_additional_mac_sysroot_licenses(license_consts_path)

    tmp_root = tempfile.mkdtemp(prefix="ctb-macos-sdk-diff-", dir="/tmp")
    try:
        # 1) Copy macos-minimal-sdk-patches into a /tmp folder.
        patched_dir = os.path.join(tmp_root, "patched")
        shutil.copytree(patches_src, patched_dir, symlinks=True)
        make_tree_writable(patched_dir)

        # 2) Trim any text *exactly* matching LICENSES_ADDITIONAL_MAC_SYSROOT.
        for dirpath, _, filenames in os.walk(patched_dir):
            for fname in filenames:
                fpath = os.path.join(dirpath, fname)
                if os.path.islink(fpath):
                    continue
                with open(fpath, "r", encoding="utf-8") as fp:
                    content = fp.read()
                if additional_licenses in content:
                    content = content.replace(additional_licenses, "")
                    with open(fpath, "w", encoding="utf-8") as fp:
                        fp.write(content)

        # 3) Copy freebsd-sysroot and macos-minimal-sdk-cleaned into a /tmp directory.
        orig_dir = os.path.join(tmp_root, "original")
        os.makedirs(orig_dir)
        shutil.copytree(
            freebsd_src, os.path.join(orig_dir, "freebsd-sysroot"), symlinks=True
        )
        shutil.copytree(
            cleaned_src,
            os.path.join(orig_dir, "macos-minimal-sdk-cleaned"),
            symlinks=True,
        )
        make_tree_writable(orig_dir)

        # 4) Delete any file without a corresponding file at the same exact path
        #    in macos-minimal-sdk-patches.
        for sub in ("freebsd-sysroot", "macos-minimal-sdk-cleaned"):
            sub_orig = os.path.join(orig_dir, sub)
            for dirpath, dirnames, filenames in os.walk(sub_orig, topdown=False):
                for entry in list(filenames) + list(dirnames):
                    full_orig = os.path.join(dirpath, entry)
                    if os.path.islink(full_orig) or os.path.isfile(full_orig):
                        rel = os.path.relpath(full_orig, orig_dir)
                        corresponding_patched = os.path.join(patched_dir, rel)
                        if not os.path.lexists(corresponding_patched):
                            os.unlink(full_orig)
                if dirpath != sub_orig and not os.listdir(dirpath):
                    os.rmdir(dirpath)
            if os.path.isdir(sub_orig) and not os.listdir(sub_orig):
                os.rmdir(sub_orig)

        # 5) diff -uraN the two resulting /tmp folders into vendor-macos-sdk.diff.
        with open(out_diff, "wb") as out_fp:
            proc = subprocess.run(
                ["diff", "-uraN", "original", "patched"],
                cwd=tmp_root,
                stdout=out_fp,
                stderr=subprocess.PIPE,
            )
        if proc.returncode not in (0, 1):
            sys.stderr.write(proc.stderr.decode("utf-8", errors="replace"))
            sys.exit(f"error: diff failed with exit code {proc.returncode}")

        with open(out_diff, "r", encoding="utf-8", errors="replace") as fp:
            line_count = sum(1 for _ in fp)
        print(f"Generated {out_diff} ({line_count} lines)")
    finally:
        make_tree_writable(tmp_root)
        shutil.rmtree(tmp_root)


if __name__ == "__main__":
    main()
