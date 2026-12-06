---
title: 倍数をまとめて回す
level: E
area: math
words: [gcdの総和, gcdがちょうどd, 倍数, 約数の個数の総和, 値が10の6乗以下, 互いに素な組, 調和級数, 最大公約数, 公約数, 割り切る, A_i が A_j の倍数, ふるい, 約数を全部, 約数包除]
---

# 倍数をまとめて回す

値 d ごとに、d の倍数 d、2d、3d、… を全部回す。値の上限を M とすると、回す回数は全部合わせても M log M 程度で済む。

## 兆候

- 値が 10^6 程度までで、倍数・約数・gcd についての個数や合計を求める。
- 「gcd がちょうど d になる組の個数」「A_i の倍数（約数）が列の中にあるか」「1 から N までの約数の個数の合計」。
- 「N ÷ i の切り捨て」を i について足すだけで、N が 10^9 以上あるなら [割り算の商が同じ範囲をまとめる](floor_block.md)。

## 考える手順

1. 値ごとの個数 `cnt[x]` を作る。
2. 各 d について、d の倍数を全部回して集計する。2重ループに見えるが、回数は M/1 + M/2 + … + M/M で、M log M 程度。
3. 「gcd がちょうど d」は直接は数えにくい。「2つとも d の倍数」（gcd が d の倍数）なら簡単に数えられるので、そこから 2d、3d、… のぶんを引く。d の大きいほうから決めていく。

## 雛形

列 a の値は 1 以上 M 以下。`mul[d]` が「d の倍数である要素の個数」。

```cpp
vll cnt(M + 1, 0), mul(M + 1, 0);
for (ll x : a) cnt[x]++;
rep(d, 1, M + 1)
    for (ll k = d; k <= M; k += d)
        mul[d] += cnt[k];
```

続けて、`f[d]` が「gcd がちょうど d になる2個の組の個数」。

```cpp
vll f(M + 1, 0);
for (ll d = M; d >= 1; d--)
{
    f[d] = mul[d] * (mul[d] - 1) / 2;
    for (ll k = 2 * d; k <= M; k += d)
        f[d] -= f[k];
}
```

- `mul[d] * (mul[d] - 1) / 2` が「2つとも d の倍数である組の個数」。ここを問題に合わせる。
- 互いに素な組の個数は `f[1]`。
- M 以下の全部の数について約数の一覧が要るときは、`vvll dv(M + 1); rep(d, 1, M + 1) for (ll k = d; k <= M; k += d) dv[k].pub(d);`。1つの数の約数だけなら [素数まわり](../src/math/prime.md) の `divisors`。

## 例題

- [ABC162 E Sum of gcd of Tuples (Hard)](https://atcoder.jp/contests/abc162/tasks/abc162_e)：「N 個とも d の倍数」の個数は (K を d で割った商) の N 乗。2つ目の雛形の1行目をこれに変える。余りで計算するので、引き算は `f[d] = (f[d] - f[k] + P) % P` にする
- [ABC172 D Sum of Divisors](https://atcoder.jp/contests/abc172/tasks/abc172_d)：d の倍数を回して、その数の約数の個数に 1 ずつ足す
- [ABC170 D Not Divisible](https://atcoder.jp/contests/abc170/tasks/abc170_d)：値の種類ごとに1回だけ、2x、3x、… に印を付ける。印が付いておらず、同じ値がほかに無い（`cnt[x]` が 1）要素を数える
