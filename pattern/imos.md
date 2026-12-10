---
title: いもす法
level: C
area: seq
words: [区間に加算, 重なりの最大, 同時に, 期間, 何個の区間に含まれる, 2次元いもす, 円形の区間に足す, 2階差分, 等差数列を足す, 台形, 位置に比例して足す]
---

# いもす法

区間への加算を「両端に印を付けるだけ」にして、最後に累積和を取って全位置の値を得る。加算1回が O(1)。

## 兆候

- 区間に足す操作が全部終わってから、各位置の値や最大値を見る。
- 「同時に何人いるか」「最も重なっている所」。

## 考える手順

1. `[l, r)` に x を足す操作を、`d[l] += x`、`d[r] -= x` にする。
2. 全部終わったら累積和を取る。`d[i]` が位置 i の値になる。
3. 座標が大きいときは、両端だけを集めて [座標圧縮](../src/misc/compress.md) するか、[できごとを座標の順に並べて処理する](event_sort.md)。

## 雛形

```cpp
vll d(n + 1);
rep(i, m) d[l[i]] += x[i], d[r[i]] -= x[i];
rep(i, n) d[i + 1] += d[i];
```

## 例題

- [ABC183 D Water Heater](https://atcoder.jp/contests/abc183/tasks/abc183_d)
- [ABC035 C オセロ](https://atcoder.jp/contests/abc035/tasks/abc035_c)：裏返した回数の偶奇だけ見る
- [ABC188 D Snuke Prime](https://atcoder.jp/contests/abc188/tasks/abc188_d)：日付が 10^9 まで
- [典型90 028 Cluttered Paper](https://atcoder.jp/contests/typical90/tasks/typical90_ab)：2次元

## よくある変形

- 加算の途中で値を見る必要がある：[BIT](../src/ds/bit.md) に同じ差分を入れる。
- 座標が大きくて配列を作れない、または重なりの数ではなく最大・最小が要る：[できごとを座標の順に並べて処理する](event_sort.md)。
- 2次元：配列を (h + 1) × (w + 1) で作る。長方形 `[i1, i2) × [j1, j2)` に足すなら、`d[i1][j1] += x`、`d[i1][j2] -= x`、`d[i2][j1] -= x`、`d[i2][j2] += x`。最後に横方向、縦方向の順に累積和を取る。
- 円形：位置 l から時計回りに r の手前までに足すとき、l < r なら普通に `[l, r)`。l > r なら、`[l, n)` と `[0, r)` の2つに分けて足す（[ABC338 D Island Tour](https://atcoder.jp/contests/abc338/tasks/abc338_d)、[円形に並んだものは2周ぶん並べる](circular.md)）。
- 区間に、同じ数ではなく等差数列（位置に比例する量、一次式）を足す：差分を2階にして、印を 4 か所に付け、最後に累積和を2回取る。「増える → 一定 → 減る」の台形は、3つの等差数列に分けて足す。

`[l[i], r[i])` に、左端で `x[i]`、1つ右へ行くごとに `y[i]` ずつ増える数（位置 j に `x[i] + y[i] * (j - l[i])`）を足す。

```cpp
vll d(n + 2, 0);
rep(i, m)
{
    ll w = r[i] - l[i];
    d[l[i]] += x[i];
    d[l[i] + 1] += y[i] - x[i];
    d[r[i]] -= x[i] + y[i] * w;
    d[r[i] + 1] += x[i] + y[i] * (w - 1);
}
rep(t, 2) rep(i, n + 1) d[i + 1] += d[i];
```

- 配列の長さは n + 2。累積和を2回取ったあとの `d[j]` が位置 j の値。
- `y[i]` を 0 にすればふつうの区間加算、負にすれば右へ減っていく。
- 例：[ABC407 F Sums of Sliding Window Maximum](https://atcoder.jp/contests/abc407/tasks/abc407_f)。長さ k ごとの答えに台形を足す。台形の作り方は[左右で最初に自分より小さい要素](monotone_stack.md)の2つ目の雛形。

## 落とし穴

- 問題文が両端を含む `l r`（1始まり）で与えるとき、引く位置は r の次。0始まりに直すと `d[l - 1] += x`、`d[r] -= x`。
