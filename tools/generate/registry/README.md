# The registry's parser

From Mesa's [venus-protocol](https://gitlab.freedesktop.org/virgl/venus-protocol), commit
`c26b440a5fb6a861b7e38deeeb18aed786d3ae6b`, unchanged, under the MIT license (`LICENSE`):

| File | What it is |
|---|---|
| `vkxml.py` | reads Khronos' `vk.xml` |
| `VK_EXT_command_serialization.xml` | the number of each command |
| `VK_MESA_venus_protocol.xml` | the commands of the protocol itself: rings, streams, resources |

`vk.xml` is not here: it is `registry/vk.xml` of the Vulkan-Headers release `modules/venus/mcpp.toml` names.
