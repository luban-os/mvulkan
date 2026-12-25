# direct

What this system's own Vulkan driver makes of the pictures and sums in [tests/scenes](../../tests/scenes): a file each, for
the tests to compare mvulkan's with, byte for byte.

```bash
mcpp run -- <directory>         # then run the tests with MVULKAN_DIRECT=<directory>
```

The driver has to be the one the provider uses: `VK_DRIVER_FILES` names it to both.
