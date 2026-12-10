---
title: 必要な節だけ作るセグ木（動的セグメント木）
level: G
area: query
words: [動的セグメント木, 動的セグ木, dynamic segment tree, 必要な節だけ作る, 座標圧縮できない, 先読みできない, 値の範囲が 10^9, 前の答えで次の入力が決まる, 値を添字にしたセグ木, 強制オンライン, オンラインクエリ]
---

# 必要な節だけ作るセグ木（動的セグメント木）

添字が 10^9 まであるセグ木を、触った所の節だけ作って持つ。座標圧縮ができないときの代わり。

## 兆候

- 値を添字にしたセグ木（値ごとの個数や和、「x 未満の個数」）を使いたいが、値が 10^9 まである。
- 次の入力が前の答えで決まる（「x = (y + 前の答え) mod 10^9 + 1」など）ので、先に全部読めず、座標圧縮ができない。
- 先に全部読めるなら使わない。[座標圧縮](../src/misc/compress.md) して [SegTree](../src/ds/segtree.md) のほうが短くて速い。

## 考える手順

1. 載せるものを決める。和・最大などは segtree.h の `M_Sum`・`M_Max`、それ以外は [セグ木に載せるものを決める](seg_monoid.md) で struct を書く。
2. 添字の範囲 [0, LIM) を決める。`LIM` は添字の最大より大きい 2 のべき（10^9 までなら 2^30）。
3. 更新も質問も O(log LIM)。節は1回の更新で多くて log2(LIM) 個増える（Q = 3×10^5、LIM = 2^30 で 400 万個ほど。`M::S` が `ll` 3 つなら 200 MB 前後）。

## 雛形

`#include "ds/segtree.h"` を書いておく（`M_Sum` などを使うため。本体の `SegTree` は使わない）。

```cpp
using M = M_Sum;
const ll LIM = 1LL << 30;
vll lc(2), rc(2);
vector<M::S> d(2, M::e());
auto nw = [&](vll &ch, ll k)
{
    ll c = d.size();
    lc.pub(0), rc.pub(0), d.pub(M::e());
    ch[k] = c;
};
auto upd = [&](auto &&self, ll k, ll l, ll r, ll p, M::S x) -> void
{
    if (r - l == 1)
    {
        d[k] = x;
        return;
    }
    ll m = (l + r) / 2;
    if (p < m)
    {
        if (!lc[k])
            nw(lc, k);
        self(self, lc[k], l, m, p, x);
    }
    else
    {
        if (!rc[k])
            nw(rc, k);
        self(self, rc[k], m, r, p, x);
    }
    d[k] = M::op(d[lc[k]], d[rc[k]]);
};
auto qry = [&](auto &&self, ll k, ll l, ll r, ll ql, ll qr) -> M::S
{
    if (!k || qr <= l || r <= ql)
        return M::e();
    if (ql <= l && r <= qr)
        return d[k];
    ll m = (l + r) / 2;
    return M::op(self(self, lc[k], l, m, ql, qr), self(self, rc[k], m, r, ql, qr));
};
```

| 書くもの | 意味 | 計算量 |
|---|---|---|
| `upd(upd, 1, 0, LIM, p, x);` | 添字 p の値を x にする | O(log LIM) |
| `qry(qry, 1, 0, LIM, l, r)` | 区間 [l, r) をまとめた値 | O(log LIM) |
| `qry(qry, 1, 0, LIM, p, p + 1)` | 添字 p の今の値（まだ触っていなければ `M::e()`） | O(log LIM) |
| `d[1]` | 全体をまとめた値 | O(1) |

- 呼ぶときの `1, 0, LIM` は「根の番号と、根が受け持つ範囲」で、いつも同じ。変えるのは後ろの `p, x` と `l, r` だけ。
- 節 k の値が `d[k]`、左右の子の番号が `lc[k]`・`rc[k]`（0 ならまだ無い）。節 0 は「無い節」の代わりで、値は `M::e()` のまま。根は節 1。
- 載せるものを変えるには、1 行目の `M_Sum` を変える（`M_Max`、自分で書いた `M_Alt` など）。ほかの行はそのまま。
- 「x にする」ではなく「x を足す」にするには、`d[k] = x;` を `d[k] = M::op(d[k], x);` にする（`M_Sum` なら加算、`M_Max` なら大きいほうを残す）。
- 添字が負になるなら、呼ぶときの `0, LIM` を全部 `-LIM, LIM` にする。
- `nw` の中で `ch[k] = c;` を `pub` の後に書いているのは、`pub` で配列の場所が変わるため。`lc[k] = …` の右辺で節を足す書き方にしない。

## 例題

- [ABC403 G Odd Position Sum Query](https://atcoder.jp/contests/abc403/tasks/abc403_g)：値を足すたびに「小さい順で奇数番目の和」。[セグ木に載せるものを決める](seg_monoid.md) の `M_Alt` を写して 1 行目を `using M = M_Alt;` にする。値 x を足すときは、今の個数を `ll c = qry(qry, 1, 0, LIM, x, x + 1)[0] + 1;` で取り、`upd(upd, 1, 0, LIM, x, {c, x * ((c + 1) / 2), x * (c / 2)});`。答えは `d[1][1]`

## 関連

- 値を添字にして載せるものの決め方 → [セグ木に載せるものを決める](seg_monoid.md)
- 先に全部読めるとき → [座標圧縮](../src/misc/compress.md)、[クエリ先読み](offline_query.md)
