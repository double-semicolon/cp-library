---
title: 値を添字にする
level: E
area: query
words: [転倒数, 自分より大きい, 自分より小さい, k番目に小さい, 順位, 隣接スワップの最小回数, BIT, 座標圧縮, バブルソートの交換回数, 2つの条件を満たす組]
---

# 値を添字にする

列を前から順に見ながら、「値 v が今までに何個出たか」を [BIT](../src/ds/bit.md) の v 番目に入れていく。すると「今までに出た x 以下の個数」が区間の和で取れる。

## 兆候

- i < j かつ A_i > A_j となる組の個数（転倒数）。
- 隣り合う2つの入れ替えで並べ替える最小回数（これも転倒数）。
- 条件が2つある組の個数（A_i ≤ A_j かつ B_i ≥ B_j など）。片方でソートし、もう片方を添字にする。
- 数の集合に追加・削除しながら、k 番目に小さい値を答える。

## 考える手順

1. 値が大きければ[座標圧縮](../src/misc/compress.md)する。
2. 前から順に、「今までの分を数える」→「自分を足す」の順で処理する。
3. 個数ではなく重みを足してもよい（値そのもの、2 のべき乗など）。

## 雛形

転倒数。値は 0 以上 m 未満。

```cpp
BIT bit(m);
ll inv = 0;
rep(i, n)
{
    inv += bit.prod(a[i] + 1, m);
    bit.add(a[i], 1);
}
```

条件が2つの形。`a[i]` が `a[j]` 以上、かつ `b[i]` が `b[j]` 以下になる (i, j) の個数。i と j が同じものも、順番だけ違うものも数える。b は 0 以上 m 未満。

```cpp
vll id(n);
iota(all(id), 0);
sort(all(id), [&](ll i, ll j) { return a[i] < a[j]; });
BIT bit(m);
ll res = 0;
for (ll i = 0; i < n;)
{
    ll j = i;
    while (j < n && a[id[j]] == a[id[i]])
        j++;
    rep(k, i, j) bit.add(b[id[k]], 1);
    rep(k, i, j) res += bit.prod(b[id[k]], m);
    i = j;
}
```

- a の小さい順に見る。a が同じものは、全部を BIT に足してから、まとめて数える（下の落とし穴）。

## 例題

- [ABC190 F Shift and Inversions](https://atcoder.jp/contests/abc190/tasks/abc190_f)：転倒数
- [ABC261 F Sorting Color Balls](https://atcoder.jp/contests/abc261/tasks/abc261_f)：転倒数を2種類数えて引く
- [ABC221 E LEQ](https://atcoder.jp/contests/abc221/tasks/abc221_e)：個数の代わりに重みを足す
- [ABC351 F Double Sum](https://atcoder.jp/contests/abc351/tasks/abc351_f)：個数と和の BIT を2本
- [ABC231 F Jealous Two](https://atcoder.jp/contests/abc231/tasks/abc231_f)：条件が2つの形そのまま
- [ARC033 C データ構造](https://atcoder.jp/contests/arc033/tasks/arc033_3)：k 番目

## よくある変形

- k 番目に小さい値：`bit.lower_bound(k)`（k は 1 始まり）。

## 落とし穴

- 片方でソートして数えるとき、ソートのキーが同じものどうしも条件を満たすなら、同じキーのものを全部 BIT に足してから、まとめて数える。1個ずつ「数える→足す」をすると、同じキーの後ろ側が数えられない（[ABC231 F](https://atcoder.jp/contests/abc231/tasks/abc231_f)）。
