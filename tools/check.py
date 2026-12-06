import glob
import os
import re
import sys

import find
import index
import lib

ROOT = lib.ROOT
NEED = {
    "guide": ["title", "words"],
    "pattern": ["title", "level", "area", "words"],
    "part": ["title", "status", "level", "words"],
}
SECT = {"pattern": ["兆候", "考える手順"], "part": ["使い方"]}
LOGWORDS = ["解いた", "解けた", "解けなかった", "自力", "使用済", "初見", "本番で", "コンテスト中に", "復習"]
TYPES = r"(?:ll|int|bool|char|double|string|auto|vll|vvll|pll|vpll|vs|ull|ld|size_t|const auto|auto &|auto &&)"
START_MAX = 260
CARD_MAX = 180


def cells(line):
    s = lib.strip_code(line).replace("\\|", "  ").strip()
    if not s.startswith("|"):
        return None
    return s.strip("|").split("|")


def tables(c, err):
    i = c.body
    n = len(c.lines)
    while i < n:
        if i in c.code or cells(c.lines[i]) is None:
            i += 1
            continue
        w = len(cells(c.lines[i]))
        j = i
        while j < n and j not in c.code and cells(c.lines[j]) is not None:
            if len(cells(c.lines[j])) != w:
                err(c, j + 1, "表の列の数が見出しと違う（" + str(len(cells(c.lines[j]))) + " 列、見出しは " + str(w) + " 列）")
            j += 1
        i = j


def reach(cs):
    by = {c.path: c for c in cs}
    dist = {"START.md": 0}
    cur = ["START.md"]
    while cur:
        nxt = []
        for p in cur:
            for t, _, _ in by[p].targets():
                if t in by and t not in dist:
                    dist[t] = dist[p] + 1
                    nxt.append(t)
        cur = nxt
    return dist


def used():
    out = {}
    for t in glob.glob(os.path.join(ROOT, "test", "**", "*.cpp"), recursive=True):
        with open(t, encoding="utf-8-sig", errors="replace") as f:
            for m in re.finditer(r'#include "([^"]+)"', f.read()):
                out.setdefault(m.group(1), []).append(lib.rel(t))
    return out


def main():
    lib.utf8()
    errs, warns = [], []

    def err(c, line, msg):
        errs.append(c.path + ":" + str(line) + " " + msg)

    def warn(c, line, msg):
        warns.append(c.path + ":" + str(line) + " " + msg)

    cs = lib.cards(with_start=True)
    extra = [lib.Card(os.path.join(ROOT, p), "doc") for p in ("README.md",) if os.path.exists(os.path.join(ROOT, p))]
    areas = dict(lib.AREAS)
    for c in cs + extra:
        if c.kind in NEED:
            for k in NEED[c.kind]:
                if not c.meta.get(k):
                    err(c, 1, "先頭の欄に " + k + " が無い")
            if c.meta.get("title") and c.h1 != c.meta["title"]:
                err(c, 1, "title と最初の見出しが違う")
            if c.meta.get("area") and c.meta["area"] not in areas:
                err(c, 1, "area が一覧に無い: " + c.meta["area"])
            if c.level and c.level not in list("ABCDEFG"):
                err(c, 1, "level は A〜G の1文字")
        for s in SECT.get(c.kind, []):
            if not any(lv == 2 and t.startswith(s) for lv, t, _ in c.heads):
                err(c, 1, "見出し「" + s + "」が無い")
        for t, line, url in c.targets():
            if not os.path.exists(os.path.join(ROOT, t)):
                err(c, line, "リンク先が無い: " + url)
        tables(c, err)
        for i in range(max(c.body, 1), len(c.lines)):
            if i in c.code:
                continue
            s, up = c.lines[i], c.lines[i - 1]
            if s.startswith("#") and up.strip() and i - 1 >= c.body:
                err(c, i + 1, "見出しの前に空行が無い")
            if up.startswith("#") and s.strip() and i - 1 not in c.code:
                err(c, i + 1, "見出しの後に空行が無い")
            if cells(s) is not None and up.strip() and cells(up) is None and i - 1 not in c.code:
                err(c, i + 1, "表の前に空行が無い")
            if s.startswith("```") and up.strip() and i - 1 not in c.code:
                err(c, i + 1, "コードの前に空行が無い")
        for i in range(c.body, len(c.lines)):
            s = c.lines[i]
            for w in LOGWORDS if c.kind != "doc" else []:
                if w in s:
                    warn(c, i + 1, "解いた記録に見える言葉「" + w + "」（記録は log/ に書く）")
        for lang, first, code in c.blocks:
            if lang != "cpp":
                continue
            for k, s in enumerate(code.split("\n")):
                t = re.sub(r'"(\\.|[^"\\])*"', '""', s)
                if "//" in t:
                    err(c, first + k, "コードにコメントがある")
                m = re.search(r"\b" + TYPES + r"\s*&{0,2}\s*(?:\w+\s*(?:=[^,;]*)?,\s*)*(" + "|".join(lib.MACROS) + r")\b\s*(?:[=;,\[{)]|$)", t)
                if m:
                    err(c, first + k, "変数名がテンプレートのマクロと同じ: " + m.group(1))
    for h in sorted(glob.glob(os.path.join(ROOT, "src", "*", "*.h"))):
        r = lib.rel(h)
        if not os.path.exists(h[:-2] + ".md"):
            errs.append(r + ":1 カード（.md）が無い")
    inc = used()
    allh = os.path.join(ROOT, "test", "misc", "all_headers_test.cpp")
    together = set(re.findall(r'#include "([^"]+)"', open(allh, encoding="utf-8").read())) if os.path.exists(allh) else set()
    for h in sorted(glob.glob(os.path.join(ROOT, "src", "*", "*.h"))):
        key = lib.rel(h)[len("src/"):]
        if not [t for t in inc.get(key, []) if not t.endswith("all_headers_test.cpp")]:
            warns.append(lib.rel(h) + ":1 この部品を直接 include しているテストが無い")
        if key not in together:
            errs.append(lib.rel(h) + ":1 test/misc/all_headers_test.cpp に include が無い（全部の部品を同時に使えるかの確認）")
    dist = reach(cs)
    for c in cs:
        if c.path not in dist:
            err(c, 1, "START.md からたどり着けない")
        elif dist[c.path] > 2:
            err(c, 1, "START.md から " + str(dist[c.path]) + " クリックかかる（2 以内にする）")
    start = cs[0]
    if len(start.lines) > START_MAX:
        warns.append("START.md:1 " + str(len(start.lines)) + " 行ある（" + str(START_MAX) + " 行を超えたら、表を手順書へ移すことを考える）")
    snips = lib.snippets()
    miss = [n for n in snips if n not in inc]
    skip = set()
    sp = os.path.join(ROOT, "test", "unverified.txt")
    if os.path.exists(sp):
        with open(sp, encoding="utf-8") as f:
            skip = {x.split("#")[0].strip() for x in f if x.split("#")[0].strip()}
    for n in sorted(skip):
        if n not in snips:
            warns.append("test/unverified.txt:1 もう無いコード片が載っている: " + n)
        elif n in inc:
            warns.append("test/unverified.txt:1 テストされているのに載っている: " + n)
    new = [n for n in miss if n not in skip]
    for n in sorted(new):
        c, b = snips[n]
        errs.append(c.path + ":" + str(b[1]) + " このコード片はテストに入っていない（" + n + "）。test/snip/ のどれかで #include する")
    whole = " ".join(find.norm(c.text) for c in cs)
    for g in find.synonyms():
        if not any(x in whole for x in g):
            warns.append("tools/synonyms.txt:1 どのカードにも出てこない組: " + ", ".join(g))
    seen = {}
    for c in cs:
        for w in c.words:
            seen.setdefault(find.norm(w), []).append(c)
    for w, lst in sorted(seen.items()):
        if len(lst) >= 4:
            warns.append(lst[0].path + ":1 words の「" + lst[0].words[[find.norm(x) for x in lst[0].words].index(w)] + "」が " + str(len(lst)) + " 枚にある（探すときに絞れない）")
    for c in cs:
        if c.kind in ("pattern", "part") and len(c.lines) > CARD_MAX:
            warns.append(c.path + ":1 " + str(len(c.lines)) + " 行ある（" + str(CARD_MAX) + " 行を超えたら、分けることを考える）")
    for name in index.stale():
        warns.append(name + ":1 カードの変更が入っていない（python tools/index.py で作り直す）")
    fc = os.path.join(lib.HERE, "find_cases.txt")
    ncase = 0
    if os.path.exists(fc):
        every = lib.cards(with_start=True)
        syn = find.synonyms()
        for k, line in enumerate(open(fc, encoding="utf-8").read().splitlines()):
            line = line.split("#")[0].strip()
            if not line:
                continue
            if "=>" not in line:
                errs.append("tools/find_cases.txt:" + str(k + 1) + " 「言葉 => カード」の形になっていない")
                continue
            q, want = [x.strip() for x in line.split("=>", 1)]
            ncase += 1
            got = [c.path for s, c, ls in find.search(q, every, syn)]
            if want not in got[:3]:
                at = str(got.index(want) + 1) + " 番目" if want in got else "出てこない"
                errs.append("tools/find_cases.txt:" + str(k + 1) + " 「" + q + "」で探しても " + want + " が上位3件に入らない（今は" + at + "）")
    for x in errs:
        print("NG    " + x)
    for x in warns:
        print("注意  " + x)
    print()
    nk = {k: sum(1 for c in cs if c.kind == k) for k in ("guide", "pattern", "part")}
    print("手順書 " + str(nk["guide"]) + "・典型 " + str(nk["pattern"]) + "・部品 " + str(nk["part"]) + "、コード片 " + str(len(snips)) + " 個のうちテスト済み " + str(len(snips) - len(miss)) + " 個（対象外として登録 " + str(len(miss) - len(new)) + " 個）")
    per = []
    for key, name in lib.AREAS:
        k = sum(1 for c in cs if c.kind in ("pattern", "part") and c.area == key)
        if k:
            per.append(name + " " + str(k))
    print("分野ごと: " + "、".join(per))
    print("START.md " + str(len(start.lines)) + " 行（目安 " + str(START_MAX) + " 行まで）")
    print("検索の確認 " + str(ncase) + " 個（tools/find_cases.txt）")
    print("NG " + str(len(errs)) + " 件、注意 " + str(len(warns)) + " 件")
    if errs:
        sys.exit(1)


main()
