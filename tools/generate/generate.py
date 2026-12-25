"""Makes luban.venus's lists of Vulkan's structs and commands from Khronos' registry.

    python3 tools/generate/generate.py <vk.xml>

vk.xml is the one of the Vulkan-Headers modules/venus/mcpp.toml names (registry/vk.xml); `registry/` holds the parser of
Mesa's venus-protocol and the two registries of its own, which number the commands (registry/README.md).
What is left out, and why, is said on standard output.
"""
import pathlib, re, sys
from xml.etree import ElementTree

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE / "registry"))
from vkxml import VkRegistry, VkType  # noqa: E402

OUT = HERE.parent.parent / "modules/venus/src/generated"

# The extensions both ends know beside Vulkan's own versions, all of them Venus's as well: another would not be read there.
# One that a version of Vulkan took in whole needs no line: its commands and structs are that version's, by other names.
EXTENSIONS = """
    VK_EXT_4444_formats VK_EXT_extended_dynamic_state VK_EXT_extended_dynamic_state2 VK_EXT_texel_buffer_alignment
    VK_EXT_command_serialization VK_MESA_venus_protocol VK_KHR_calibrated_timestamps VK_KHR_depth_clamp_zero_one
    VK_KHR_fragment_shader_barycentric VK_KHR_fragment_shading_rate VK_KHR_maintenance7 VK_KHR_maintenance8
    VK_KHR_maintenance9 VK_KHR_pipeline_library VK_KHR_shader_clock VK_KHR_shader_maximal_reconvergence
    VK_KHR_shader_quad_control VK_KHR_shader_relaxed_extended_instruction VK_KHR_shader_subgroup_uniform_control_flow
    VK_KHR_unified_image_layouts VK_KHR_workgroup_memory_explicit_layout VK_KHR_cooperative_matrix
    VK_KHR_compute_shader_derivatives VK_KHR_robustness2 VK_KHR_shader_bfloat16
    VK_EXT_attachment_feedback_loop_dynamic_state VK_EXT_attachment_feedback_loop_layout VK_EXT_blend_operation_advanced
    VK_EXT_border_color_swizzle VK_EXT_color_write_enable VK_EXT_conditional_rendering VK_EXT_conservative_rasterization
    VK_EXT_custom_border_color VK_EXT_depth_bias_control VK_EXT_depth_clamp_control VK_EXT_depth_clip_control
    VK_EXT_depth_clip_enable VK_EXT_depth_range_unrestricted VK_EXT_dynamic_rendering_unused_attachments
    VK_EXT_extended_dynamic_state3 VK_EXT_external_memory_acquire_unmodified VK_EXT_fragment_shader_interlock
    VK_EXT_graphics_pipeline_library VK_EXT_image_2d_view_of_3d VK_EXT_image_sliced_view_of_3d VK_EXT_image_view_min_lod
    VK_EXT_legacy_dithering VK_EXT_legacy_vertex_attributes VK_EXT_memory_budget VK_EXT_mesh_shader
    VK_EXT_multisampled_render_to_single_sampled VK_EXT_mutable_descriptor_type VK_EXT_nested_command_buffer
    VK_EXT_non_seamless_cube_map VK_EXT_post_depth_coverage VK_EXT_primitive_topology_list_restart
    VK_EXT_primitives_generated_query VK_EXT_provoking_vertex VK_EXT_queue_family_foreign
    VK_EXT_rasterization_order_attachment_access VK_EXT_robustness2 VK_EXT_sample_locations VK_EXT_shader_atomic_float
    VK_EXT_shader_atomic_float2 VK_EXT_shader_image_atomic_int64 VK_EXT_shader_replicated_composites
    VK_EXT_shader_stencil_export VK_EXT_shader_subgroup_ballot VK_EXT_shader_subgroup_vote
    VK_EXT_shader_uniform_buffer_unsized_array VK_EXT_transform_feedback VK_EXT_vertex_attribute_divisor
    VK_EXT_vertex_input_dynamic_state VK_EXT_ycbcr_2plane_444_formats VK_EXT_ycbcr_image_arrays
""".split()

# Which member of a union is meant where nothing beside it says so.
USUAL = {"VkClearColorValue": 2, "VkClearValue": 0}

# A list that means something only under a condition, by its struct and its name.
MEANT = {
    ("VkImageCreateInfo", "pQueueFamilyIndices"): "v.sharingMode == VK_SHARING_MODE_CONCURRENT",
    ("VkBufferCreateInfo", "pQueueFamilyIndices"): "v.sharingMode == VK_SHARING_MODE_CONCURRENT",
    ("VkFramebufferCreateInfo", "pAttachments"): "(v.flags & VK_FRAMEBUFFER_CREATE_IMAGELESS_BIT) == 0",
}

# Answered by the driver alone.
OWN = {
    "vkGetInstanceProcAddr": "a function is the driver's own",
    "vkGetDeviceProcAddr": "a function is the driver's own",
    "vkUpdateDescriptorSetWithTemplate": "what it points to is told by the template, which the driver keeps",
    "vkCmdPushDescriptorSetWithTemplate": "what it points to is told by the template, which the driver keeps",
}

WIDTH = 124
PLAIN = {"float", "double", "uint8_t", "uint16_t", "uint32_t", "uint64_t", "int32_t", "int64_t", "size_t", "char"}


class Left_out(Exception):
    pass


def settled(ty):
    """The type itself, past the names that stand for a number."""
    while ty.category in (ty.BASETYPE, ty.BITMASK) and ty.typedef:
        ty = ty.typedef
    return ty


class Lists:
    def __init__(self, registry):
        self.registry = registry
        self.promoted = {e.name: e.promoted for e in registry.extensions}
        self.known = self._known()
        self.why = {n: "it stands for any of a chain" for n in ("VkBaseInStructure", "VkBaseOutStructure")}    # what is left out
        self.parts = {}    # a struct's or union's lines, by its name
        # Members of a struct by which a command says how many there are of something.
        self.counts = {id(path[-1]) for c in self.known if c.category == c.COMMAND for v in c.variables
                       for n in v.attrs.get("len_names", []) if "->" in n for path in [c.find_variables(n)] if path}

    def core(self, name):
        """The 1.x that took an extension in, itself or by way of another; 0 where none did."""
        while name in self.promoted:
            name = self.promoted[name]
        return int(name[len("VK_VERSION_1_"):]) if (name or "").startswith("VK_VERSION_1_") else 0

    def _known(self):
        """Every type and command of the versions and of EXTENSIONS, with what they are made of."""
        extensions = {e.name: e for e in self.registry.extensions}
        missing = [name for name in EXTENSIONS if name not in extensions]
        if missing:
            sys.exit(f"not in the registry: {', '.join(missing)}")
        first = [t for f in self.registry.features for t in f.types]
        for name in EXTENSIONS:
            e = extensions[name]
            first += e.types
            for needs, types in e.optional_types.items():
                if all(n in EXTENSIONS or n.startswith("VK_VERSION") or self.core(n) for n in re.findall(r"VK_\w+", needs)):
                    first += types
        known = set()
        for ty in first:
            if ty not in known:
                known.update(ty.get_dependencies())
        return known

    # What goes over the wire -------------------------------------------------------------------------------------

    def carried(self, ty):
        """The lines of a struct or a union, or why it is not carried."""
        if ty.name in self.why:
            raise Left_out(self.why[ty.name])
        if ty.name not in self.parts:
            try:
                self.parts[ty.name] = [self.member(ty, v) for v in ty.variables if v.name not in ("sType", "pNext") or not ty.s_type]
            except Left_out as reason:
                self.why[ty.name] = str(reason)
                raise
        return self.parts[ty.name]

    def check(self, owner, var):
        ty = settled(var.ty.base)
        if ty.category in (ty.STRUCT, ty.UNION):
            self.carried(ty)
        elif ty.category in (ty.ENUM, ty.HANDLE) or ty.name in PLAIN:
            pass
        elif not (ty.name == "void" and var.is_blob()):
            raise Left_out(f"{owner.name}.{var.name} is a {ty.name}")

    def length(self, owner, var, prefix):
        """How many there are, as C++: names are members of what `prefix` is, a pointer's value where there is one."""
        def name(match):
            path = owner.find_variables(match[0])
            if not path:
                raise Left_out(f"how long {owner.name}.{var.name} is: {match[0]}")
            head, last = path[0].name, path[-1]
            text = prefix + match[0]
            if len(path) > 1:
                return f"({prefix}{head} ? {text} : 0)"
            return f"({text} ? *{text} : 0)" if last.ty.is_pointer() else text
        return re.sub(r"\b[a-z]\w*(?:->\w+)?", name, var.attrs["len_exprs"][0])

    def member(self, owner, var, prefix="v."):
        """One member as (kind, call): plain ones are put together, the others are a line each."""
        at = prefix + var.name
        ty, optional = var.ty, var.is_optional() or not var.can_validate()
        if ty.decor and ty.decor.bit_size:
            raise Left_out(f"{owner.name}.{var.name} is a part of a word")
        try:
            self.check(owner, var)
        except Left_out:
            if ty.is_pointer() and optional:
                return "line", f"c.never({at});"
            raise
        if ty.is_static_array():
            if ty.is_pointer() or owner.category == owner.COMMAND:
                return "line", f"c.many({at}, {ty.static_array_size()});"
            return "line", f"c.fixed({at});"
        maybe = "maybe_" if optional else ""
        if var.is_dynamic_array():
            lengths, depth = var.attrs["len_exprs"], ty.indirection_depth()
            if lengths == ["null-terminated"] and depth == 1:
                return "line", f"c.{maybe}text({at});"
            if "stride" in var.attrs:
                raise Left_out(f"{owner.name}.{var.name} has elements with something between them")
            n = self.length(owner, var, prefix)
            if lengths[1:] == ["null-terminated"] and depth == 2:
                return "line", f"c.texts({at}, {n});"
            if depth != 1 or len(lengths) != 1:
                raise Left_out(f"{owner.name}.{var.name} is a list of pointers")
            if (owner.name, var.name) in MEANT:
                return "line", f"c.maybe_many({at}, {n}, {MEANT[owner.name, var.name]});"
            return "line", f"c.{maybe}{'bytes' if var.is_blob() else 'many'}({at}, {n});"
        if ty.is_pointer():
            if ty.indirection_depth() != 1:
                raise Left_out(f"{owner.name}.{var.name} is a pointer to a pointer")
            return "line", f"c.{maybe}one({at});"
        if "selector" in var.attrs:
            return "line", f"c.chosen({at}, {prefix}{var.attrs['selector']});"
        # A number that says how many there are of something is known also where those are yet to be given.
        if id(var) in self.counts or any(var in owner.find_variables(n) for o in owner.variables if "wa_require_static_len" not in o.attrs
               for n in o.attrs.get("len_names", []) if n):
            return "length", at
        return "plain", at

    # As text -----------------------------------------------------------------------------------------------------

    @staticmethod
    def together(parts, indent):
        """Lines of calls; neighbours of one kind in one call."""
        lines, i = [], 0
        while i < len(parts):
            kind, text = parts[i]
            if kind == "line":
                lines.append(indent + text)
                i += 1
                continue
            begin = indent + ("c(" if kind == "plain" else "c.length(")
            line = begin
            while i < len(parts) and parts[i][0] == kind:
                if len(line) + len(parts[i][1]) + 4 > WIDTH and line != begin:
                    lines.append(line.rstrip(" ,") + ");")
                    line = begin
                line += parts[i][1] + ", "
                i += 1
            lines.append(line.rstrip(" ,") + ");")
        return lines

    def ordered(self, category):
        seen = set()
        for ty in self.registry.type_table.values():
            if ty.category == category and ty in self.known and ty.name not in seen:
                seen.add(ty.name)
                yield ty


BANNER = """// Made from Khronos' registry, version {version}, by tools/generate/generate.py; not written by hand.
"""


def structs(lists, version):
    """structs.cppm: the kinds of handles, the structs and the unions."""
    registry, out = lists.registry, []
    private = [t for t in lists.ordered(VkType.STRUCT) if t.is_private]
    for ty in lists.ordered(VkType.ENUM):
        if ty.is_private and ty.enums.values and ty.name != "VkCommandTypeEXT":
            own = {k: v for k, v in ty.enums.values.items()}
            out += [f"enum {ty.name} : std::uint32_t {{", *[f"    {k} = {v}," for k, v in own.items()], "};"]
    for ty in private:
        out.append(f"struct {ty.name} {{")
        for var in ty.variables:
            decl = var.to_c()
            decl = re.sub(r"\bVk\w+Flags\w*MESA\b", "VkFlags", decl)
            out.append(f"    {decl};")
        out.append("};")
    out.append("")
    for ty in lists.ordered(VkType.HANDLE):
        kind = "VK_OBJECT_TYPE_" + registry.upper_name(ty.name[2:])
        out.append(f"template <> struct Object<{ty.name}> {{ static constexpr auto type = {kind}; "
                   f"static constexpr bool dispatchable = {'true' if ty.dispatchable else 'false'}; }};")
    out.append("")

    carried = {}
    for ty in lists.ordered(VkType.STRUCT):
        try:
            carried[ty.name] = lists.carried(ty)
        except Left_out:
            pass
    unions = {}
    for ty in lists.ordered(VkType.UNION):
        try:
            lists.carried(ty)
            if ty.name in USUAL:
                unions[ty.name] = (ty, USUAL[ty.name])
            elif ty.is_valid_union():
                unions[ty.name] = (ty, 0)
        except Left_out:
            pass

    for ty in lists.ordered(VkType.STRUCT):
        if ty.name not in carried:
            continue
        out.append(f"template <> struct Listed<{ty.name}> {{")
        if ty.s_type:
            number = registry.type_table["VkStructureType"].enums.values[ty.s_type]
            out.append(f"    static constexpr auto type = {f'VkStructureType({number})' if ty.is_private else ty.s_type};")
        next_ones = [n.name for n in ty.p_next if n in lists.known and n.name in carried]
        chain, line = [], "    using Chain = Types<"
        for i, name in enumerate(next_ones):
            text = name + (", " if i + 1 < len(next_ones) else "")
            if len(line) + len(text) > WIDTH:
                chain.append(line.rstrip())
                line = " " * 8
            line += text
        out += chain + [line + ">;"]
        out.append("    static void each(auto& c, auto& v) {" if carried[ty.name] else "    static void each(auto&, auto&) {")
        out += Lists.together(carried[ty.name], " " * 8)
        out += ["    }", "};"]
    for name, (ty, usual) in unions.items():
        out.append(f"template <> struct Cases<{name}> {{")
        out.append(f"    static constexpr std::uint32_t usual = {usual};")
        out.append("    static void at(auto& c, auto& v, std::uint32_t which) {")
        out.append("        switch (which) {")
        for case, var in ty.get_union_cases():
            out += [f"            case {case}:", *Lists.together([lists.member(ty, var)], " " * 16), "                break;"]
        out.append("            default: if constexpr (requires { c.bad(); }) c.bad();")
        out += ["        }", "    }", "};"]

    head = BANNER.format(version=version) + """//
// luban.venus.structs: what each struct and union of Vulkan holds, in the order of the wire (luban.venus.coder).
module;
#include <vulkan/vulkan_core.h>
export module luban.venus.structs;

import std;
import luban.venus.coder;

export namespace luban::venus {

"""
    (OUT / "structs.cppm").write_text(head + "\n".join(out) + "\n\n}  // namespace luban::venus\n", encoding="utf-8")
    return len(carried), len(out)


def commands(lists, version):
    """commands.cppm: each command with what it is given and gives, and the functions of a driver."""
    registry, out, functions, count = lists.registry, [], [], 0
    numbers = registry.type_table["VkCommandTypeEXT"].enums.values
    names = []
    for ty in lists.ordered(VkType.COMMAND):
        number = numbers.get(f"VK_COMMAND_TYPE_{ty.name}_EXT")
        if number is None or ty.name in OWN:
            lists.why[ty.name] = OWN.get(ty.name, "it has no number")
            continue
        # A length that is given back is also given: how much there is room for.
        lengths = {id(v) for o in ty.variables for n in o.attrs.get("len_names", []) if n for v in ty.find_variables(n)[:1]}
        try:
            groups = []
            for var in ty.variables:
                gives = var.ty.is_pointer() and not var.ty.is_const_pointer()
                way = ("both" if id(var) in lengths else "out") if gives else "in"
                part = lists.member(ty, var, "a.")
                if groups and groups[-1][0] == way:
                    groups[-1][1].append(part)
                else:
                    groups.append((way, [part]))
        except Left_out as reason:
            lists.why[ty.name] = str(reason)
            continue
        count += 1
        names.append(ty.name)
        out.append(f"struct {ty.name} {{")
        out.append(f"    static constexpr std::int32_t kNumber = {number};")
        answers = ty.ret or any(way != "in" for way, _ in groups)
        out.append(f"    static constexpr bool kAnswers = {'true' if answers else 'false'};")
        if ty.ret:
            out.append(f"    {ty.ret.ty.base.name} ret {{}};")
        for var in ty.variables:
            if var.ty.is_static_array():
                out.append(f"    const {var.ty.base.name}* {var.name} {{}};")
            else:
                out.append(f"    {re.sub(r'VkRingNotifyFlagsMESA|VkCommandStreamExecutionFlagsMESA', 'VkFlags', var.to_c())} {{}};")
        out.append("    static void each(auto& c, auto& a) {")
        for way, parts in groups:
            lines = Lists.together(parts, "")
            if sum(map(len, lines)) + len(lines) < WIDTH - 30:
                out.append(f"        c.{way}([&] {{ {' '.join(lines)} }});")
            else:
                out += [f"        c.{way}([&] {{", *["            " + l for l in lines], "        });"]
        if not groups:
            out.append("        (void)c; (void)a;")
        out.append("    }")
        if not ty.is_private:
            args = ", ".join("a." + v.name for v in ty.variables)
            out.append(f"    using Function = PFN_{ty.name};")
            out.append(f"    static constexpr const char* kName = \"{ty.name}\";")
            out.append(f"    static bool call(const auto& vk, {ty.name}& a) {{")
            out.append(f"        return vk.{ty.name} && ({'a.ret = ' if ty.ret else ''}vk.{ty.name}({args}), true);")
            out.append("    }")
            functions.append((number, ty.name))
        out.append("};")

    lines, line = [], "using All = Types<"
    for i, name in enumerate(names):
        text = name + (", " if i + 1 < len(names) else "")
        if len(line) + len(text) > WIDTH:
            lines.append(line.rstrip())
            line = " " * 4
        line += text
    lines.append(line + ">;")

    head = BANNER.format(version=version) + """//
// luban.venus.commands: each command of Vulkan as a struct of what it is given and gives (`kAnswers`: whether it gives
// anything), by the command's own name. `each` goes through it for a coder (luban.venus.coder); `call` has a driver's function
// carry it out, and says whether it has one.
module;
#include <vulkan/vulkan_core.h>
export module luban.venus.commands;

import std;
import luban.venus.coder;
import luban.venus.structs;

export namespace luban::venus::command {

"""
    text = head + "\n".join(out) + "\n\n// Every one of them.\n" + "\n".join(lines) + "\n\n}  // namespace luban::venus::command\n"
    text += "\nexport namespace luban::venus {\n\n// A driver's functions, by their names.\nstruct Functions {\n"
    text += "\n".join(f"    PFN_{n} {n} {{}};" for _, n in functions)
    text += "\n\n    // Each with its command's number: `find(50, function)`.\n    void each(auto find) {\n"
    text += "\n".join(f"        find({i}, {n});" for i, n in functions) + "\n    }\n};\n\n}  // namespace luban::venus\n"
    (OUT / "commands.cppm").write_text(text, encoding="utf-8")
    return count, text.count("\n")


def names(lists, version, vk_xml):
    """names.cppm: the extensions, and the names of every command with what gives it that name."""
    registry = lists.registry
    kinds = {e.attrib["name"]: e.attrib.get("type") for e in ElementTree.parse(vk_xml).iterfind("extensions/extension")}
    # Vulkan's own beside EXTENSIONS: what a version took in, and says the same by another name.
    known = [e for e in registry.extensions if "vulkan" in e.supported and not e.platform and e.name in kinds
             and (e.name in EXTENSIONS or (lists.core(e.name) and all(t in lists.known for t in e.types)))]
    out = ["// The extensions of Vulkan whose commands and structs are listed here, by their numbers.",
           "inline constexpr Extension kExtensions[] {"]
    for e in sorted(known, key=lambda e: e.number):
        out.append(f'    {{"{e.name}", {e.number}, {e.version}, {lists.core(e.name)}, {str(kinds[e.name] == "instance").lower()}}},')
    out += ["};", "", "// Every name of every command, in the order of the names.", "inline constexpr Name kNames[] {"]
    numbers = registry.type_table["VkCommandTypeEXT"].enums.values
    rows = set()
    for ty in lists.ordered(VkType.COMMAND):
        if ty.is_private:
            continue
        number = numbers.get(f"VK_COMMAND_TYPE_{ty.name}_EXT", -1)
        for feature in registry.features:
            if ty in feature.types:
                rows.add((ty.name, number, int(feature.number.split(".")[1]) + 1, 0))
        for e in known:
            if e.name in ty.ext_aliases:
                rows.add((ty.ext_aliases[e.name], number, 0, e.number))
    out += [f'    {{"{n}", {i}, {v}, {e}}},' for n, i, v, e in sorted(rows)] + ["};"]
    major, minor, patch = version.split(".")
    head = BANNER.format(version=version) + f"""//
// luban.venus.names: by which names Vulkan's commands are called, and which version or extension gives each.
export module luban.venus.names;

import std;

export namespace luban::venus {{

inline constexpr std::uint32_t kFormat   = 1;    // of the bytes (luban.venus.coder)
inline constexpr std::uint32_t kRegistry = {major}u << 22 | {minor}u << 12 | {patch}u;    // the version of the lists, as Vulkan writes one

struct Extension {{
    const char*   name;
    std::uint32_t number, version;
    std::uint32_t core;         // the 1.x that took it in; 0 where none did
    bool          instance;     // of an instance, not of a device
}};

struct Name {{
    const char*   name;
    std::int32_t  number;       // the command's (`kNumber`); -1 where it has none
    std::uint32_t core;         // given by version 1.(core - 1); 0 where an extension gives it
    std::uint32_t extension;    // or the extension's number
}};

"""
    (OUT / "names.cppm").write_text(head + "\n".join(out) + "\n\n}  // namespace luban::venus\n", encoding="utf-8")
    return len(known), len(rows)


def main():
    vk_xml = pathlib.Path(sys.argv[1])
    registry = VkRegistry.parse(vk_xml, [HERE / "registry" / n for n in ("VK_EXT_command_serialization.xml", "VK_MESA_venus_protocol.xml")])
    version = re.search(r"\((.*)\)", registry.vk_xml_version)[1].replace(" ", "").split(",")
    version = ".".join(version[-3:])
    lists = Lists(registry)
    OUT.mkdir(parents=True, exist_ok=True)
    print("structs: %d in %d lines" % structs(lists, version))
    print("commands: %d in %d lines" % commands(lists, version))
    print("extensions: %d, names: %d" % names(lists, version, vk_xml))
    for name, why in sorted(lists.why.items()):
        print(f"left out: {name}: {why}")


if __name__ == "__main__":
    main()
