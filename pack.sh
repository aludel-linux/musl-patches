#!/bin/bash
# Makes the archive the recipes in github.com/aludel-linux/overlay fetch from the releases of this repository. The same patches
# give the same archive, byte for byte, so its checksum can stand in the recipes beforehand.
#   ./pack.sh DIRECTORY [OVERLAY]     with OVERLAY it also says whether the recipes there know this archive
# Changed patches need a new number, here and in the recipes: what is published stays as it is.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd) n=aludel-musl-patches-1
mkdir -p "$1"; out=$(cd "$1" && pwd); t=$(mktemp -d); trap 'rm -rf "$t"' EXIT
mkdir "$t/$n"; cp -r "$here"/{licenses,mimalloc,nvidia} "$t/$n/"
find "$t/$n" -type d -exec chmod 755 {} +; find "$t/$n" -type f -exec chmod 644 {} +
tar -C "$t" --sort=name --owner=0 --group=0 --numeric-owner --mtime=@0 --format=ustar -cf "$t/$n.tar" "$n"
xz -9e -T1 --check=crc64 "$t/$n.tar"; mv "$t/$n.tar.xz" "$out/"; echo "$out/$n.tar.xz"
[[ ${2-} ]] || exit 0
line="DIST $n.tar.xz $(stat -c %s "$out/$n.tar.xz") BLAKE2B $(b2sum < "$out/$n.tar.xz" | cut -d' ' -f1) SHA512 $(sha512sum < "$out/$n.tar.xz" | cut -d' ' -f1)"
for m in musl libnvcompat; do
	grep -qxF "$line" "$2/sys-libs/$m/Manifest" || { echo "$2/sys-libs/$m/Manifest does not have this archive; its line has to be:"; echo "$line"; bad=1; }
done
exit ${bad:-0}
