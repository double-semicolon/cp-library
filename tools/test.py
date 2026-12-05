import concurrent.futures
import glob
import hashlib
import json
import os
import re
import subprocess
import sys

import lib

ROOT = lib.ROOT
SRC = os.path.join(ROOT, "src")
GEN = os.path.join(ROOT, "test", ".gen")
BIN = os.path.join(ROOT, "test", "bin")
CACHE = os.path.join(BIN, "passed.json")
FLAGS = ["-std=c++23", "-O2", "-Wall", "-D_GLIBCXX_DEBUG"]
INC = [SRC, GEN]


def extract():
    want = {}
    for name, (c, b) in lib.snippets().items():
        want[os.path.join(GEN, name)] = b[2]
    for p, text in want.items():
        os.makedirs(os.path.dirname(p), exist_ok=True)
        old = None
        if os.path.exists(p):
            with open(p, encoding="utf-8") as f:
                old = f.read()
        if old != text:
            with open(p, "w", encoding="utf-8", newline="\n") as f:
                f.write(text)
    keep = {os.path.normpath(x) for x in want}
    for p in glob.glob(os.path.join(GEN, "**", "*.inc"), recursive=True):
        if os.path.normpath(p) not in keep:
            os.remove(p)


def deps(path, seen):
    path = os.path.normpath(path)
    if path in seen:
        return
    seen.add(path)
    with open(path, encoding="utf-8-sig", errors="replace") as f:
        t = f.read()
    for m in re.finditer(r'^\s*#\s*include\s*"([^"]+)"', t, re.M):
        for d in [os.path.dirname(path)] + INC:
            q = os.path.join(d, m.group(1))
            if os.path.exists(q):
                deps(q, seen)
                break


def digest(path):
    seen = set()
    deps(path, seen)
    h = hashlib.sha1(" ".join(FLAGS).encode())
    for p in sorted(seen):
        h.update(lib.rel(p).encode())
        with open(p, "rb") as f:
            h.update(f.read().replace(b"\r\n", b"\n"))
    return h.hexdigest()


def run(t):
    name = lib.rel(t)
    exe = os.path.join(BIN, re.sub(r"[/\\]", "__", os.path.splitext(name)[0][len("test/"):]) + ".exe")
    cmd = ["g++"] + FLAGS + sum([["-I", d] for d in INC], []) + [t, "-o", exe]
    c = subprocess.run(cmd, capture_output=True, text=True, encoding="utf-8", errors="replace")
    if c.returncode != 0:
        return name, False, "コンパイル失敗\n" + c.stderr[-3000:]
    try:
        r = subprocess.run([exe], capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=600)
    except subprocess.TimeoutExpired:
        return name, False, "時間切れ（600 秒）"
    out = (r.stdout + r.stderr).strip()
    return name, r.returncode == 0, out[-2000:]


def main():
    lib.utf8()
    args = [a for a in sys.argv[1:] if not a.startswith("-")]
    force = "--all" in sys.argv
    filt = args[0] if args else ""
    os.makedirs(BIN, exist_ok=True)
    extract()
    tests = [t for t in sorted(glob.glob(os.path.join(ROOT, "test", "**", "*.cpp"), recursive=True)) if filt in lib.rel(t)]
    cache = {}
    if os.path.exists(CACHE):
        with open(CACHE, encoding="utf-8") as f:
            cache = json.load(f)
    todo, skip = [], 0
    dig = {}
    for t in tests:
        dig[lib.rel(t)] = digest(t)
        if not force and cache.get(lib.rel(t)) == dig[lib.rel(t)]:
            skip += 1
        else:
            todo.append(t)
    ng = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, min(8, (os.cpu_count() or 2) - 1))) as ex:
        for name, ok, out in ex.map(run, todo):
            print(("ok  " if ok else "NG  ") + name + ("" if ok else "\n" + out), flush=True)
            if ok:
                cache[name] = dig[name]
            else:
                cache.pop(name, None)
                ng.append(name)
    with open(CACHE, "w", encoding="utf-8") as f:
        json.dump(cache, f, indent=0, sort_keys=True)
    print()
    print("実行 " + str(len(todo)) + " 本、変更なしで省略 " + str(skip) + " 本（全部やり直すなら --all）")
    if ng:
        print("失敗: " + ", ".join(ng))
        sys.exit(1)
    print("すべて通りました")


main()
