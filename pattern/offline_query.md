---
title: クエリ先読み
level: F
area: query
words: [区間内の種類数, 区間内のx以下の個数, クエリを並べ替える, オフライン, 右端で並べる, 区間内の x 以下の個数]
---

# クエリ先読み

入力を全部読んでから、答えやすい順にクエリを並べ替えて処理する。

## 兆候

- 区間クエリだが、左半分の答えと右半分の答えから全体の答えを作れない（種類数など）。
- 列を書き換える操作が無い。前の答えを使って次の問いが決まる形でもない。
- 「区間内で x 以下の個数」のように、しきい値がクエリごとに違う。

右端で並べても、しきい値で並べても持てない量（区間の中の値ごとの個数から決まる、同じ値の組の数や並べ替え方の数など）は、[区間の両端を1つずつ動かして答える（Mo）](mo.md)。

## 考える手順

右端で並べる形。

1. クエリを右端 r ごとにまとめる（元の番号を持たせる）。
2. 位置を左から1つずつ [BIT](../src/ds/bit.md) に足していき、r まで足した時点で、右端が r のクエリに答える。
3. 「右端が今の位置のとき、`[l, r)` の和が答えになる」ように、足すものを決める。種類数なら「各値について、今までで一番右の出現位置だけに 1」。

しきい値で並べる形。

1. クエリをしきい値の小さい順に、要素も値の小さい順に並べる。
2. しきい値以下の要素を、その位置に 1 として足してから、そのクエリの区間の和を取る。

## 雛形

区間内の種類数。値は 0 以上 c 未満、クエリは `[l[i], r[i])`。

```cpp
vvpll qs(n + 1);
rep(i, q) qs[r[i]].pub({l[i], i});
BIT bit(n);
vll last(c, -1), ans(q);
rep(i, n)
{
    if (last[a[i]] != -1)
        bit.add(last[a[i]], -1);
    last[a[i]] = i;
    bit.add(i, 1);
    for (auto [lq, id] : qs[i + 1])
        ans[id] = bit.prod(lq, i + 1);
}
```

しきい値で並べる形。`[l[i], r[i])` の中にある、`x[i]` 以下の要素の個数。

```cpp
vll qi(q), ai(n);
iota(all(qi), 0);
iota(all(ai), 0);
sort(all(qi), [&](ll i, ll j) { return x[i] < x[j]; });
sort(all(ai), [&](ll i, ll j) { return a[i] < a[j]; });
BIT bit(n);
vll ans(q);
ll j = 0;
for (ll i : qi)
{
    while (j < n && a[ai[j]] <= x[i])
        bit.add(ai[j++], 1);
    ans[i] = bit.prod(l[i], r[i]);
}
```

どちらの形も O((N + Q) log N)。

## 例題

- [ABC174 F Range Set Query](https://atcoder.jp/contests/abc174/tasks/abc174_f)：雛形そのまま
- [ABC040 D 道路の老朽化対策について](https://atcoder.jp/contests/abc040/tasks/abc040_d)：しきい値で並べる形。足す先は BIT ではなく [Union-Find](../src/graph/uf.md)。道路を新しい順に、質問も年の大きい順に並べ、質問の年より新しい道路をつないでから `size` を答える
