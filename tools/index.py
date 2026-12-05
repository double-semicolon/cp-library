import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.realpath(os.path.join(HERE, ".."))


def meta(path):
    with open(path, encoding="utf-8-sig") as f:
        t = f.read()
    m = re.match(r"---\n(.*?)\n---\n", t, re.S)
    d = {}
    if m:
        for line in m.group(1).splitlines():
            k, _, v = line.partition(":")
            d[k.strip()] = v.strip()
    h = re.search(r"^# (.+)$", t, re.M)
    d.setdefault("title", h.group(1) if h else os.path.basename(path))
    return d


def rows(pattern):
    out = []
    for f in sorted(glob.glob(os.path.join(ROOT, pattern), recursive=True)):
        rel = os.path.relpath(f, ROOT).replace("\\", "/")
        d = meta(f)
        words = d.get("words", "").strip("[]")
        out.append("| [" + d["title"] + "](" + rel + ") | " + d.get("level", "") + " | " + words + " |")
    return out


def main():
    for s in (sys.stdout, sys.stderr):
        s.reconfigure(errors="replace")
    lines = ["# 索引", "", "`python tools/index.py` で作り直す。言い回しから探すときは、このページを検索する。問題を解くときに最初に開くのは [START.md](START.md)。", ""]
    for name, pat in (("手順書", "guide/*.md"), ("典型カード", "pattern/*.md"), ("部品カード", "src/**/*.md")):
        lines += ["## " + name, "", "| カード | 難度 | 言い回し |", "|---|---|---|"] + rows(pat) + [""]
    with open(os.path.join(ROOT, "INDEX.md"), "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(lines))
    print("INDEX.md を作りました")


main()
