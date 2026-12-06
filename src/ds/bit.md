---
title: BIT
status: 検証済み
level: D
words: [1点加算, 区間の和, 転倒数, k番目, フェニック木, Fenwick Tree, Binary Indexed Tree, 一点加算, 区間和, k 番目に小さい値]
---

# BIT

1点に足す、区間の和を取る、を O(log N) で。和しか扱えない代わりに短い。

コード: [bit.h](bit.h)

## 使う兆候

- 1点への加算と、区間の和。
- 値の大小で数える（→ [値を添字にする](../../pattern/value_index.md)）。
- 区間に加算して、1点の値を見る（下の2つ目の使い方）。

## 使えないとき

- 最小・最大 → [SegTree](segtree.md)
- 区間に加算して区間の和 → [LazySegTree](lazy_segtree.md) の `L_AddSum`

## 使い方1：1点に足して、区間の和を取る

最初に1回書く。

```cpp
#include "ds/bit.h"

BIT bit(n);
rep(i, n) bit.add(i, a[i]);
```

- `BIT bit(n)` は長さ n で、全部 0 から始まる。
- 元の列 a があるときは、2行目のように1つずつ足して入れる。

クエリごとに、必要なものを呼ぶ。

```cpp
bit.add(p, x);
ll s = bit.prod(l, r);
```

- `bit.add(p, x)`：a[p] に x を足す。
- `bit.prod(l, r)`：a[l] から a[r - 1] までの和。
- 問題文の「i 番目」（1始まり）は `bit.add(i - 1, x)`、「l 番目から r 番目まで」は `bit.prod(l - 1, r)`。

## 使い方2：区間に足して、1点の値を見る

BIT には「後から足した分」だけを入れる。元の値は a に持ったままにする。

最初に1回書く。長さは n + 1 にする。

```cpp
BIT bit(n + 1);
```

クエリごとに、必要なものを呼ぶ。

```cpp
bit.add(l, x);
bit.add(r, -x);
ll v = a[p] + bit.pre(p + 1);
```

- 上の2行で、a[l] から a[r - 1] までの全部に x を足したことになる。2行でひと組。
- `bit.pre(p + 1)` は、位置 p に今までに足された合計。今の値は元の値と合わせて `a[p] + bit.pre(p + 1)`。
- 長さを n + 1 にするのは、r が n のときも `bit.add(r, -x)` と書けるようにするため。
- 問題文が「l 番目から r 番目まで」（1始まり）に足す形なら、`bit.add(l - 1, x); bit.add(r, -x);`。p 番目の値は `a[p - 1] + bit.pre(p)`。

## ほかの呼び方

| 呼び方 | 意味 | 計算量 |
|---|---|---|
| `bit.pre(r)` | 先頭 r 個（a[0] から a[r - 1] まで）の和 | O(log N) |
| `bit.get(p)` | a[p]。代入したいときは `bit.add(p, x - bit.get(p))` | O(log N) |
| `bit.lower_bound(w)` | 先頭から足していって、和が初めて w 以上になる位置。届かなければ n。全要素が 0 以上のときだけ使える | O(log N) |

- 個数を入れた BIT なら、小さいほうから k 番目（1 始まり）の値が `bit.lower_bound(k)`。大きいほうから k 番目は `bit.lower_bound(全体の個数 - k + 1)`。

`add` と `prod` も O(log N)。

## 例題

- [ACL Practice B Fenwick Tree](https://atcoder.jp/contests/practice2/tasks/practice2_b)：使い方1 そのまま
- [ABC340 E Mancala 2](https://atcoder.jp/contests/abc340/tasks/abc340_e)：使い方2。箱 b の今の個数 x を1点の値として読み、箱 b を 0 に戻す。全部の箱に x ÷ N、残り x % N 個は b + 1 から円形に（端をまたぐなら2つの区間に分けて）1 ずつ足す

検証: [test/ds/bit_test.cpp](../../test/ds/bit_test.cpp)（愚直と突き合わせ）
