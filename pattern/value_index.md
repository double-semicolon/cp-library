---
title: 値を添字にする
level: E
area: query
words: [転倒数, 自分より大きい, 自分より小さい, k番目に小さい, 順位, 隣接スワップの最小回数, BIT, 座標圧縮, バブルソートの交換回数, 2つの条件を満たす組, 操作のたびに転倒数, k を足して M で割った余りの転倒数, 先頭を末尾に移すたびに転倒数, 左にある自分より小さい個数, 集合としてありえるものの個数]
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

- [ABC190 F Shift and Inversions](https://atcoder.jp/contests/abc190/tasks/abc190_f)：0 〜 N − 1 の順列の先頭を末尾へ回すたびに転倒数。最初だけ1つ目の雛形で数え、あとは `inv += (n - 1 - v) - v`（よくある変形）
- [ABC396 F Rotated Inversions](https://atcoder.jp/contests/abc396/tasks/abc396_f)：全部に k を足して M で割った余りにした列の転倒数を、k = 0, …, M − 1 で。よくある変形の雛形そのまま
- [ABC436 F Starry Landscape Photo](https://atcoder.jp/contests/abc436/tasks/abc436_f)：区間 [l, r] と b を選び、明るさが b 番目以内の星だけが写る。写る集合の種類数。集合の中で一番暗い星（B が最大）を代表にして、よくある変形の最後の雛形で `(lw[i] + 1) * (rw[i] + 1)` の合計（a は B、m = N + 1）
- [ABC261 F Sorting Color Balls](https://atcoder.jp/contests/abc261/tasks/abc261_f)：転倒数を2種類数えて引く
- [ABC221 E LEQ](https://atcoder.jp/contests/abc221/tasks/abc221_e)：個数の代わりに重みを足す
- [ABC351 F Double Sum](https://atcoder.jp/contests/abc351/tasks/abc351_f)：個数と和の BIT を2本
- [ABC231 F Jealous Two](https://atcoder.jp/contests/abc231/tasks/abc231_f)：条件が2つの形そのまま
- [ARC033 C データ構造](https://atcoder.jp/contests/arc033/tasks/arc033_3)：k 番目

## よくある変形

- k 番目に小さい値：`bit.lower_bound(k)`（k は 1 始まり）。
- 列を少しずつ変えながら、そのたびに転倒数を答える（「全ての k について転倒数を求めよ」）：毎回は数え直さない。最初だけ1つ目の雛形で数え、あとは、変わった要素が入っている組のぶんだけ足し引きする。
  - 先頭の値 v を末尾へ回す：v より小さい要素の個数だけ減り、v より大きい要素の個数だけ増える。0 〜 n − 1 の順列なら `inv += (n - 1 - v) - v`。
  - 全部に 1 を足して m で割った余りにする：大小が変わるのは、m − 1 から 0 になる要素（一番大きかったものが一番小さくなる）が入っている組だけ。その要素の位置 p ごとに、p より前にある「値が違う要素」の個数だけ増え、p より後ろにある「値が違う要素」の個数だけ減る。値ごとの位置の一覧を作っておけば、全部の k を合わせて O(N + M)。

`res[k]` は、全部に k を足して m で割った余りにした列の転倒数。`inv` は1つ目の雛形で出した、元の列の転倒数。

```cpp
vvll ps(m);
rep(i, n) ps[a[i]].pub(i);
vll res(m);
res[0] = inv;
rep(k, 1, m)
{
    res[k] = res[k - 1];
    vll& v = ps[m - k];
    ll c = v.size();
    rep(t, c) res[k] += (v[t] - t) - (n - 1 - v[t] - (c - 1 - t));
}
```

- k − 1 から k になるときに 0 になるのは、元の値が m − k の要素。`v[t] - t` が、その要素より前にある値が違う要素の個数。

各 i について、左にある `a[i]` より小さい要素の個数 `lw[i]` と、右にある個数 `rw[i]`。値は 0 以上 m 未満（1 〜 N の順列をそのまま入れるなら m = N + 1）。

```cpp
vll lw(n), rw(n);
BIT bl(m), br(m);
rep(i, n)
{
    lw[i] = bl.prod(0, a[i]);
    bl.add(a[i], 1);
}
for (ll i = n - 1; i >= 0; i--)
{
    rw[i] = br.prod(0, a[i]);
    br.add(a[i], 1);
}
```

- 「より大きい」個数なら `prod(a[i] + 1, m)`、「以下」なら `prod(0, a[i] + 1)` に変える。
- 「区間を選び、その中の x 以下のものだけを残してできる集合は何通りか」のように、選び方が違っても同じ集合になるものを1通りと数えるときは、集合の中で一番大きい要素 i を代表に決める（値が全部違うとき）。i を決めると、集合は「i より小さい要素を、左へ何個・右へ何個まで入れるか」で決まるので `(lw[i] + 1) * (rw[i] + 1)` 通り。これを全部の i で足す。

## 落とし穴

- 片方でソートして数えるとき、ソートのキーが同じものどうしも条件を満たすなら、同じキーのものを全部 BIT に足してから、まとめて数える。1個ずつ「数える→足す」をすると、同じキーの後ろ側が数えられない（[ABC231 F](https://atcoder.jp/contests/abc231/tasks/abc231_f)）。
