# Architecture

`mvulkan` implements Vulkan for a program that can load no driver of its system. It serves any program written for Vulkan, by
Khronos' functions and nothing else. The one idea is that a driver has two halves that need not lie in one process: what a
program calls is written down here, and carried out where the card's own driver is.

## The problem

- A card's driver is a library of one system, one kernel and one C library. An ok image, which is the same bytes on every
  system, cannot load it; nor may a program that is kept from the system.
- Most calls answer nothing and there are thousands in a frame, so going to another process with each is out of the question.
- What a program maps it writes at any time and tells nobody, so that memory has to be the same on both sides.
- Waiting for the card must hold back only the thread that waits.

## The model

| Term | Definition |
|---|---|
| provider | the program that holds the system's driver, one for each program that draws (openhal §11; ohal's `openhal-gpu`) |
| command | one call of Vulkan as bytes: what it is given, and of what it gives the shape (`luban.venus`) |
| ring | shared memory one side writes commands to and the other reads, in their order |
| reply | what a command answers, written to shared memory its caller named |
| number | how both sides name an object; it is chosen here, and is its handle |
| session | the program's provider with its rings, from the first instance, or from `prepare`, until the program ends or the provider is gone |

## Parts

```text
  your program ── vkGetInstanceProcAddr, or `import vulkan;`
        │
  luban.mvulkan            a function for each command, by its name, version and extension
        ├── windows        surfaces and swapchains, which are this side's alone: images, and a copy of each that is shown
        ├── instance · device · memory · recording · descriptors · pipelines     what is not carried as it is
        ├── call           recorded, sent and left, or sent and waited for
        ├── ring           the writer's end of a ring; replies
        └── provider       started, or given: the connection, shared memory, being told
        │
  luban.venus              Vulkan's commands as bytes, made from Khronos' registry
  openhal.gpu · openkal    what crosses the connection; files, mappings, connections and processes
```

A function of Vulkan is not written by hand. Its command is a struct with the parameters as members (`luban.venus.commands`),
the function is made of the struct, and one of three pieces of code carries it. The modules named above hold the commands of
which that is not enough: about sixty of 289.

## How it goes

A frame of an image that draws:

1. `vkCmdDraw` appends some thirty bytes to the command buffer. Every 16 KiB, and when recording ends, they go into the ring;
   the provider reads them while more are recorded.
2. `vkQueueSubmit` is written behind them and comes back at once.
3. `vkWaitForFences` takes a ring of its own, has it wait until the first ring has come so far, and writes the call there with
   a place for the reply. The thread looks at the ring's head for some microseconds, then asks to be told and sleeps.
4. The pixels are in the memory the program mapped: the card wrote them there, and nobody copied them.

With a window, `vkQueuePresentKHR` submits a copy of the picture into such memory and comes back; a thread waits for it and
tells the window where it lies (`Picture`): a file with no name, an offset and a stride. A window that is another program's --
one of opensal's surfaces, one of openhal's displays -- gives that program the file once and names it for each picture, so that
the picture is copied by the card alone until it is drawn on a screen. The window says by returning when it wants the next, and
the memory of a picture that is seen is not written until a later one is.

## Decisions

| Decision | Why |
|---|---|
| The commands are Vulkan's, not a protocol of our own | what a call means is said by Khronos; the format, Mesa's Venus, has a name for each and is what a Linux in a virtual machine writes as well |
| Memory a program maps is a file it makes, and the driver takes it | every system has it (openkal), where handing out a driver's memory is each system's own way; measured on two drivers at no cost |
| A handle is a number; only what commands are given to is an object here | nothing to look up, allocate or free for most objects, and no lock |
| Waiting has rings of its own | a command that waits in a ring holds back what is behind it |
| Commands that only a lack of memory can fail are not waited for | submitting and binding are as quick as recording; when one does fail the provider ends the conversation, and the device is lost |
| What has no meaning is not sent | Vulkan lets a program leave anything there, and the provider ends the conversation at a number that names nothing |

## Limits

- A window is what the program gives (`luban::mvulkan::Window`). A picture is copied once, by the card, into memory the window
  can give on; that a system shows a card's own memory is not made use of. The surfaces of a system (`VK_KHR_xlib_surface` and its like) are not there, and pictures are shown in the order they
  came (`FIFO`).
- Extensions are those Mesa's format has names for. Ray tracing, shader objects, several draws in one call and descriptor
  buffers are not among them, and a program is told so.
- Copies between an image and a program's memory without a buffer (`hostImageCopy`), and sharing with another program outside
  of Vulkan, are not offered.
- A program's allocation callbacks are not called, and layers are not loaded: they lie above a driver.
- The provider is there on Linux on x86_64, on Windows and, over MoltenVK, on macOS; on Linux on arm64 it has no Vulkan loader
  yet. What Metal leaves out of Vulkan a program is not told: Mesa's format has no name for `VK_KHR_portability_subset`.
