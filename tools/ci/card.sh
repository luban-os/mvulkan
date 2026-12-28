#!/usr/bin/env bash
# A graphics card for a machine without one, its provider, and what its own driver draws, named to the steps after this:
#   VK_DRIVER_FILES  the driver ohal's tools/ci/card.sh installs: Mesa's lavapipe, or MoltenVK on macOS
#   OPENHAL_GPU      ohal's openhal-gpu, built here from the commit below
#   MVULKAN_DIRECT   the pictures of tests/scenes by that driver itself (tools/direct)
set -euo pipefail
ohal=1072b14499959a16361f890b739001d252ac668e
native() { if command -v cygpath > /dev/null; then cygpath -m "$1"; else echo "$1"; fi; }    # as a program of this system has it
export GITHUB_ENV=${GITHUB_ENV:-/dev/null}
root=$PWD; work=$(native "${RUNNER_TEMP:-$PWD/target}")/card; mkdir -p "$work"

git init -q "$work/ohal"; cd "$work/ohal"
git fetch -q --depth 1 https://github.com/luban-os/ohal.git "$ohal"; git checkout -q FETCH_HEAD
rm -f xlings.toml    # it names tools for those who work there, and xlings would want them installed there as well
bash tools/ci/card.sh > "$work/said" || { cat "$work/said"; exit 1; }
VK_DRIVER_FILES=$(sed -n 's/^VK_DRIVER_FILES=//p' "$work/said" | tail -1); export VK_DRIVER_FILES
mcpp build -p modules/gpu --release
provider=$(find "$work/ohal/target" -type f \( -name openhal-gpu -o -name openhal-gpu.exe \) | head -1)
[ -n "$provider" ] || { echo "::error::no openhal-gpu was built"; exit 1; }

cd "$root/tools/direct"; mcpp run -- "$work/direct"
printf '%s\n' "VK_DRIVER_FILES=$VK_DRIVER_FILES" "OPENHAL_GPU=$provider" "MVULKAN_DIRECT=$work/direct" | tee -a "$GITHUB_ENV"
