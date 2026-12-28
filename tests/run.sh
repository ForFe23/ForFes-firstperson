#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT
cc -std=c11 -Wall -Wextra -Werror -Isrc src/camera.c tests/test_camera.c -o "$tmp/camera"
"$tmp/camera"
for t in notify auto session; do
  cc -std=c11 -Wall -Wextra -Werror -Isrc "tests/test_$t.c" -o "$tmp/$t"
  "$tmp/$t"
done
