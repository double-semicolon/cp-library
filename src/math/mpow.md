---
title: 累乗の余り
status: 検証済み
level: C
words: [aのb乗を割った余り, 累乗, 繰り返し二乗法, 逆元, 割り算の余り]
---

# 累乗の余り

a の e 乗を mod で割った余りを O(log e) で求める。e が 10^18 でもよい。

コード: [mpow.h](mpow.h)

## 使い方

```cpp
#include "math/mpow.h"

ll x = mpow(a, e, mod);
```

- a は負でも、mod より大きくてもよい。e は 0 以上。mod は 10^9 + 7 程度まで（それより大きいと途中の掛け算があふれる）。
- 余りの世界で「b で割る」は、mod が素数なら `mpow(b, mod - 2, mod)` を掛けることに当たる。たとえば a ÷ b の余りは `a % mod * mpow(b, mod - 2, mod) % mod`。

検証: [test/math/comb_test.cpp](../../test/math/comb_test.cpp)（1回ずつ掛ける愚直と突き合わせ）
