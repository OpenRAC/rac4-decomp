"""Sony's assemblers for the `@eeas` profile marker: ee-as 2.10-ee-001003-1, or 2.12-ee-040921 with `@ee32-040921`.

Retail's own code was assembled by SN's assembler, and tools/cc.sh reproduces that by
default. Sony assembled the libraries it shipped with its own binutils instead. The
difference shows where the compiler leaves a `jr` or `jal` delay slot to the assembler
(`.set reorder`): ee-as 2.10-ee moves a suitable instruction from before the jump into
the slot where SN's assembler leaves a `nop`. rac3-decomp found the same in its level 39
libraries and builds them with this assembler (its tools/eeas.py, `@eeas`).

`@eeas` goes with `@ee29` or `@ee296` (Sony's compilers) and only changes the assembly step:
the compiler's `.s` is assembled by this program instead of SN's driver, with the options
gcc's driver gives its assembler (as_options()). The compiler output is never edited, and
SN's nop and literal passes (tools/ps2eeas_*.py) are not applied, as for the other `@ee*`
profiles.

The program is `bin/ee-as` from the same public ee-gcc2.96.tar.xz archive as `@ee296`
(docs/build/toolchain.md), an i386 Linux binary run with the profile's private, hash-checked
runtime. Its root is that of `@ee296` (`EE296_ROOT`, default build/isolated/ee-gcc2.96).

With `@ee32-040921` the program is `ee/bin/as` (GNU assembler 2.12-ee-040921) of that compiler's
own bundle, in that profile's root. The compiler writes an unaligned 8-byte load as the macro `uld`:
SN's assembler and 2.10-ee expand it as `ldl; ldr`, this one as `ldr; ldl`, as on the disc.

Usage: eeas.py [@ee32-040921] INPUT.s OUTPUT.o [compiler flags...]
"""
from __future__ import annotations

import hashlib
import os
from pathlib import Path
import shlex
import subprocess
import sys

import ee296
import ee32_040921
from ee29_01 import wsl_path, native_scratch_commands

ROOT = Path(__file__).resolve().parent.parent
VERSION = '2.10-ee-001003-1'
FILES = {
    'bin/ee-as': 'b8cfdb6ecb6931642914020f92a62e653378f57230eed4895f69afa050d47b5e',
    'runtime/ld-2.3.6.so': ee296.FILES['runtime/ld-2.3.6.so'],
    'runtime/libc.so.6': ee296.FILES['runtime/libc.so.6'],
}

EE32 = '@ee32-040921'
EE32_FILES = {
    'ee/bin/as': 'cf85edec3ea30b0918e8a78ac49affca111a45e5b0ca9a776b6ded5c0118379b',
    'runtime/ld-2.3.6.so': ee32_040921.FILES['runtime/ld-2.3.6.so'],
    'runtime/libc.so.6': ee32_040921.FILES['runtime/libc.so.6'],
}


def as_options(flags: list[str]) -> list[str]:
    """The options gcc's driver gives the assembler (its specs' *asm and
    *subtarget_asm_optimizing_spec, as rac3-decomp's tools/eeas.py): -G as given (-G0 by
    default, the @ee* profiles' default), -EL, an explicit MIPS ISA, the
    assembler optimization selected by -O or -noasmopt, -mabi=eabi,
    then the file's -Wa,... options split at their commas."""
    small_data = '-G0'
    for index, flag in enumerate(flags):
        if flag == '-G':
            if index + 1 == len(flags) or not flags[index + 1].isdigit():
                raise ValueError('-G requires a nonnegative size')
            small_data = '-G' + flags[index + 1]
        elif flag.startswith('-G'):
            small_data = flag
    out = [small_data, '-EL']
    out.extend(flag for flag in flags if flag in ('-mips1', '-mips2', '-mips3', '-mips4'))
    opt = next((flag for flag in reversed(flags) if flag.startswith('-O')), None)
    if '-noasmopt' in flags:
        out.append('-O0')
    elif opt in ('-O', '-O1', '-O2'):
        out.append('-O2')
    elif opt == '-O3':
        out.append('-O3')
    out.append('-mabi=eabi')
    for f in flags:
        if f.startswith('-Wa,'):
            out += [w for w in f[4:].split(',') if w]
    return out


def assemble(source: Path, output: Path, flags: list[str], *, ee32: bool = False) -> int:
    if ee32:
        root, home, files, name = 'EE32_040921', 'ee-gcc3.2-040921', EE32_FILES, 'ee/bin/as'
    else:
        root, home, files, name = 'EE296', 'ee-gcc2.96', FILES, 'bin/ee-as'
    profile = Path(os.environ.get(root + '_ROOT', ROOT / 'build/isolated' / home)).resolve()
    for relative, expected in files.items():
        path = profile / relative
        if not path.is_file() or hashlib.sha256(path.read_bytes()).hexdigest() != expected:
            raise ValueError(f'@eeas missing or unverified profile file: {path} (docs/build/toolchain.md)')
    distro = os.environ.get(root + '_WSL_DISTRO', 'docker-desktop')
    convert = (lambda path: wsl_path(str(path.resolve()), distro)) if os.name == 'nt' else (lambda path: str(path.resolve()))
    loader = convert(profile / 'runtime/ld-2.3.6.so')
    runtime = convert(profile / 'runtime')
    program = convert(profile / name)
    script = 'chmod +x ' + shlex.join([program, loader])
    # The 32-bit binary's file interfaces need native Linux storage: copy the
    # assembly there unchanged and copy the object back.
    script += native_scratch_commands('eeas')
    script += ' && cp ' + shlex.quote(convert(source)) + ' "$work/input.s"'
    script += ' && cd "$work"'
    script += ' && ' + shlex.join([loader, '--library-path', runtime, program, *as_options(flags)])
    script += ' -o "$work/output.o" "$work/input.s"'
    script += ' && cp "$work/output.o" ' + shlex.quote(convert(output))
    host = ['wsl.exe', '-d', distro, '-e', '/bin/sh', '-c'] if os.name == 'nt' else ['/bin/sh', '-c']
    return subprocess.run([*host, script], cwd=ROOT).returncode


def main() -> int:
    args = sys.argv[1:]
    ee32 = args[:1] == [EE32]
    args = args[ee32:]
    if len(args) < 2:
        sys.exit('usage: eeas.py [@ee32-040921] INPUT.s OUTPUT.o [compiler flags...]')
    try:
        return assemble(Path(args[0]).resolve(), Path(args[1]).resolve(), args[2:], ee32=ee32)
    except (OSError, ValueError) as error:
        sys.exit(str(error))


if __name__ == '__main__':
    raise SystemExit(main())
