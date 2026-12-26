#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p dist
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
id=org.gnome.Evolution.Extension.rspamd
out="$PWD/dist/$id-0.2.1-x86_64.flatpak"
parent=$(flatpak info --show-commit org.gnome.Evolution//stable)
test "$parent" = "$(cat "$id-0.2.1-x86_64.flatpak.parent-commit")" || { echo "Evolution parent commit mismatch"; exit 1; }
mkdir "$work/src"
cp Makefile *.c *.h *.in *.gschema.xml sample.eml "$work/src/"
patch -d "$work/src" -p1 < flatpak-settings.patch
cp "$id.json" "$work/"
cd "$work"
flatpak-builder --arch=x86_64 --repo=repo build "$id.json"
flatpak build-bundle --runtime --arch=x86_64 repo "$out" "$id" stable
echo "$parent" > "$out.parent-commit"
cd "$(dirname "$out")"
sha256sum "$(basename "$out")" > "$out.sha256"
