#!/usr/bin/env python3
"""Build MonitorSnap's native x64 Windows application and/or installer on Linux."""
import argparse
import subprocess
from pathlib import Path

from pe import elf_to_coff
from resources import icon_obj
from windows_imports import groups

ROOT = Path(__file__).resolve().parents[1]
VERSION = (ROOT / "VERSION").read_text().strip()
BUILD = ROOT / "build"
DIST = ROOT / "dist"
GENERATED = BUILD / "generated"
APP = DIST / f"MonitorSnap-Studio-{VERSION}.exe"
SETUP = DIST / f"MonitorSnap-Studio-{VERSION}-Setup.exe"
FLAGS = [
    "-c", "-Os", "-fpie", "-ffreestanding", "-fno-builtin",
    "-fno-asynchronous-unwind-tables", "-fno-stack-protector",
    "-mno-red-zone", "-maccumulate-outgoing-args", "-fno-ident",
    "-fno-jump-tables", "-fvisibility=hidden",
    "-Werror=implicit-function-declaration",
]

def run(*args, cwd=ROOT):
    subprocess.run([str(a) for a in args], cwd=cwd, check=True)

def link(source, work, output, setup=False):
    """Convert the merged relocatable ELF to COFF and link the real Windows imports."""
    obj = work / "program.obj"
    elf_to_coff(source, obj)
    imports = set(subprocess.check_output(["nm", "-u", str(source)], text=True).split()[1::2])
    dlls = groups
    unknown = imports - set(" ".join(dlls.values()).split())
    if unknown:
        raise RuntimeError(f"Unmapped native imports: {sorted(unknown)}")
    libs = []
    for dll, apis in dlls.items():
        names = sorted(imports.intersection(apis.split()))
        if not names:
            continue
        (work / "stub.c").write_text("\n".join(f"void {name}(void){{}}" for name in names))
        (work / "stub.def").write_text(f"LIBRARY {dll}.dll\nEXPORTS\n" + "\n".join(names) + "\n")
        run("gcc", "-c", "-Os", "-fno-ident", "-fno-asynchronous-unwind-tables", "stub.c", "-o", "stub.o", cwd=work)
        elf_to_coff(work / "stub.o", work / "stub.obj")
        lib = work / f"lib{dll}.a"
        run("ld", "-mi386pep", "--dll", "--entry", "0", "--out-implib", lib, "-o", "stub.dll", "stub.obj", "stub.def", cwd=work)
        libs.append(lib)
    resource = work / "resources.obj"
    icon_obj(resource, VERSION, output.name, setup)
    run("ld", "-mi386pep", "--subsystem", "windows", "--entry", "mainCRTStartup",
        "--dynamicbase", "--nxcompat", "--high-entropy-va", "--image-base", "0x140000000",
        "-o", output, obj, resource, *libs)
    print(f"Built {output.relative_to(ROOT)}", flush=True)

def build_app():
    work = BUILD / "app"
    work.mkdir(parents=True, exist_ok=True)
    objects = []
    for source in sorted((ROOT / "src").rglob("*.c")):
        obj = work / source.relative_to(ROOT / "src").with_suffix(".o")
        obj.parent.mkdir(parents=True, exist_ok=True)
        run("gcc", *FLAGS, "-I", GENERATED, source, "-o", obj)
        objects.append(obj)
    merged = work / "app.o"
    run("ld", "-r", "-o", merged, *objects)
    link(merged, work, APP)

def build_setup():
    work = BUILD / "installer"
    work.mkdir(parents=True, exist_ok=True)
    data = APP.read_bytes()
    (work / "payload.h").write_text("static const unsigned char payload[] = {\n"
        + ",\n".join(",".join(str(b) for b in data[i:i+32]) for i in range(0,len(data),32)) + "\n};\n")
    obj = work / "setup.o"
    run("gcc", *FLAGS, "-I", GENERATED, "-I", work, ROOT / "installer/setup.c", "-o", obj)
    link(obj, work, SETUP, setup=True)

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--target", choices=["all", "app", "setup"], default="all",
                        help="setup builds a fresh app first to ensure a matching payload")
    args = parser.parse_args()
    if len(VERSION.split(".")) != 4 or any(not p.isdecimal() or int(p)>65535 for p in VERSION.split(".")):
        raise ValueError("VERSION must contain four unsigned 16-bit decimal numbers")
    DIST.mkdir(exist_ok=True)
    GENERATED.mkdir(parents=True, exist_ok=True)
    (GENERATED / "version.h").write_text(f'#ifndef MS_VERSION_H\n#define MS_VERSION_H\n#define MS_VERSION "{VERSION}"\n#endif\n')
    build_app()
    if args.target in ("all", "setup"):
        build_setup()

if __name__ == "__main__":
    main()
