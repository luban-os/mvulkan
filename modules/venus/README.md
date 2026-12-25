# luban.venus

Vulkan's commands as bytes, in the format of Mesa's Venus. Both ends of openhal's `gpu` use it: the driver, `luban.mvulkan`,
and the provider, `openhal-gpu` of [ohal](https://github.com/luban-os/ohal).

```cpp
import luban.venus;

namespace venus = luban::venus;
venus::Writer writer{bytes, ids};            // ids.number_of(handle): the number an object goes by
writer.command(venus::command::vkCreateBuffer{.device = device, .pCreateInfo = &info, .pBuffer = &buffer});
```

| Module | What it holds |
|---|---|
| `luban.venus.coder` | the ways through a list of members: a command written (`Writer`) and read (`Reader`, into an `Arena`), its reply written and read (`Reply_reader`) |
| `luban.venus.structs` | what each struct holds, in the order of the wire, and what may follow it in a chain |
| `luban.venus.commands` | each command as a struct of what it is given and gives, by its own name; `Functions`, a driver's |

The last two are made from Khronos' registry by `tools/generate/generate.py`: a member is listed once, and every way through
it reads that line. A new version of Vulkan is a new list.

- What is read is not trusted: a reader ends within its bytes and its arena, whatever they hold.
- What it does not carry is said when the lists are made: pointers to functions, and memory only the caller has.
- It knows no ring, no connection and no driver.

`mcpp test` runs its cases, in the repository's `tests/unit`. `tools/compare/compare.sh` holds every command, filled at
random, against Mesa's own coder: the bytes have to be the same.
