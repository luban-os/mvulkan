# cards

Lists the graphics cards of this system with their drivers and memory: a program written with Khronos' own C++ module
(`import vulkan;`), over mvulkan.

```bash
OPENHAL_GPU=<path of openhal-gpu> mcpp run
```

```
<the device's name> (DiscreteGpu), <its vendor>, Vulkan 1.4
  heap 0 of 16376 MiB: { DeviceLocal }
  heap 1 of 48027 MiB: { HostVisible | HostCoherent }
```

The one thing it names of mvulkan is `get_instance_proc_addr`, which Vulkan-Hpp's dispatcher takes. Everything after it is
Vulkan.
