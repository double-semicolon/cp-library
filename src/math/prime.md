---
title: 素数まわり
status: 検証済み
level: C
words: [素数, 素因数分解, 約数, 約数の個数, 割り切れる, エラトステネスのふるい]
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
```

| 書き方 | 返るもの | n の目安 | 計算量 |
|---|---|---|---|
| `is_prime(n)` | n が素数か | 10^12 程度まで | O(√n) |
| `factorize(n)` | {素数, その個数} を素数の小さい順に。360 なら {2, 3}, {3, 2}, {5, 1} | 10^12 程度まで | O(√n) |
| `divisors(n)` | n の約数を小さい順に全部 | 10^12 程度まで | O(√n) |
| `primes(n)` | n 以下の素数を小さい順に全部 | 10^7 程度まで | ほぼ O(n) |

- 約数の個数は、`factorize` の結果の (個数 + 1) を全部掛けたもの。
- たくさんの数（10^5 個以上）をそれぞれ素因数分解するときは、1個ずつ `factorize` を呼ぶと間に合わないことがある。

検証: [test/math/prime_test.cpp](../../test/math/prime_test.cpp)（3000 以下の全部を愚直と突き合わせ）
