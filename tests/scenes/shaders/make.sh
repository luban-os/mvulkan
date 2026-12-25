#!/usr/bin/env bash
# Compiles the shaders beside it into ../shaders.cppm, with the glslc of shaderc: tests/scenes/shaders/make.sh
set -euo pipefail
cd "$(dirname "$0")"
{
  echo "// Made from shaders/ by shaders/make.sh; not written by hand."
  echo "export module luban.mvulkan.test.shaders;"
  echo
  echo "import std;"
  echo
  echo "export namespace luban::mvulkan::test::shaders {"
  for f in *.vert *.frag *.comp; do
    echo; echo "inline constexpr std::uint32_t ${f/./_}[] {"
    glslc -O --target-env=vulkan1.1 -mfmt=num "$f" -o - | sed 's/^/    /; s/$/,/; s/,,$/,/'
    echo "};"
  done
  echo; echo "}  // namespace luban::mvulkan::test::shaders"
} > ../shaders.cppm
