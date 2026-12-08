#!/usr/bin/env python3
"""Run the simulated Win32 tests against the built binaries; keep artifacts under build/tests."""
import shutil
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VERSION = (ROOT / "VERSION").read_text().strip()
APP = ROOT / "dist" / f"MonitorSnap-Studio-{VERSION}.exe"
SETUP = ROOT / "dist" / f"MonitorSnap-Studio-{VERSION}-Setup.exe"
WORK = ROOT / "build/tests"

def run(*args, log=None):
    args = [str(a) for a in args]
    if log is None:
        subprocess.run(args, cwd=WORK, check=True)
        return
    with (WORK / log).open("w") as f:
        result = subprocess.run(args, cwd=WORK, stdout=f, stderr=subprocess.STDOUT)
    if result.returncode:
        print((WORK / log).read_text())
        result.check_returncode()

def main():
    if not APP.exists() or not SETUP.exists():
        raise SystemExit("Run python3 scripts/build.py first.")
    WORK.mkdir(parents=True, exist_ok=True)
    ffmpeg = shutil.which("ffmpeg")
    if not ffmpeg:
        raise SystemExit("FFmpeg is required to validate generated video fixtures.")
    shutil.copyfile(ROOT / "tests/fixtures/test-frame.jpg", WORK / "test-frame.jpg")
    run("gcc", "-O2", "-fno-builtin", ROOT / "tests/smoke.c", "-o", "smoke")
    run("gcc", "-O2", ROOT / "tests/setup-smoke.c", "-o", "setup-smoke")
    for mode in range(4):
        run("./smoke", APP, mode, mode, log=f"smoke-{mode}.log")
        run(ffmpeg, "-v", "error", "-i", "smoke-video.avi", "-f", "null", "-")
        run("./setup-smoke", SETUP, 0, mode, log=f"setup-{mode}.log")
        if (WORK / "installed-payload.exe").read_bytes() != APP.read_bytes():
            raise AssertionError("Installer embedded payload differs from portable executable.")
        print(f"PASS: app audio/language {mode}, video decode, installer language {mode}, identical payload")
    for mode in (1, 2):
        run("./setup-smoke", SETUP, mode, log=f"uninstall-{mode}.log")
        print(f"PASS: uninstall mode {mode}")
    print("All simulated tests passed. Real Windows UI/hardware testing is still required.")

if __name__ == "__main__":
    main()
