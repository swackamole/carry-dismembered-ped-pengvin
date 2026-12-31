#!/bin/bash
# Builds the mod and the release zip into dist/. Needs gcc and zip.
set -euo pipefail
cd "$(dirname "$0")"
id=carry-dismembered-ped
mkdir -p "dist/$id"
gcc -std=gnu11 -O2 -Wall -Wextra -fPIC -shared -fvisibility=hidden -Iinclude src/carry_dismembered_ped.c \
  -o "dist/$id/libcarry_dismembered_ped.so" -Wl,-z,defs -Wl,--build-id=none
strip "dist/$id/libcarry_dismembered_ped.so"
cp mod/mod.toml LICENSE "dist/$id/"
(cd dist && zip -qrX "$id-pengvin.zip" "$id")
echo "dist/$id-pengvin.zip"
