#!/usr/bin/env bash
# A graphics card for a machine without one, its provider, and what its own driver draws, named to the steps after this:
#   VK_DRIVER_FILES  Mesa's lavapipe, from xlings
#   OPENHAL_GPU      ohal's openhal-gpu, built here from the commit below
#   MVULKAN_DIRECT   the pictures of tests/scenes by lavapipe itself (tools/direct)
set -euo pipefail
ohal=65e8bdbb118ad9adc273ebc6a2a1cd773fddc17a
root=$PWD; work=${RUNNER_TEMP:-$PWD/target}/card; mkdir -p "$work"
for attempt in 1 2 3 4 5; do
  if xlings install -y mesa-lavapipe; then break; fi
  [ "$attempt" != 5 ] || { echo "::error::lavapipe could not be installed"; exit 1; }
  sleep 30
done
export VK_DRIVER_FILES
VK_DRIVER_FILES=$(find "$HOME/.xlings/data/xpkgs/xim-x-mesa-lavapipe" -name 'lvp_icd*.json' | sort | tail -1)
[ -n "$VK_DRIVER_FILES" ] || { echo "::error::lavapipe has no manifest"; exit 1; }

git init -q "$work/ohal"; cd "$work/ohal"
git fetch -q --depth 1 https://github.com/luban-os/ohal.git "$ohal"; git checkout -q FETCH_HEAD
mcpp build -p gpu --release
provider=$(find "$PWD/target" -type f -name openhal-gpu | head -1)
[ -n "$provider" ] || { echo "::error::no openhal-gpu was built"; exit 1; }

cd "$root/tools/direct"; mcpp run -- "$work/direct"
[ -z "${GITHUB_ENV:-}" ] || printf '%s\n' "VK_DRIVER_FILES=$VK_DRIVER_FILES" "OPENHAL_GPU=$provider" "MVULKAN_DIRECT=$work/direct" | tee -a "$GITHUB_ENV"
