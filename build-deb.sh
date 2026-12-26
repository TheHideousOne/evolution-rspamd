#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p dist
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
make clean
make check
make
make install DESTDIR="$work"
install -Dm644 debian.control "$work/DEBIAN/control"
install -Dm644 README.md sample.eml -t "$work/usr/share/doc/evolution-rspamd"
chmod 755 "$work" "$work/DEBIAN"
dpkg-deb --root-owner-group --build "$work" dist/
