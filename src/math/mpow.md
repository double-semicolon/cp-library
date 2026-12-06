---
title: 累乗の余り
status: 検証済み
level: C
words: [aのb乗を割った余り, 累乗, 繰り返し二乗法, 逆元, 割り算の余り, べき乗, 冪乗, modpow, 等比数列の和, 1 + a + a^2 + …, 有理数, 既約分数, 分数を余りで答える]
---

# 累乗の余り

a の e 乗を mod で割った余りを O(log e) で求める。e が 10^18 でもよい。

コード: [mpow.h](mpow.h)

## 使い方

```cpp
#include "math/mpow.h"

ll x = mpow(a, e, mod);
ll s = geom_sum(a, n, mod);
```

| 書き方 | 意味 | 計算量 |
|---|---|---|
| `mpow(a, e, mod)` | a の e 乗を mod で割った余り | O(log e) |
| `geom_sum(a, n, mod)` | 1 + a + a^2 + … + a^(n − 1)（n 個の和）を mod で割った余り。mod は素数でなくてよい | O(log n) |

- a は負でも、mod より大きくてもよい。e は 0 以上。mod は 10^9 + 7 程度まで（それより大きいと途中の掛け算があふれる）。
- 余りの世界で「b で割る」は、mod が素数なら `mpow(b, mod - 2, mod)` を掛けることに当たる。たとえば a ÷ b の余りは `a % mod * mpow(b, mod - 2, mod) % mod`。a が負になりうるなら、先に `(a % mod + mod) % mod` にする。mod が素数でないときは [拡張ユークリッド](extgcd.md) の `inv_mod`。

## 例題

- [ABC293 E Geometric Progression](https://atcoder.jp/contests/abc293/tasks/abc293_e)：`geom_sum(a, x, m)`
- [ABC178 C Ubiquity](https://atcoder.jp/contests/abc178/tasks/abc178_c)：全体から「0 が無い」「9 が無い」を引き、「どちらも無い」を足す。`mpow(10, n, P) - 2 * mpow(9, n, P) + mpow(8, n, P)`。引き算のあとは、P を足してから余りを取る

検証: [test/math/mpow_test.cpp](../../test/math/mpow_test.cpp)（1回ずつ掛けて足す愚直と突き合わせ）
