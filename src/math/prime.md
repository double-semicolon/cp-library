---
title: 素数まわり
status: 検証済み
level: C
words: [素数, 素因数分解, 約数, 約数の個数, 割り切れる, エラトステネスのふるい, 素数判定, 約数列挙, 最小素因数, 篩, 積が平方数, 平方数で割る]
---

# 素数まわり

素数かどうかの判定、素因数分解、約数の一覧、n 以下の素数の一覧。

コード: [prime.h](prime.h)

## 使い方

```cpp
#include "math/prime.h"

bool f = is_prime(n);
vpll fs = factorize(n);
vll ds = divisors(n);
vll ps = primes(n);
vll mf = min_factor(m);
vpll gs = factorize(x, mf);
```

| 書き方 | 返るもの | n の目安 | 計算量 |
|---|---|---|---|
| `is_prime(n)` | n が素数か | 10^12 程度まで | O(√n) |
| `factorize(n)` | {素数, その個数} を素数の小さい順に。360 なら {2, 3}, {3, 2}, {5, 1} | 10^12 程度まで | O(√n) |
| `divisors(n)` | n の約数を小さい順に全部 | 10^12 程度まで | O(√n) |
| `primes(n)` | n 以下の素数を小さい順に全部 | 10^7 程度まで | ほぼ O(n) |
| `min_factor(m)` | 大きさ m + 1 の表。`mf[x]` は x を割り切る最小の素数（x が 0 と 1 のときは 0） | 10^7 程度まで | ほぼ O(m) |
| `factorize(x, mf)` | `factorize(x)` と同じもの。x は 1 以上 m 以下 | | O(log x) |

- 約数の個数は、`factorize` の結果の (個数 + 1) を全部掛けたもの。
- たくさんの数（10^5 個以上）をそれぞれ素因数分解するときは、1個ずつ `factorize(n)` を呼ぶと間に合わないことがある。値が 10^7 以下なら、最初に1回だけ `min_factor` で表を作り、`factorize(x, mf)` を使う。
- `mf[x] == x` なら x は素数。
- `divisors(n)` を1つの数にだけ呼ぶなら、表の「10^12 程度」より大きくてもよい。n が 4 × 10^14 でも、ループは √n = 2 × 10^7 回で間に合う。
- たくさんの数（値は 10^6 以下）それぞれの約数の一覧が要るときは、`divisors` を1個ずつ呼ぶと間に合わない。全部の数のぶんを一度に作る（[倍数をまとめて回す](../../pattern/harmonic.md)）。
- 2つの数の積が平方数になるのは、「`factorize` で個数が奇数の素数だけを掛け直した値」が同じときだけ。0 は何と掛けても平方数（0）になるので、別に数える（[ABC342 D Square Pair](https://atcoder.jp/contests/abc342/tasks/abc342_d)）。

## 例題

- [ABC250 D 250-like Number](https://atcoder.jp/contests/abc250/tasks/abc250_d)：`primes(1000000)` を作り、q ごとに「N ÷ q^3 以下で、q より小さい素数」の個数を `upper_bound` で数える
- [ABC284 D Happy New Year 2023](https://atcoder.jp/contests/abc284/tasks/abc284_d)：N が 9 × 10^18 なので `factorize` は間に合わない。p と q の小さいほうは、3 乗が N 以下なので 2.1 × 10^6 以下。2 から順に割ってみて、割り切れた x について、N ÷ x がもう一度 x で割り切れれば p = x、そうでなければ q = x で、p は N ÷ x の平方根

検証: [test/math/prime_test.cpp](../../test/math/prime_test.cpp)（3000 以下の全部を愚直と突き合わせ。最小の素因数の表は 20000 以下の全部）
