---
title: 割り算の切り捨て・切り上げ
status: 検証済み
level: C
words: [切り捨て, 切り上げ, 小数点以下, 負の数の割り算, floor, ceil, 切り下げ, 負の余り, 床関数, 天井関数, floor_div, ceil_div]
---

# 割り算の切り捨て・切り上げ

整数どうしの割り算を、負の数が混ざっていても、小さいほうへ（切り捨て）・大きいほうへ（切り上げ）正しく丸める。

コード: [divs.h](divs.h)

## 使う兆候

- 「X ÷ 10 の小数点以下を切り捨てた値」で、X が負になりうる。C++ の `/` は 0 に近いほうへ丸めるので、`-7 / 2` は -3 になり、切り捨ての -4 にならない（[ABC239 B Integer Division](https://atcoder.jp/contests/abc239/tasks/abc239_b)）。
- 切り上げを `(a + b - 1) / b` と書いているが、a が負になりうる。
- `double` で割って `floor` や `ceil` を使うと、10^18 近い数で誤差が出る。

## 使い方

```cpp
#include "math/divs.h"

ll x = floor_div(a, b);
ll y = ceil_div(a, b);
```

- `floor_div(a, b)`：a ÷ b 以下の最大の整数（切り捨て）。`floor_div(-7, 2)` は -4。
- `ceil_div(a, b)`：a ÷ b 以上の最小の整数（切り上げ）。`ceil_div(7, 2)` は 4、`ceil_div(-7, 2)` は -3。
- a も b も、正でも負でもよい。b は 0 以外。
- どちらも O(1)。

検証: [test/math/divs_test.cpp](../../test/math/divs_test.cpp)（小さい範囲の全部の組を確認）
