#!/usr/bin/env bash
# Khronos' conformance tests (dEQP-VK) over mvulkan, compared with the same card's own driver (conformance.py):
#   VK_DRIVER_FILES=<a driver's manifest> OPENHAL_GPU=<openhal-gpu> tools/conformance/conformance.sh [--of 100] [--seed 1] [--jobs 4]
#   [--only <expression>]
# The tests are fetched and built once, in target/conformance or where CONFORMANCE says: some 4 GB, and a while. Needs git,
# cmake, ninja, python3 and a C++ compiler of the system.
set -euo pipefail
tag=vulkan-cts-1.4.6.2
root=$(cd "$(dirname "$0")/../.." && pwd); work=${CONFORMANCE:-$root/target/conformance}
tests=$work/build/external/vulkancts/modules/vulkan
if [ ! -x "$tests/deqp-vk" ]; then
  [ -d "$work/source/.git" ] || git clone -q --depth 1 -b "$tag" https://github.com/KhronosGroup/VK-GL-CTS.git "$work/source"
  python3 "$work/source/external/fetch_sources.py"
  cmake -S "$work/source" -B "$work/build" -G Ninja -DCMAKE_BUILD_TYPE=Release -DDEQP_TARGET=vulkan_headless -DSELECTED_BUILD_TARGETS=deqp-vk \
    ${CONFORMANCE_CC:+-DCMAKE_C_COMPILER=$CONFORMANCE_CC} ${CONFORMANCE_CXX:+-DCMAKE_CXX_COMPILER=$CONFORMANCE_CXX}
  ninja -C "$work/build" deqp-vk
  # What a run needs: the program, its files and the lists of cases.
  mkdir -p "$work/lists"; cp -r "$work/source/external/vulkancts/mustpass/main/vk-default" "$work/lists/"
fi
"$root/tools/icd.sh"
export MVULKAN_ICD=$root/target/icd/mvulkan.json
exec python3 -I "$root/tools/conformance/conformance.py" "$tests" "$work/lists/vk-default" "$@"
