# AGENTS.md

`luban-os/mvulkan` owns a Vulkan driver and nothing else ([README.md](README.md)).

- **It belongs to no platform.** openkal for what it asks of a system, openhal's `gpu` for what it asks of a card. It knows
  no dma-buf, sync file, DRM node or window system, and does not ask which system it is on.
- **It draws nothing.** A command is written down and carried out by the provider, ohal's `openhal-gpu`, which is a program
  of its own. Never import `ohal` or `luban`: whoever starts a program gives it the connection.
- **Vulkan is Khronos'.** What a call means is said in its specification; nothing is added to it, and an extension is
  reported only where it is held.
- **The format is Venus's** (`modules/venus`). Each end works with Mesa's and virglrenderer's other end; what breaks that is
  a defect.
- **Lists are made, not written.** `modules/venus/src/generated` comes from Khronos' registry by `tools/generate`; a change
  there is a change of the generator, and `tools/compare/compare.sh` has to say that the bytes are the reference's.

## Code

- C++23 modules, `import std;`. **A module is one `.cppm`**: the exported interface first, then
  `module :private;` with every implementation, the declarations nothing else needs and the imports only they
  need. No implementation unit. Before the fragment: no unnamed namespace, namespace-scope `static` or using directive.
  A module of templates is its interface alone.
- **No platform code**: no preprocessor branch, no question about which system this is, and no header but
  `vulkan/vulkan_core.h`, which is Vulkan's interface.
- What the other side sends is not trusted. What can fail returns `std::expected`, or Vulkan's own result.
- Types are `PascalCase`, functions and variables `snake_case`, constants `kName`, members end in `_`. Vulkan's names stay as
  they are. Loops nest at most two levels. A comment states why, not what the next line does.
- Dependencies are the standards and general libraries `tools/allowed.txt` lists.

## Tests, documents, changes

- Tests are mcpplibs.mtest programs (`tests/unit`, and `tests/driver` for what needs a card); a case names the requirement of `tests/ledgers/` it meets with
  `clause{"ID"}`.
- `tools/conformance` compares Khronos' conformance tests by a card's own driver and by mvulkan; the nightly job takes another
  sample each time. What it finds gets a case of its own in `tests/driver`.
- One image for each processor is built once and runs on Linux, macOS and Windows (`.github/workflows/ci.yml`).
- Each package has a `README.md` of at most 50 lines. `docs/` states what is implemented, in declarative sentences; what is
  planned is not in it.
- Every change is a pull request; commits are `<type>: <description>`, English, without attribution lines.
  `python3 -I tools/lint.py` checks what can be checked.
