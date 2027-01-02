# mvulkan

A Vulkan driver that belongs to no platform: it writes what a program asks as commands, and a provider beside it, which
holds the graphics card, carries them out.

A part of [Luban OS](https://github.com/luban-os/luban), and of use without it. C++23 modules over
[openkal](https://github.com/openkal-org/openkal) and [openhal](https://github.com/openlifa/openhal): one image runs on
Linux, macOS and Windows.

> **Status: in development.** Vulkan 1.4, with pictures shown in a window the program gives. What a card draws by it is to
> the byte what it draws by its own driver: an NVIDIA card and Mesa's software driver, for a program and for an ok image ([tests/scenes](tests/scenes)). In
> a sample of 75,769 of Khronos' conformance tests, whatever passes by the driver itself passes by mvulkan, or asks for an
> extension it does not have ([tools/conformance](tools/conformance)).

```cpp
import vulkan;              // Khronos' own module
import luban.mvulkan;

vk::detail::DispatchLoaderDynamic of(luban::mvulkan::get_instance_proc_addr);
auto instance = vk::createInstanceUnique({}, nullptr, of);      // from here on it is Vulkan (examples/cards)
```

| Part | What it is |
|---|---|
| `luban.mvulkan` | the driver: Vulkan's functions over openhal's `gpu` ([architecture](docs/architecture.md)) |
| `luban.venus` (`modules/venus`) | Vulkan's commands as bytes, made from Khronos' registry; both ends use it |

The provider is `openhal-gpu` of [ohal](https://github.com/luban-os/ohal), a program built for its system. The first instance
starts it, or `prepare` before: the one `OPENHAL_GPU` names, or the one beside the program or on `PATH`. `OPENHAL_GPU=local:<path>` connects
instead to whoever gives cards there, as luban does for a run.

## What it is not

- Not a new way to draw: a program is written for Vulkan, by its specification.
- Not a driver of a card: shaders are compiled and run by the system's own driver, behind the provider.
- Not Mesa's Venus, whose format of commands it speaks: each end can be tried against Mesa's and virglrenderer's.

## Build and test

```bash
xlings install                          # the tools of xlings.toml
mcpp test --workspace                   # OPENHAL_GPU names a provider for what needs a card
```

## License

Apache-2.0.
