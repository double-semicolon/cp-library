import json
import os
import sys

import lib

ROOT = lib.ROOT
KIND = {"guide": "手順書", "pattern": "典型", "part": "部品"}
OUT = ("INDEX.md", "search.html")


def raw_synonyms():
    out = []
    p = os.path.join(lib.HERE, "synonyms.txt")
    if os.path.exists(p):
        with open(p, encoding="utf-8") as f:
            for line in f:
                g = [x.strip() for x in line.split("#")[0].split(",") if x.strip()]
                if len(g) >= 2:
                    out.append(g)
    return out


def repo():
    p = os.path.join(lib.HERE, "url.txt")
    if os.path.exists(p):
        with open(p, encoding="utf-8") as f:
            return f.read().strip().rstrip("/")
    return ""


def row(c, cols):
    v = {"card": "[" + c.title + "](" + c.path + ")", "kind": KIND.get(c.kind, ""), "level": c.level, "words": ", ".join(c.words)}
    return "| " + " | ".join(v[k] for k in cols) + " |"


def index_md(cs):
    n = {k: sum(1 for c in cs if c.kind == k) for k in KIND}
    out = [
        "# 索引",
        "",
        "`python tools/index.py` が作るファイル（手では直さない）。分野ごとにカードを並べてある。",
        "",
        "- 言葉で探すなら、ターミナルで `python tools/find.py 言葉`、またはブラウザで [search.html](search.html)。表記のゆれや別名も拾う。",
        "- 問題を解くときに最初に開くのは [START.md](START.md)。",
        "- 手順書 " + str(n["guide"]) + " 枚、典型 " + str(n["pattern"]) + " 枚、部品 " + str(n["part"]) + " 枚。",
        "",
        "## 手順書",
        "",
        "| カード | 探すときの言葉 |",
        "|---|---|",
    ]
    out += [row(c, ("card", "words")) for c in cs if c.kind == "guide"]
    for key, name in lib.AREAS:
        g = [c for c in cs if c.kind != "guide" and c.area == key]
        if not g:
            continue
        g.sort(key=lambda c: (c.kind != "pattern", c.level or "Z", c.path))
        out += ["", "## " + name + "（" + str(len(g)) + " 枚）", "", "| カード | 種類 | 難度 | 探すときの言葉 |", "|---|---|---|---|"]
        out += [row(c, ("card", "kind", "level", "words")) for c in g]
    return "\n".join(out) + "\n"


def js(x):
    return json.dumps(x, ensure_ascii=False, separators=(",", ":")).replace("<", "\u003c").replace("\u2028", "\u2028").replace("\u2029", "\u2029")


def search_html(cs):
    with open(os.path.join(lib.HERE, "search_template.html"), encoding="utf-8") as f:
        t = f.read()
    rows = []
    for c in cs:
        rows.append(js({"p": c.path, "k": c.kind, "t": c.title, "l": c.level, "a": lib.AREA_NAME.get(c.area, ""), "w": c.words, "s": c.slug, "x": c.text}))
    for key, val in (("/*CARDS*/", ",\n".join(rows)), ("/*SYN*/", js(raw_synonyms())), ("/*AREAS*/", js([n for _, n in lib.AREAS])), ("/*REPO*/", js(repo()))):
        if t.count(key) != 1:
            raise SystemExit("search_template.html に " + key + " がちょうど1つ必要")
        t = t.replace(key, val)
    return t


def build():
    cs = lib.cards()
    return {"INDEX.md": index_md(cs), "search.html": search_html(lib.cards(with_start=True))}


def stale():
    out = []
    for name, text in build().items():
        p = os.path.join(ROOT, name)
        cur = None
        if os.path.exists(p):
            with open(p, encoding="utf-8") as f:
                cur = f.read()
        if cur != text:
            out.append(name)
    return out


def main():
    lib.utf8()
    if "--check" in sys.argv:
        s = stale()
        if s:
            print("古い: " + ", ".join(s) + "（python tools/index.py で作り直す）")
            sys.exit(1)
        print("INDEX.md と search.html は最新です")
        return
    for name, text in build().items():
        with open(os.path.join(ROOT, name), "w", encoding="utf-8", newline="\n") as f:
            f.write(text)
    print("INDEX.md と search.html を作りました")


if __name__ == "__main__":
    main()
