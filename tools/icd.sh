#!/usr/bin/env bash
# Builds mvulkan as a driver for Khronos' loader and writes its manifest: tools/icd.sh gives target/icd/mvulkan.json.
set -euo pipefail
cd "$(dirname "$0")/.."
mcpp build -p mvulkan-icd --release
library=$(find target -type f -path '*mvulkan-icd*' \( -name 'libvulkan_mvulkan.so' -o -name 'libvulkan_mvulkan.dylib' -o -name 'vulkan_mvulkan.dll' \) | head -1)
[ -n "$library" ] || { echo "icd.sh: no driver was built" >&2; exit 1; }
mkdir -p target/icd
cat > target/icd/mvulkan.json <<JSON
{ "file_format_version": "1.0.1", "ICD": { "library_path": "$PWD/$library", "api_version": "1.4.357" } }
JSON
echo "$PWD/target/icd/mvulkan.json"
