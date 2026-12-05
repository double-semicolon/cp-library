import argparse
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.realpath(os.path.join(HERE, "..", "src"))
URL_FILE = os.path.join(HERE, "url.txt")
INC = re.compile(r'^\s*#\s*include\s*"([^"]+)"')


def key(p):
    return os.path.normcase(os.path.realpath(p))


def find(name, cur):
    for d in (cur, SRC):
        p = os.path.join(d, name)
        if os.path.isfile(p) and key(p).startswith(key(SRC) + os.sep):
            return os.path.realpath(p)
    return None


def expand(path, top, seen, used, out, skip_base):
    with open(path, encoding="utf-8-sig") as f:
        lines = f.read().splitlines()
    for line in lines:
        m = INC.match(line)
        p = find(m.group(1), os.path.dirname(path)) if m else None
        if p is None:
            if top or line.strip() != "#pragma once":
                out.append(line)
            continue
        if key(p) in seen:
            continue
        seen.add(key(p))
        rel = os.path.relpath(p, SRC).replace("\\", "/")
        if rel == "base.h" and skip_base:
            continue
        used.append(rel)
        expand(p, False, seen, used, out, skip_base)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("file")
    ap.add_argument("-o", "--out")
    ap.add_argument("--clip", action="store_true")
    a = ap.parse_args()
    for s in (sys.stdout, sys.stderr):
        s.reconfigure(errors="replace")

    src = os.path.abspath(a.file)
    with open(src, encoding="utf-8-sig") as f:
        text = f.read()
    skip_base = re.search(r"^\s*#\s*define\s+rep\(", text, re.M) is not None

    out, used = [], []
    expand(src, True, set(), used, out, skip_base)

    url = ""
    if os.path.isfile(URL_FILE):
        with open(URL_FILE, encoding="utf-8-sig") as f:
            url = f.read().strip()
    if url:
        out.insert(0, "// library: " + url)
    else:
        print("警告: tools/url.txt が無いので、参照URLを入れていません。このままコンテストに提出しないこと。", file=sys.stderr)

    dst = os.path.abspath(a.out) if a.out else os.path.join(os.path.dirname(src), "_submit.cpp")
    with open(dst, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(out) + "\n")
    print("展開した部品: " + (", ".join(used) if used else "なし"))
    print("出力: " + dst + " (" + str(len(out)) + " 行)")

    if a.clip:
        cmd = "Get-Content -Raw -Encoding UTF8 -LiteralPath '" + dst.replace("'", "''") + "' | Set-Clipboard"
        r = subprocess.run(["powershell", "-NoProfile", "-Command", cmd])
        if r.returncode != 0:
            print("クリップボードへのコピーに失敗しました。出力ファイルを開いてコピーしてください。", file=sys.stderr)
            sys.exit(1)
        print("クリップボードにコピーしました。")


main()
