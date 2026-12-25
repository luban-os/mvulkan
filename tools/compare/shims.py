"""Makes the two C files by which compare.cpp reaches the reference's coder: shims.py <repository> <work directory>."""
import pathlib, re, sys

root, work = map(pathlib.Path, sys.argv[1:])
text = (root / "modules/venus/src/generated/commands.cppm").read_text(encoding="utf-8")
ours = {}    # a command's number and members, as luban.venus has them
for m in re.finditer(r"^struct (vk\w+) \{\n    static constexpr std::int32_t kNumber = (\d+);\n(.*?)    static void each", text, re.S | re.M):
    ours[m[1]] = (int(m[2]), re.findall(r"^    (.*?)(\w+) \{\};$", m[3], re.M))

headers = {side: "\n".join(p.read_text() for p in sorted((work / "reference" / side).glob("*.h"))) for side in ("driver", "renderer")}
taken = {m[1]: [a.split()[-1].lstrip("*").split("[")[0] for a in m[2].split(",") if a.strip()]
         for m in re.finditer(r"^static inline void vn_encode_(vk\w+)\(struct vn_cs_encoder \*enc, VkCommandFlagsEXT cmd_flags(.*?)\)\n", headers["driver"], re.M)}
replies = set(re.findall(r"^static inline void vn_encode_(vk\w+)_reply\(", headers["renderer"], re.M))


def struct(name):
    return f"struct our_{name} {{ " + " ".join(f"{t}{n};" for t, n in ours[name][1]) + " };\n"


both = [n for n in ours if n in taken]
missing = sorted(set(ours) - set(taken))
if missing:
    print("the reference has none of these:", ", ".join(missing))

out = '#include "vn_protocol_driver.h"\n\n' + "".join(map(struct, both))
out += "\nsize_t reference_command(int number, uint32_t flags, const void *of, uint8_t *at, size_t room)\n{\n    struct vn_cs_encoder enc = { at, 0, room };\n    switch (number) {\n"
for n in both:
    out += f"    case {ours[n][0]}: {{ const struct our_{n} *c = of; vn_encode_{n}(&enc, flags{''.join(', c->' + a for a in taken[n])}); (void)c; break; }}\n"
out += "    default: return (size_t)-1;\n    }\n    return enc.size;\n}\n"
(work / "src/driver.c").write_text(out)

out = '#include "vn_protocol_renderer.h"\n\n' + "".join(map(struct, both))
out += "\nsize_t reference_reply(int number, const void *of, uint8_t *at, size_t room)\n{\n    struct vkr_cs_encoder enc = { at, 0, room };\n    switch (number) {\n"
for n in both:
    if n not in replies:
        continue
    fields = [f for _, f in ours[n][1]]
    out += f"    case {ours[n][0]}: {{ const struct our_{n} *c = of; struct vn_command_{n} r = {{0}}; " + " ".join(f"r.{f} = (void *)c->{f};" if "*" in t and f != "ret" else f"r.{f} = c->{f};" for t, f in ours[n][1] if f not in ("blendConstants", "combinerOps")) + f" vn_encode_{n}_reply((struct vn_cs_encoder *)&enc, &r); break; }}\n"
out += "    default: return (size_t)-1;\n    }\n    return enc.size;\n}\n"
(work / "src/renderer.c").write_text(out)
print(f"{len(both)} commands are compared, {len(replies & set(both))} with their replies")
