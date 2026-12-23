"""dsd_run.py DSD_COMMAND... --config-path CONFIG : runs `dsd delink` / `dsd dis` around three limits of dsd 0.12.1 with
hand-written assembly. Any other dsd command runs unchanged.

delink: the objects cut from the ROM describe some functions wrongly, so objdiff reports less than 100 % for a function
whose bytes are identical. The ROM is the reference in both corrections, and no other object is touched:
  * a conditional branch into another function (`bmi _dsub + 0x10`, `kind:arm_branch` in relocs.txt) is written as a
    plain `b`: the condition is copied back from the ROM;
  * a table inside a function (read through pc), or a constant pool past the point where dsd stopped reading (a long
    thumb function that uses `bl` as a far branch), is left as code: the ranges listed in <arm9>/inline_data.txt, one
    `start:0xADDR end:0xADDR` per line, get the `$d` / `$a` (`$t` in thumb code) mapping symbols that mark data.
dis: dsd stops ("index out of bounds") when a function that keeps a word just before its first instruction
(func_020012a8: `str r8, [pc, #-N]`) has a source file of its own. The listing is only read for the functions that have
no source yet, so it is made from a copy of the config (build/dis/arm9) without those files' entries.
"""
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path

RELOC = re.compile(r"^from:0x([0-9a-f]+) kind:arm_branch ", re.M)
RANGE = re.compile(r"^\s*start:0x([0-9a-f]+)\s+end:0x([0-9a-f]+)", re.M)


def modules(config: Path) -> list[dict]:
    """[{delinks, relocs, rom file, base}] of the main program and the autoloads (assembly lives there)."""
    out, cur = [], None
    for line in config.read_text(encoding="utf-8").splitlines():
        if line.startswith("overlays:"):
            break
        m = re.match(r"\s*(?:- )?(kind|name|object|delinks|relocations):\s*(\S+)", line)
        if m and m[1] == "name":
            cur = {"name": m[2]}
            out.append(cur)
        elif m and cur is not None and m[1] != "kind":
            cur[m[1]] = m[2]
    extract = Path(re.search(r"^rom_config:\s*(\S+)", config.read_text(encoding="utf-8"), re.M)[1]).parent
    for x in out:
        text = (config.parent / x["delinks"]).read_text(encoding="utf-8")
        starts = [int(a, 16) for a in re.findall(r"^    \.\w+\s+start:0x([0-9a-f]+)", text, re.M)]
        x["base"] = min(starts) if starts else 0
        rom = "arm9.bin" if x["name"] == "main" else f"{x['name']}.bin"
        x["rom"] = config.parent / extract / "arm9" / rom
    return out


def sources(text: str) -> list[tuple[int, int, str]]:
    """(start, end, source path) of every .text range of a delinks.txt."""
    out, cur = [], None
    for line in text.splitlines():
        if line and not line[0].isspace() and line.rstrip().endswith(":"):
            cur = line.rstrip()[:-1]
        m = re.match(r"\s+\.text\s+start:0x([0-9a-f]+)\s+end:0x([0-9a-f]+)", line)
        if m and cur:
            out.append((int(m[1], 16), int(m[2], 16), cur))
    return out


def sections(b) -> list[list[int]]:
    shoff, = struct.unpack_from("<I", b, 0x20)
    n, = struct.unpack_from("<H", b, 0x30)
    return [[shoff + i * 40, *struct.unpack_from("<10I", b, shoff + i * 40)] for i in range(n)]


def is_thumb(b) -> bool:
    """True when the object starts with thumb code (its first mapping symbol, at offset 0, is `$t`)."""
    secs = sections(b)
    sym = next(s for s in secs if s[2] == 2)
    names = secs[sym[7]][5]
    for o in range(sym[5], sym[5] + sym[6], 16):
        name, value = struct.unpack_from("<II", b, o)
        if value == 0 and b[names + name:names + name + 3] == b"$t\0":
            return True
    return False


def add_mapping(b: bytearray, marks: list[tuple[int, str]]) -> bytearray:
    """Adds local mapping symbols (offset in .text, "$a" / "$d"); the symbol and string tables move to the end."""
    secs = sections(b)
    sym = next(s for s in secs if s[2] == 2)  # [header, name, type, flags, addr, off, size, link, info, align, entsize]
    strs = secs[sym[7]]
    text = next(i for i, s in enumerate(secs) if s[2] == 1 and s[3] & 4)
    first_global, names = sym[8], bytes(b[strs[5]:strs[5] + strs[6]])
    new = b""
    for off, name in marks:
        new += struct.pack("<IIIBBH", len(names), off, 0, 0, 0, text)
        names += name.encode() + b"\0"
    table = bytes(b[sym[5]:sym[5] + sym[6]])
    table = table[:first_global * 16] + new + table[first_global * 16:]
    for s in secs:
        if s[2] in (4, 9):  # relocations point at symbols by number: the global ones move
            ent = 12 if s[2] == 4 else 8
            for o in range(s[5], s[5] + s[6], ent):
                info, = struct.unpack_from("<I", b, o + 4)
                if info >> 8 >= first_global:
                    struct.pack_into("<I", b, o + 4, info + (len(marks) << 8))
    for s, data in ((sym, table), (strs, names)):
        b += b"\0" * (-len(b) % 4)
        struct.pack_into("<II", b, s[0] + 16, len(b), len(data))
        b += data
    struct.pack_into("<I", b, sym[0] + 28, first_global + len(marks))
    return b


def disassemble(cmd: list[str]) -> int:
    at, to = cmd.index("--config-path") + 1, cmd.index("--asm-path") + 1
    config, asm = Path(cmd[at]), Path(cmd[to])
    work = Path("build/dis")  # as deep as config/<version>: the relative paths of config.yaml stay valid
    shutil.rmtree(work, ignore_errors=True)
    shutil.copytree(config.parent, work / "arm9")
    cmd = [*cmd]
    cmd[at], cmd[to] = str(work / "arm9" / config.name), str(work / "asm")
    dropped = set()
    while True:
        r = subprocess.run(cmd, capture_output=True, text=True, encoding="utf-8", errors="replace")
        found = set(re.findall(r"Function at 0x([0-9a-f]+) was adjusted", r.stdout + r.stderr)) - dropped
        if r.returncode == 0 or not found:
            break
        dropped |= found
        for f in (work / "arm9").glob("**/delinks.txt"):
            text = f.read_text(encoding="utf-8")
            for a in found:
                text = re.sub(rf"^\S+:\n(?:[ \t]+complete\n)?[ \t]+\.text[ \t]+start:0x{a} .*\n", "", text, flags=re.M)
            f.write_text(text, encoding="utf-8", newline="\n")
    if r.returncode:
        print(r.stdout + r.stderr)
        return r.returncode
    new = {p.relative_to(work / "asm") for p in (work / "asm").glob("**/*.s")}
    for p in sorted(new):
        (asm / p).parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(work / "asm" / p, asm / p)
    for p in asm.glob("**/*.s"):  # listings of an older split: they would hide the new ones
        if p.relative_to(asm) not in new:
            p.unlink()
    return 0


def main() -> int:
    cmd = sys.argv[1:]
    if "dis" in cmd:
        return disassemble(cmd)
    code = subprocess.call(cmd)
    if code or "delink" not in cmd:
        return code
    config = Path(cmd[cmd.index("--config-path") + 1])
    out = config.parent / re.search(r"^delinks_path:\s*(\S+)", config.read_text(encoding="utf-8"), re.M)[1]
    listed = config.parent / "inline_data.txt"
    ranges = [(int(a, 16), int(z, 16)) for a, z in RANGE.findall(listed.read_text(encoding="utf-8"))] if listed.exists() else []
    for mod in modules(config):
        rom = mod["rom"].read_bytes()
        files = sources((config.parent / mod["delinks"]).read_text(encoding="utf-8"))
        todo = {}
        for a in (int(x, 16) for x in RELOC.findall((config.parent / mod["relocations"]).read_text(encoding="utf-8"))):
            top = rom[a - mod["base"] + 3]
            if top >> 4 != 0xE:
                for s, e, src in files:
                    if s <= a < e:
                        todo.setdefault(src, ([], []))[0].append((a - s, top))
        for a, z in ranges:
            for s, e, src in files:
                if s <= a and z <= e:
                    todo.setdefault(src, ([], []))[1].extend([(a - s, "$d"), (z - s, "code")])
        for src, (branches, marks) in todo.items():
            obj = out / Path(src).with_suffix(".o")
            b = bytearray(obj.read_bytes())
            text = next(s for s in sections(b) if s[2] == 1 and s[3] & 4)
            for off, top in branches:
                b[text[5] + off + 3] = top
            code = "$t" if marks and is_thumb(b) else "$a"
            marks = [(off, code if name == "code" else name) for off, name in marks]
            obj.write_bytes(add_mapping(b, marks) if marks else b)
    return 0


if __name__ == "__main__":
    sys.exit(main())
