#!/usr/bin/env bash
# Build a native Debian package for Evolution 3.56.2 on amd64.
set -euo pipefail
umask 022
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
[[ $EUID != 0 ]] || { echo "Run this build as your regular user." >&2; exit 1; }
for tool in make cc pkg-config glib-compile-schemas dpkg-deb dpkg; do
    command -v "$tool" >/dev/null || { echo "Missing $tool" >&2; exit 1; }
done
arch=$(dpkg --print-architecture)
[[ $arch == amd64 ]] || { echo "This release targets amd64 only." >&2; exit 1; }
version=$(pkg-config --modversion evolution-mail-3.0)
[[ $version == 3.56.2 ]] || { echo "Expected Evolution 3.56.2 development libraries; found $version" >&2; exit 1; }
stage=$(mktemp -d)
trap 'rm -rf -- "$stage"' EXIT
make clean
make check
make
make DESTDIR="$stage" install
install -Dm644 README.md "$stage/usr/share/doc/evolution-rspamd/README.md"
install -Dm644 sample.eml "$stage/usr/share/doc/evolution-rspamd/sample.eml"
mkdir -p "$stage/DEBIAN"
cat >"$stage/DEBIAN/control" <<'CONTROL'
Package: evolution-rspamd
Version: 0.2.1
Section: mail
Priority: optional
Architecture: amd64
Maintainer: Local Build <local@localhost>
Depends: evolution (>= 3.56.2), evolution (<< 3.57), libevolution, libcamel-1.2-64t64, libglib2.0-0t64, libc6, libgtk-3-0t64
Homepage: https://thehideous.one/
X-Author: Bragi Austfjörð
X-Company: The Hideous One LTD
X-GitHub: https://github.com/TheHideousOne
Description: Show server-side spam scores and Rspamd symbols in GNOME Evolution
CONTROL
chmod 755 "$stage" "$stage/DEBIAN"
output="evolution-rspamd_0.2.1_amd64.deb"
dpkg-deb --root-owner-group --build "$stage" "$output"
dpkg-deb -I "$output"
echo "Built $output"
