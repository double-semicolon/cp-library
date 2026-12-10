import argparse
import ctypes
import html
import os
import re
import subprocess
import sys
import tempfile
import time
import urllib.error
import urllib.request
from html.parser import HTMLParser

BAD = {
    "lf", "mp", "fi", "se", "pub", "pob", "ll", "ld", "ull", "vll", "vvll", "vld", "vs", "vb", "qll", "sll", "pll",
    "rep", "vin", "all", "rall", "sum", "maxel", "minel", "nexper", "popcnt", "clf", "csp", "dump", "makev",
    "and", "or", "not", "xor", "do", "if", "for", "int", "new", "this", "auto", "char", "long", "case", "else",
    "i", "j",
}
CASE = re.compile(r"case|test", re.I)
HD = "…"
SEP = "\x01"
SA = "\x02"
SB = "\x03"
DOTS = r"\\(?:ldots|cdots|dotsc|dotsb|dotsm|dotso|dots)(?![A-Za-z])"
ITEM = re.compile(r"([A-Za-z]+)'*(?:_(\{(?:[^{}]|\{[^{}]*\})*\}|[A-Za-z0-9]))?")


class Stop(Exception):
    pass


def strip_tags(s):
    return html.unescape(re.sub(r"<[^>]+>", "", s))


class Tree(HTMLParser):
    def __init__(self):
        super().__init__(convert_charrefs=True)
        self.root = ["", []]
        self.st = [self.root]

    def handle_starttag(self, tag, attrs):
        n = [dict(attrs).get("class") or "", []]
        self.st[-1][1].append(n)
        self.st.append(n)

    def handle_endtag(self, tag):
        if len(self.st) > 1:
            self.st.pop()

    def handle_data(self, d):
        self.st[-1][1].append(d)


def has(n, cls):
    return not isinstance(n, str) and (cls in n[0].split() or any(has(c, cls) for c in n[1]))


def ktext(n):
    if isinstance(n, str):
        return n.replace("\u200b", "")
    c = n[0].split()
    if "vlist-s" in c or "katex-mathml" in c:
        return ""
    inner = "".join(ktext(x) for x in n[1])
    if "msupsub" in c:
        return ("_" if has(n, "vlist-t2") else "^") + "{" + inner + "}"
    if "mspace" in c:
        return " " if inner else ""
    return inner


def find(n, cls):
    if isinstance(n, str):
        return None
    if cls in n[0].split():
        return n
    for c in n[1]:
        r = find(c, cls)
        if r:
            return r
    return None


def katex(v):
    tr = Tree()
    tr.feed(v)
    k = find(tr.root, "katex-html")
    if not k:
        return None
    at = []
    for b in k[1]:
        if isinstance(b, str):
            continue
        for ch in b[1] if "base" in b[0].split() else [b]:
            t = ktext(ch)
            if not isinstance(ch, str) and "mathnormal" in ch[0].split() and t.isascii() and t.isalpha():
                at += [(x, True) for x in t]
            elif t:
                at.append((t, False))
    res, prev = "", None
    for t, bare in at:
        if prev and t.strip() and prev[0].strip():
            res += SA if bare and prev[1] else SB
        res += t
        prev = (t, bare)
    return html.escape(res)


def plain_vars(t):
    def f(m):
        a = re.search(r"<annotation[^>]*>(.*?)</annotation>", m.group(1), re.S)
        r = a.group(1) if a else katex(m.group(1))
        return "<var>" + (re.sub(r"<[^>]+>", "", m.group(1)) if r is None else r) + "</var>"

    return re.sub(r"<var\b[^>]*>(.*?)</var>", f, t, flags=re.S)


def sections(t):
    ps = re.split(r"<h3\b[^>]*>(.*?)</h3>", t, flags=re.S)
    res = []
    for k in range(1, len(ps) - 1, 2):
        title = re.sub(r"(Copy|コピー)\s*$", "", strip_tags(ps[k]).strip()).strip()
        res.append((title, ps[k + 1]))
    return res


def pres(body):
    ps = re.findall(r"<pre\b[^>]*>(.*?)</pre>", body, re.S)
    return [strip_tags(re.sub(r"</var>\s*<var>", lambda m: m.group(0) + SEP if m.group(0) == "</var><var>" else m.group(0), p)).replace("\r", "") for p in ps]


def str_names(body):
    res = set()
    for li in re.findall(r"<li\b[^>]*>(.*?)</li>", body, re.S):
        m = re.match(r"(.*?)(は[^、。]*文字列| (?:is|are) [^,.;]*strings?\b)", li, re.S)
        if not m:
            continue
        for v in re.findall(r"<var>(.*?)</var>", m.group(1), re.S):
            v = re.sub(r"_(\{[^{}]*\}|.)", "", html.unescape(v))
            res.update(re.findall(r"[A-Za-z]+", re.sub(r"\\[A-Za-z]+", " ", v)))
    return res


def page(t):
    t = plain_vars(t)
    secs = sections(t)
    fmt, samples, strs, seen = None, [], set(), set()
    for title, body in secs:
        if fmt is None and title in ("入力", "Input"):
            fmt = pres(body)
        elif title in ("制約", "Constraints") and not strs:
            strs = str_names(body)
        m = re.match(r"(入力例|Sample Input)\s*(\d+)", title)
        if m and m.group(2) not in seen:
            seen.add(m.group(2))
            p = pres(body)
            if p:
                samples.append(p[0].split())
    return fmt, samples, strs


def tex(s, opt):
    glue = opt[2]
    s = html.unescape(s).replace(SA, "" if opt[0] else " ").replace(SB, "" if opt[1] else " ")
    s = s.replace("−", "-").replace("×", "*").replace("⋅", "*").replace("\u200b", "")
    for a in ("\\,", "\\ ", "\\;", "\\:", "~", "\\quad", "\\qquad", "\\space", "\u3000", "\xa0", "\t"):
        s = s.replace(a, " ")
    s = s.replace("\\!", "").replace("\\_", "_").replace("\\lbrace", "{").replace("\\rbrace", "}")
    s = re.sub(r"\\hspace\*?\{[^{}]*\}", " ", s)
    s = re.sub(r"\\(left|right|displaystyle|textstyle|mathstrut)(?![A-Za-z])", "", s)
    for _ in range(3):
        s = re.sub(r"\\(?:mathrm|text|textrm|textit|texttt|textsf|mathit|mathtt|mathsf|mathbf|operatorname|rm|it|tt)\s*\{([^{}]*)\}", r"\1", s)
        s = re.sub(r"\{\\(?:rm|it|tt|bf)\s+([^{}]*)\}", r"\1", s)
    s = re.sub(r"\s*([_^])\s*", r"\1", s)
    s = re.sub(r"([A-Za-z])((?:\[[^\[\]]*\])+)", lambda m: m.group(1) + "_{" + ",".join(re.findall(r"\[([^\[\]]*)\]", m.group(2))) + "}", s)
    s = re.sub(r"\.\.\.+|⋯|" + DOTS, lambda m: HD + (" " if m.group(0)[0] == "\\" else ""), s).replace(SEP, "")
    if re.fullmatch(r"(\\vdots|\\ddots|⋮|:|\.|\\cdot|\s|" + HD + r")+", s):
        return "VDOTS"
    if glue:
        s = re.sub(r"(?<=\S)" + HD + r"\s*", HD, s)
    else:
        s = s.replace(HD, " " + HD + " ")
    out, d = [], 0
    for ch in s:
        if ch == "{":
            d += 1
        elif ch == "}":
            d -= 1
        if ch == " " and d > 0:
            continue
        out.append(ch)
    return "".join(out).strip()


def idxs(sub):
    if sub is None:
        return []
    if sub[0] == "{":
        sub = sub[1:-1]
    res, d, cur = [], 0, ""
    for ch in sub:
        if ch == "{":
            d += 1
        elif ch == "}":
            d -= 1
        elif ch == "," and d == 0:
            res.append(cur)
            cur = ""
            continue
        else:
            cur += ch
    res.append(cur)
    return res


def atoms(chunk):
    res, p = [], 0
    while p < len(chunk):
        if chunk[p] == HD:
            res.append(HD)
            p += 1
            continue
        m = ITEM.match(chunk, p)
        if not m:
            return None
        res.append(["it", m.group(1), idxs(m.group(2)), False])
        p = m.end()
    return res


def is_next(a, b):
    return a.isdigit() and b.isdigit() and int(b) == int(a) + 1


def row(line, opt):
    glue = opt[2]
    s = tex(line, opt)
    if s == "VDOTS":
        return s
    els = []
    for chunk in s.split():
        at = atoms(chunk)
        if at is None:
            return None
        if glue and len(at) > 1:
            f = at[0]
            if f == HD:
                return None
            els.append(["it", f[1], f[2][:-1], True])
        else:
            els += at
    res, k = [], 0
    while k < len(els):
        e = els[k]
        if e == HD:
            return None
        if e[3] or not e[2]:
            res.append(e)
            k += 1
            continue
        name, pre, first, last = e[1], e[2][:-1], e[2][-1], e[2][-1]
        k += 1
        n = 1
        while k < len(els):
            x = els[k]
            if x == HD:
                y = els[k + 1] if k + 1 < len(els) else None
                if not y or y == HD or y[3] or y[1] != name or y[2][:-1] != pre:
                    return None
                last = y[2][-1]
                n += 2
                k += 2
                break
            if x[3] or x[1] != name or x[2][:-1] != pre or not is_next(last, x[2][-1] if x[2] else ""):
                break
            last = x[2][-1]
            n += 1
            k += 1
        if n == 1:
            res.append(e)
        else:
            res.append(["seq", name, pre, first, last])
    return res


def rowdiff(r1, r2):
    if len(r1) != len(r2):
        return None
    pairs = []
    for x, y in zip(r1, r2):
        if x[0] != y[0] or x[1] != y[1] or len(x[2]) != len(y[2]):
            return None
        pairs += list(zip(x[2], y[2]))
        if x[0] == "it":
            if x[3] != y[3]:
                return None
        else:
            pairs += [(x[3], y[3]), (x[4], y[4])]
    ab = None
    for p, q in pairs:
        if p != q and p.isdigit():
            ab = (p, q)
            break
    if not ab:
        return None
    a, b = ab
    for p, q in pairs:
        if p == q or (p, q) == (a, b):
            continue
        if p.endswith("_" + a) and p[: -len(a)] + b == q:
            continue
        return None
    return ab


class Gen:
    def __init__(self):
        self.names = {}
        self.used = set()
        self.keep = set()

    def nm(self, t):
        if t in self.names:
            return self.names[t]
        c = re.sub(r"[\W_]", "", t)
        low = c if re.sub(r"_.*", "", t) in self.keep else c.lower()
        for cand in (low, c, low + "2", low + "3", low + "_"):
            if cand not in self.used and cand not in BAD:
                break
        self.used.add(cand)
        self.names[t] = cand
        return cand

    def lin(self, e):
        if e in self.names:
            return self.names[e], 0
        toks = re.findall(r"\d+|[A-Za-z]|[-+^*]|\\times|\\cdot|.", e)
        pos = 0

        def factor():
            nonlocal pos
            if pos >= len(toks):
                raise Stop
            t = toks[pos]
            pos += 1
            if t.isdigit():
                if pos < len(toks) and toks[pos] == "^":
                    if t != "2" or pos + 1 >= len(toks) or not toks[pos + 1].isalpha():
                        raise Stop
                    pos += 2
                    return "(1LL << " + self.nm(toks[pos - 1]) + ")", 1
                return "", int(t)
            if t.isalpha():
                return self.nm(t), 1
            raise Stop

        def term():
            nonlocal pos
            syms, c = [], 1
            while True:
                s, v = factor()
                if s:
                    syms.append(s)
                else:
                    c *= v
                if pos < len(toks) and toks[pos] in ("*", "\\times", "\\cdot"):
                    pos += 1
                elif not (pos < len(toks) and toks[pos].isalnum()):
                    break
            if not syms:
                return "", c
            return (str(c) + " * " if c != 1 else "") + " * ".join(syms), 0

        s, c = term()
        while pos < len(toks):
            op = toks[pos]
            if op not in ("+", "-"):
                raise Stop
            pos += 1
            s2, c2 = term()
            if s2 and not s and op == "-":
                raise Stop
            if s2:
                s = s + " " + op + " " + s2 if s else s2
            c += c2 if op == "+" else -c2
        return s, c

    def cnt(self, first, last, dep=None):
        if not first.isdigit():
            raise Stop
        if dep:
            s, c = dep, 0
        else:
            s, c = self.lin(last)
        c += 1 - int(first)
        if not s:
            return str(c)
        return s if c == 0 else s + (" + " if c > 0 else " - ") + str(abs(c))

    def top(self, r):
        res, scs = [], []
        for e in r:
            if e[0] == "it":
                t = e[1] + ("_" + "_".join(e[2]) if e[2] else "")
                if e[2] and not all(x.isalnum() for x in e[2]):
                    raise Stop
                scs.append((self.nm(t), e[3]))
            elif e[3].isdigit() and e[4].isdigit() and int(e[4]) == int(e[3]) + 1 and not e[2]:
                scs += [(self.nm(e[1] + "_" + x), False) for x in (e[3], e[4])]
            else:
                if e[2]:
                    raise Stop
                if scs:
                    res.append(["scs", scs])
                    scs = []
                res.append(["arr", self.nm(e[1]), self.cnt(e[3], e[4])])
        if scs:
            res.append(["scs", scs])
        return res

    def group(self, r1, r2, a, b):
        body = []
        for x, y in zip(r1, r2):
            if x[2] != [a]:
                raise Stop
            if x[0] == "it":
                body.append(["el", self.nm(x[1]), x[3]])
            elif x[4] == y[4]:
                body.append(["row", self.nm(x[1]), self.cnt(x[3], x[4]), False])
            else:
                k = re.fullmatch(r"([A-Za-z]+)_" + re.escape(a), x[4])
                if not k:
                    raise Stop
                body.append(["row", self.nm(x[1]), self.cnt(x[3], "", self.nm(k.group(1)) + "[i]"), True])
        return ["loop", self.cnt(a, b), body]

    def find(self, rows, k):
        r = rows[k]
        j = k + 1
        while j < len(rows) and rows[j] != "VDOTS":
            j += 1
        if j < len(rows) and all(isinstance(x, list) for x in rows[k:j]):
            for p in (1, 2, 3):
                last = rows[j + 1 : j + 1 + p]
                if (j - k) % p or len(last) < p or not all(isinstance(x, list) for x in last):
                    continue
                blk = [[e for x in rows[k + d : k + d + p] for e in x] for d in range(0, j - k, p)]
                last = [e for x in last for e in x]
                ab = rowdiff(blk[0], last)
                if ab and all(rowdiff(blk[0], blk[d]) == (ab[0], str(int(ab[0]) + d)) for d in range(1, len(blk))):
                    return ab, blk[0], last, j + 1 + p
        e, ab = k + 1, None
        while e < len(rows) and isinstance(rows[e], list):
            d = rowdiff(r, rows[e])
            if not d or d[1] != str(int(d[0]) + e - k) or (ab and d[0] != ab[0]):
                break
            ab = d
            e += 1
        if ab and (e == len(rows) or rows[e] != "VDOTS"):
            return ab, r, rows[e - 1], e
        return None

    def build(self, fmts, opt, with_case=True):
        rows = [row(l, opt) for l in fmts[0].split("\n") if l.strip()]
        ns = {e[1] for r in rows if isinstance(r, list) for e in r}
        self.keep |= {n for n in ns if any(m != n and m.lower() == n.lower() for m in ns)}
        ir, k = [], 0
        try:
            while k < len(rows):
                r = rows[k]
                if not isinstance(r, list):
                    raise Stop
                g = self.find(rows, k)
                if g:
                    ab, r, last, k = g
                    if len(r) == 1 and r[0][0] == "it" and len(r[0][1]) >= 2:
                        node = ["case", self.cnt(ab[0], ab[1]), []]
                        ir.append(node)
                        if CASE.search(r[0][1]) and with_case and len(fmts) > 1:
                            node[2], ok = self.build(fmts[1:2], opt, False)
                            if not ok:
                                raise Stop
                        if k < len(rows):
                            raise Stop
                    else:
                        ir.append(self.group(r, last, ab[0], ab[1]))
                    continue
                j = k + 1
                while j < len(rows) and rows[j] != "VDOTS":
                    j += 1
                ix = {e[1] for e in r if e[0] == "seq" or e[2]}
                if j < len(rows) and (j == k + 1 or any(isinstance(x, list) and any(e[1] in ix for e in x) for x in rows[k + 1 : j])):
                    raise Stop
                new = self.top(r)
                if ir and ir[-1][0] == "scs" and new[0][0] == "scs":
                    ir[-1][1] += new.pop(0)[1]
                ir += new
                k += 1
        except Stop:
            return ir, False
        return ir, True


def kind(t):
    if re.fullmatch(r"-?\d+", t):
        return "s" if (len(t.lstrip("-")) > 1 and t.lstrip("-")[0] == "0") or abs(int(t)) >= 2**63 else "i"
    if re.fullmatch(r"-?\d*\.\d+", t):
        return "f"
    return "s"


def sim(ir, toks, obs, exact=True):
    env = {}
    pos = 0

    def rd(name):
        nonlocal pos
        if pos >= len(toks):
            raise Stop
        t = toks[pos]
        pos += 1
        obs.setdefault(name, set()).add(kind(t))
        return int(t) if re.fullmatch(r"-?\d+", t) else t

    def ev(e):
        try:
            v = eval(e.replace("1LL", "1"), {"__builtins__": {}}, env)
        except Exception:
            raise Stop
        if not isinstance(v, int) or v < 0 or v > len(toks):
            raise Stop
        return v

    for node in ir:
        if node[0] == "scs":
            for name, _ in node[1]:
                env[name] = rd(name)
        elif node[0] == "arr":
            env[node[1]] = [rd(node[1]) for _ in range(ev(node[2]))]
        elif node[0] == "loop":
            n = ev(node[1])
            for b in node[2]:
                env[b[1]] = []
            for i in range(n):
                env["i"] = i
                for b in node[2]:
                    if b[0] == "el":
                        env[b[1]].append(rd(b[1]))
                    else:
                        env[b[1]].append([rd(b[1]) for _ in range(ev(b[2]))])
        else:
            n = ev(node[1])
            if node[2] and n > 0:
                rest, sub = toks[pos:], {}
                if not sim(node[2], rest, sub, n == 1):
                    raise Stop
                for a, b in sub.items():
                    obs.setdefault(a, set()).update(b)
            return True
    return pos == len(toks) or not exact


def emit(ir, ty, ind):
    out = []
    sp = " " * ind

    def T(name, forced=False):
        return "string" if forced else ty.get(name, "ll")

    def V(name, forced=False, d=1):
        t = T(name, forced)
        return "v" * d + {"ll": "ll", "string": "s", "ld": "ld"}[t]

    def decl(pairs):
        order, by = [], {}
        for t, s in pairs:
            if t not in by:
                order.append(t)
                by[t] = []
            by[t].append(s)
        for t in order:
            out.append(sp + t + " " + ", ".join(by[t]) + ";")

    k = 0
    while k < len(ir):
        node = ir[k]
        k += 1
        if node[0] == "scs":
            decl([(T(n, f), n) for n, f in node[1]])
            out.append(sp + "cin >> " + " >> ".join(n for n, _ in node[1]) + ";")
        elif node[0] == "arr":
            grp = [node]
            while k < len(ir) and ir[k][0] == "arr" and ir[k][2] == node[2]:
                grp.append(ir[k])
                k += 1
            decl([(V(g[1]), g[1] + "(" + g[2] + ")") for g in grp])
            for g in grp:
                out.append(sp + "vin(" + g[1] + ", " + g[2] + ");")
        elif node[0] == "loop":
            c, body = node[1], node[2]
            if all(b[0] == "el" for b in body):
                decl([(V(b[1], b[2]), b[1] + "(" + c + ")") for b in body])
                if len(body) == 1:
                    out.append(sp + "vin(" + body[0][1] + ", " + c + ");")
                elif len(body) == 2:
                    out.append(sp + "v2in(" + body[0][1] + ", " + body[1][1] + ", " + c + ");")
                else:
                    out.append(sp + "rep(i, " + c + ") cin >> " + " >> ".join(b[1] + "[i]" for b in body) + ";")
            elif len(body) == 1 and not body[0][3]:
                b = body[0]
                out.append(sp + V(b[1], d=2) + " " + b[1] + "(" + c + ", " + V(b[1]) + "(" + b[2] + "));")
                out.append(sp + "vvin(" + b[1] + ", " + c + ", " + b[2] + ");")
            else:
                ds = []
                for b in body:
                    if b[0] == "el":
                        ds.append((V(b[1], b[2]), b[1] + "(" + c + ")"))
                    elif b[3]:
                        ds.append((V(b[1], d=2), b[1] + "(" + c + ")"))
                    else:
                        ds.append((V(b[1], d=2), b[1] + "(" + c + ", " + V(b[1]) + "(" + b[2] + "))"))
                decl(ds)
                out.append(sp + "rep(i, " + c + ")")
                out.append(sp + "{")
                q = 0
                while q < len(body):
                    b = body[q]
                    if b[0] == "el":
                        e = q
                        while e < len(body) and body[e][0] == "el":
                            e += 1
                        out.append(sp + "    cin >> " + " >> ".join(x[1] + "[i]" for x in body[q:e]) + ";")
                        q = e
                        continue
                    if b[3]:
                        out.append(sp + "    " + b[1] + "[i].resize(" + b[2] + ");")
                    out.append(sp + "    rep(j, " + b[2] + ") cin >> " + b[1] + "[i][j];")
                    q += 1
                out.append(sp + "}")
        else:
            c = node[1]
            out.append(sp + ("while (" + c + "--)" if re.fullmatch(r"\w+", c) and not c.isdigit() else "rep(qi, " + c + ")"))
            out.append(sp + "{")
            out += emit(node[2], ty, ind + 4)
            out.append(sp + "}")
    return out


def names_of(ir):
    res = []
    for node in ir:
        if node[0] == "scs":
            res += [n for n, _ in node[1]]
        elif node[0] == "arr":
            res.append(node[1])
        elif node[0] == "loop":
            res += [b[1] for b in node[2]]
        else:
            res += names_of(node[2])
    return res


def generate(t):
    fmts, samples, strs = page(t)
    if not fmts:
        return None, ["このページに「入力」の欄が見つかりません。"]
    best = None
    soft = any(SA in f or SB in f for f in fmts)
    opts = [(a, b, glue) for a, b in ((1, 1), (0, 0), (0, 1), (1, 0)) for glue in (True, False)]
    for opt in opts if soft else opts[:2]:
        g = Gen()
        ir, done = g.build(fmts, opt)
        obs, ok = {}, bool(samples)
        for s in samples:
            try:
                if not sim(ir, s, obs, done):
                    ok = False
            except Stop:
                ok = False
        cand = (ok, done, ir, obs, g)
        if best is None or (cand[0], cand[1]) > (best[0], best[1]):
            best = cand
        if ok and done:
            break
    ok, done, ir, obs, g = best
    ty = {}
    back = {v: k for k, v in g.names.items()}
    for n in names_of(ir):
        ks = obs.get(n, set()) if ok else set()
        base = re.sub(r"_.*", "", back.get(n, n))
        if "s" in ks or (base in strs and ks):
            ty[n] = "string"
        elif "f" in ks:
            ty[n] = "ld"
        else:
            ty[n] = "ll"
    warn = []
    if not done:
        warn.append("入力の形を最後まで読み取れませんでした。読めたところまでを書いています。残りは手で足してください。")
    if not samples:
        warn.append("入力例が見つからないので、型はすべて ll にしています。")
    elif not ok:
        warn = ["ページの「入力」の欄が入力例と合わなかったので、何も書いていません。手で書いてください。"]
        ir = []
    if warn:
        warn.append("ページの「入力」の欄:")
        warn += ["    " + re.sub("[" + SA + SB + "]", "", l) for l in fmts[0].split("\n") if l.strip()]
    return emit(ir, ty, 4), warn


def clip_html():
    if os.name != "nt":
        return "", ""
    u, k = ctypes.windll.user32, ctypes.windll.kernel32
    u.GetClipboardData.restype = ctypes.c_void_p
    k.GlobalLock.restype = ctypes.c_void_p
    k.GlobalLock.argtypes = [ctypes.c_void_p]
    k.GlobalUnlock.argtypes = [ctypes.c_void_p]
    k.GlobalSize.restype = ctypes.c_size_t
    k.GlobalSize.argtypes = [ctypes.c_void_p]
    fmt = u.RegisterClipboardFormatW("HTML Format")
    for _ in range(10):
        if u.OpenClipboard(None):
            break
        time.sleep(0.03)
    else:
        return "", ""
    raw = b""
    try:
        h = u.GetClipboardData(fmt)
        if h:
            p = k.GlobalLock(h)
            if p:
                try:
                    raw = ctypes.string_at(p, k.GlobalSize(h))
                finally:
                    k.GlobalUnlock(h)
    finally:
        u.CloseClipboard()
    s = raw.split(b"\0")[0].decode("utf-8", "replace")
    m = re.search(r"^SourceURL:(\S+)", s, re.M)
    return (m.group(1) if m else ""), s


def get(url):
    req = urllib.request.Request(url, headers={"User-Agent": "Mozilla/5.0"})
    with urllib.request.urlopen(req, timeout=10) as r:
        return r.read().decode("utf-8", "replace")


def fetch(con, letter):
    base = "https://atcoder.jp/contests/" + con + "/tasks"
    try:
        return get(base + "/" + con + "_" + letter + "?lang=ja")
    except urllib.error.HTTPError as e:
        if e.code != 404:
            raise
    t = get(base + "?lang=ja")
    m = re.search(r'<a href="(/contests/' + con + r'/tasks/\w+)">\s*' + letter + r"\s*</a>", t, re.I)
    if not m:
        raise urllib.error.HTTPError(base, 404, "not found", None, None)
    return get("https://atcoder.jp" + m.group(1) + "?lang=ja")


def task_of(path):
    m = re.fullmatch(r"([a-z]+)_?(\d+)_([a-z0-9]+)", os.path.splitext(os.path.basename(path))[0].lower())
    if not m:
        return None
    letter = "h" if m.group(3) == "ex" else m.group(3)
    return m.group(1) + m.group(2), letter


def source(path):
    want = task_of(path) if path else None
    url, ch = clip_html()
    m = re.search(r"atcoder\.jp/contests/([^/]+)/tasks/([^/?#]+)", url)
    if m and (want is None or m.group(2).lower() == want[0] + "_" + want[1]):
        return ch, m.group(2) + "（コピーしてあったページ）"
    if want is None:
        raise SystemExit("どの問題か分かりません。ブラウザで問題ページを開いて Ctrl+A → Ctrl+C してから、もう一度実行してください。")
    try:
        return fetch(*want), want[0] + "_" + want[1] + "（atcoder.jp から取得）"
    except Exception:
        if m and m.group(1).lower() == want[0] and not re.fullmatch(want[0] + r"_\w+", m.group(2).lower()):
            return ch, m.group(2) + "（コピーしてあったページ）"
        raise SystemExit(
            want[0] + "_" + want[1] + " のページを取れませんでした（開催中のコンテストはログインが要るので取れません）。\n"
            "ブラウザでこの問題のページを開いて Ctrl+A → Ctrl+C してから、もう一度実行してください。"
        )


def to_clip(text):
    with tempfile.NamedTemporaryFile("w", suffix=".txt", delete=False, encoding="utf-8", newline="\n") as f:
        f.write(text)
    try:
        cmd = "Get-Content -Raw -Encoding UTF8 -LiteralPath '" + f.name.replace("'", "''") + "' | Set-Clipboard"
        return subprocess.run(["powershell", "-NoProfile", "-Command", cmd]).returncode == 0
    finally:
        os.unlink(f.name)


HOLE = re.compile(r"(?m)^    ll n;[ \t]*\r?\n    cin >> n;[ \t]*\r?\n")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("file", nargs="?")
    ap.add_argument("--html")
    ap.add_argument("--dry", action="store_true")
    a = ap.parse_args()
    for s in (sys.stdout, sys.stderr):
        s.reconfigure(errors="replace")

    if a.html:
        with open(a.html, encoding="utf-8", errors="replace") as f:
            t, frm = f.read(), a.html
    else:
        t, frm = source(a.file)
    code, warn = generate(t)
    if code is None:
        raise SystemExit(frm + ": " + warn[0])
    print(frm)
    print("\n".join(code))

    if a.file and not a.dry:
        with open(a.file, encoding="utf-8", newline="") as f:
            text = f.read()
        nl = "\r\n" if "\r\n" in text else "\n"
        if code and len(HOLE.findall(text)) == 1:
            text = HOLE.sub(lambda m: nl.join(code) + nl, text)
            with open(a.file, "w", encoding="utf-8", newline="") as f:
                f.write(text)
            print("→ " + os.path.basename(a.file) + " の「ll n; cin >> n;」と置き換えました。")
        elif code:
            warn.insert(0, "ファイルに「ll n; cin >> n;」の2行が見つからないので、書き込んでいません。")
            if to_clip("\n".join(code) + "\n"):
                warn.insert(1, "代わりにクリップボードへ入れました。入れたい所で Ctrl+V してください。")
    if warn:
        print()
        print("\n".join(warn))
        sys.exit(1)


if __name__ == "__main__":
    main()
