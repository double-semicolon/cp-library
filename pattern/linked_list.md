---
title: 列の途中に入れる・途中から消す
level: E
area: query
words: [x の直後に y を挿入, x を削除, 列の途中, 連結リスト, 前と次, つなぎ替える, 双方向リスト, 直前に挿入, L なら左に R なら右に入れる]
---

# 列の途中に入れる・途中から消す

`vector` の途中への挿入や削除は、1回で O(N) かかる。要素ごとに「前の要素」と「次の要素」を覚えておけば、つなぎ替えるだけで済む。

## 兆候

- 「x の直後に y を入れる」「x を取り除く」をくり返し、最後に列を出力する。
- 場所の指定が「何番目」ではなく「値 x の所」になっている。値は全部違う。

## 考える手順

1. `nx[x]`（x の次の値）と `pv[x]`（x の前の値）を持つ。
2. 列の前と後ろに、目印の値（番兵）を1つずつ置く。端での場合分けが要らなくなる。
3. 入れるときも消すときも、「a の次は b」というつなぎを付け直すだけ。

## 雛形

値は 0 以上で、全部違う。`H` が先頭の前の目印、`T` が末尾の後ろの目印。

```cpp
const ll H = -1, T = -2;
map<ll, ll> nx, pv;
auto link = [&](ll x, ll y)
{
    nx[x] = y;
    pv[y] = x;
};
link(H, T);
auto ins = [&](ll x, ll y)
{
    ll z = nx[x];
    link(x, y);
    link(y, z);
};
auto del = [&](ll x)
{
    link(pv[x], nx[x]);
};
```

- `ins(x, y)`：x の直後に y を入れる。先頭に入れるなら `ins(H, y)`。
- x の直前に y を入れるなら `ins(pv[x], y)`。
- `del(x)`：x を取り除く。
- 最初の列 a を作るときは、`ll last = H; for (ll x : a) { ins(last, x); last = x; }`
- 今の列を前から順に見るときは、`for (ll x = nx[H]; x != T; x = nx[x])`
- 値が 0 以上 M 未満と小さいときは、`map` の代わりに大きさ M + 2 の `vll` を使い、`H` を M、`T` を M + 1 にすると速い。
- 同じ値が何度も出てくるなら、値ではなく「何番目に入れた要素か」を番号にして、値は別の配列に持つ。

## 例題

- [ABC344 E Insert or Erase](https://atcoder.jp/contests/abc344/tasks/abc344_e)：雛形そのまま
- [ABC237 D LR insertion](https://atcoder.jp/contests/abc237/tasks/abc237_d)：i を、i − 1 の直前（L）か直後（R）に入れる
- [ABC225 D Play Train](https://atcoder.jp/contests/abc225/tasks/abc225_d)：目印は使わず、前や次が無いことを -1 で表す。つなぐ・切る・先頭まで戻ってから順に出力
