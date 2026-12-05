import glob
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.realpath(os.path.join(HERE, ".."))
SRC = os.path.join(ROOT, "src")
BIN = os.path.join(ROOT, "test", "bin")


def main():
    for s in (sys.stdout, sys.stderr):
        s.reconfigure(errors="replace")
    filt = sys.argv[1] if len(sys.argv) > 1 else ""
    os.makedirs(BIN, exist_ok=True)
    tests = sorted(glob.glob(os.path.join(ROOT, "test", "**", "*.cpp"), recursive=True))
    ng = []
    for t in tests:
        rel = os.path.relpath(t, ROOT).replace("\\", "/")
        if filt not in rel:
            continue
        exe = os.path.join(BIN, os.path.splitext(os.path.basename(t))[0] + ".exe")
        print("== " + rel, flush=True)
        c = subprocess.run(["g++", "-std=c++23", "-O2", "-Wall", "-D_GLIBCXX_DEBUG", "-I", SRC, t, "-o", exe])
        if c.returncode != 0:
            ng.append(rel + " (コンパイル失敗)")
            continue
        r = subprocess.run([exe])
        if r.returncode != 0:
            ng.append(rel)
    print()
    if ng:
        print("失敗: " + ", ".join(ng))
        sys.exit(1)
    print("すべて通りました")


main()
