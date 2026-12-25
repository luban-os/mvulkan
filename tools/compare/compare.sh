#!/usr/bin/env bash
# Every command of luban.venus, filled at random, against the coder Mesa and virglrenderer use: a command and its reply have
# to be the same bytes from both. Needs git, a C compiler and python3 (a virtual environment is made for mako).
#   tools/compare/compare.sh [<times each>] [<seed>]
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../.." && pwd); work="$root/target/compare"
commit=c26b440a5fb6a861b7e38deeeb18aed786d3ae6b    # venus-protocol, whose registry luban.venus is made from as well
mkdir -p "$work/src" "$work/reference"
if [ "$(git -C "$work/protocol" rev-parse HEAD 2>/dev/null)" != "$commit" ]; then
  rm -rf "$work/protocol"; git init -q "$work/protocol"
  git -C "$work/protocol" fetch -q --depth 1 https://gitlab.freedesktop.org/virgl/venus-protocol.git "$commit"
  git -C "$work/protocol" checkout -q FETCH_HEAD
fi
[ -x "$work/python/bin/python" ] || { python3 -m venv "$work/python"; "$work/python/bin/pip" -q install mako; }
cd "$work"
echo "/* made for tools/compare */" > banner
for side in driver renderer; do
  mkdir -p "reference/$side"
  "$work/python/bin/python" protocol/vn_protocol.py --banner banner --outdir "reference/$side" $([ $side = renderer ] && echo --renderer)
done
python3 "$here/shims.py" "$root" "$work"
cp "$here/vn_cs.h" "$here/vn_ring.h" "$here/vkr_cs.h" reference/ 2>/dev/null || true
sed "s|@ROOT@|$root|" "$here/package.toml" > mcpp.toml
cp "$here/compare.cpp" src/main.cpp
mcpp build --release
"$(find target -type f -name compare -path '*/bin/*' | head -1)" "${1:-200}" "${2:-1}"
