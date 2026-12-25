# mvulkan

A Vulkan driver that belongs to no platform: it writes what a program asks as commands, and a provider beside it, which
holds the graphics card, carries them out.

A part of [Luban OS](https://github.com/luban-os/luban), and of use without it. C++23 modules over
[openkal](https://github.com/openkal-org/openkal) and [openhal](https://github.com/openlifa/openhal): one image runs on
Linux, macOS and Windows.

> **Status: being built.** Nothing here draws yet. What it rests on was measured: over a real card the pixels are those
> of a direct call, and a frame of a thousand draws takes a third of a millisecond longer.

```cpp
import vulkan;      // Khronos' own module; the program is the same with mvulkan and with a system's driver

auto instance = vk::raii::Context{}.createInstance({});
```

| Part | What it is |
|---|---|
| `luban.mvulkan` | the driver: Vulkan's C functions over openhal's `gpu` |
| `luban.venus` (`modules/venus`) | Vulkan's commands as bytes, made from Khronos' registry; both ends use it |

The provider is `openhal-gpu` of [ohal](https://github.com/luban-os/ohal), a program built for its system.

## What it is not

- Not a new way to draw: a program is written for Vulkan, by its specification.
- Not a driver of a card: shaders are compiled and run by the system's own driver, behind the provider.
- Not Mesa's Venus, whose format of commands it speaks: each end can be tried against Mesa's and virglrenderer's.

## Build and test

```bash
xlings install                          # the tools of .xlings.json
mcpp test --workspace                   # natively
```

## License

Apache-2.0.
