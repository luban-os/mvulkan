# luban.mvulkan-icd

mvulkan as a driver of Khronos' Vulkan loader (an installable client driver), so that a program built for its system draws by
it without knowing: to try a program with mvulkan, to keep one from the card's own driver, and for Khronos' conformance tests.

```bash
tools/icd.sh                                                    # builds it and writes target/icd/mvulkan.json
export VK_DRIVER_FILES=$PWD/target/icd/mvulkan.json             # what the program's loader finds
export OPENHAL_GPU=<path of openhal-gpu>                        # the provider
export OPENHAL_GPU_DRIVER_FILES=<the manifest of a driver>      # what the provider's loader finds
vulkaninfo --summary
```

Without the last one the provider would be told of mvulkan alone, which refuses to be a driver behind itself, and there would
be no card.

A program in an image needs none of this: it has the driver in it ([mvulkan](../../README.md)).
