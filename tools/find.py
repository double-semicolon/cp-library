import os
import re
import sys
import unicodedata

import lib

KIND = {"start": "入口", "guide": "手順書", "pattern": "典型", "part": "部品"}
DROP = re.compile(r"[\s・･,、。.\-_ー‐−–—~〜()（）\[\]「」『』`'\"*:：;|/\\]")


def norm(s):
    s = unicodedata.normalize("NFKC", s).lower()
    s = "".join(chr(ord(c) - 0x60) if "ァ" <= c <= "ヶ" else c for c in s)
    return DROP.sub("", s)


def synonyms():
    out = []
    p = os.path.join(lib.HERE, "synonyms.txt")
    if os.path.exists(p):
        with open(p, encoding="utf-8") as f:
            for line in f:
                line = line.split("#")[0].strip()
                if line:
                    g = [norm(x) for x in line.split(",") if norm(x)]
                    if len(g) >= 2:
                        out.append(g)
    return out


def alts(term, syn):
    t = norm(term)
    out = [t]
    for g in syn:
        if t in g:
            out += [x for x in g if x not in out]
    return out


def plain(s):
    s = re.sub(r"\[([^\]]*)\]\([^)]*\)", r"\1", s)
    s = s.replace("`", "").replace("**", "")
    return s.strip().strip("|").strip()


def fields(c):
    out = []
    out.append((100, 0, norm(c.title), c.title))
    for w in c.words:
        out.append((80, 0, norm(w), w))
    out.append((60, 0, norm(c.slug), c.slug))
    for i in range(c.body, len(c.lines)):
        s = c.lines[i]
        if not s.strip() or s.startswith("```") or s.startswith("# ") or re.fullmatch(r"[|\-: ]+", s):
            continue
        if i in c.code:
            w = 8
        elif s.startswith("#"):
            w = 50
        elif s.lstrip().startswith("|"):
            w = 30
        else:
            w = 20
        out.append((w, i + 1, norm(s), plain(s)))
    return out


def search(query, cs=None, syn=None, partial=False):
    cs = cs if cs is not None else lib.cards(with_start=True)
    syn = syn if syn is not None else synonyms()
    terms = [alts(t, syn) for t in re.split(r"[\s　]+", query.strip()) if norm(t)]
    res = []
    for c in cs:
        fs = fields(c)
        score = 0
        hit = {}
        got = 0
        for al in terms:
            best = 0
            for w, line, text, raw in fs:
                if any(a in text for a in al):
                    g = w
                    if line == 0 and any(a == text for a in al):
                        g += 20
                    best = max(best, g)
                    if line:
                        hit[line] = (max(hit.get(line, (0, ""))[0], w) + (10 if line in hit else 0), raw)
            if best:
                got += 1
                score += best
        if terms and (got == len(terms) or (partial and got)):
            if c.kind == "start":
                score -= 40
            lines = sorted(hit.items(), key=lambda x: (-x[1][0], x[0]))
            res.append((got, score, c, lines))
    res.sort(key=lambda x: (-x[0], -x[1], x[2].path))
    return [(s, c, lines) for g, s, c, lines in res]


def near(query, cs=None):
    cs = cs if cs is not None else lib.cards(with_start=True)
    qs = []
    for t in re.split(r"[\s　]+", query.strip()):
        t = norm(t)
        for i in range(len(t) - 1):
            if t[i:i + 2] not in qs:
                qs.append(t[i:i + 2])
    need = max(2, (len(qs) + 1) // 2)
    res = []
    for c in cs:
        best = {}
        hit = {}
        for w, line, text, raw in fields(c):
            n = 0
            for g in qs:
                if g in text:
                    n += 1
                    if w > best.get(g, 0):
                        best[g] = w
            if line and n >= 2:
                hit[line] = (n * w, raw)
        if qs and len(best) >= need:
            score = sum(best.values()) - (40 if c.kind == "start" else 0)
            lines = sorted(hit.items(), key=lambda x: (-x[1][0], x[0]))
            res.append((len(best), score, c, lines))
    res.sort(key=lambda x: (-x[0], -x[1], x[2].path))
    return [(s, c, lines) for g, s, c, lines in res]


def show(res, top, per):
    base = os.path.relpath(lib.ROOT, os.getcwd()).replace("\\", "/")
    pre = "" if base == "." else base + "/"
    for k, (score, c, lines) in enumerate(res[:top]):
        tag = KIND.get(c.kind, "")
        info = "・".join(x for x in (tag, c.level, lib.AREA_NAME.get(c.area, "")) if x)
        print(str(k + 1) + ". " + c.title + " ［" + info + "］")
        print("   " + pre + c.path)
        for line, (w, raw) in sorted(lines[:per]):
            t = raw if len(raw) <= 70 else raw[:70] + "…"
            print("   " + pre + c.path + ":" + str(line) + "  " + t)
    if len(res) > top:
        print("ほかに " + str(len(res) - top) + " 枚（-n " + str(len(res)) + " で全部出す）")


def main():
    lib.utf8()
    args = sys.argv[1:]
    top, per = 8, 3
    words = []
    i = 0
    while i < len(args):
        if args[i] == "-n" and i + 1 < len(args):
            top = int(args[i + 1])
            i += 2
        elif args[i] == "-l" and i + 1 < len(args):
            per = int(args[i + 1])
            i += 2
        else:
            words.append(args[i])
            i += 1
    q = " ".join(words)
    if not q.strip():
        print("使い方: python tools/find.py 言葉 [言葉 …]  [-n 出す枚数] [-l 1枚あたりの行数]")
        print("例: python tools/find.py セグ木 最大    python tools/find.py 転倒数    python tools/find.py max_right")
        return
    res = search(q)
    if not res:
        res = search(q, partial=True)
        if res:
            print("全部の言葉を含むカードは無いので、どれかを含むカードを出します。")
    if not res:
        res = near(q)
        if res:
            print("その言葉そのものは無いので、近い言い回しを含むカードを出します。")
    if not res:
        print("見つかりません。言葉を短くするか、別の言い方で試してください。別名は tools/synonyms.txt に足せます。")
        return
    show(res, top, per)


if __name__ == "__main__":
    main()
