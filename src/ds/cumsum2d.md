---
title: 2次元累積和
status: 検証済み
level: D
words: [長方形の和, グリッドの区間和, 長方形内の個数, 二次元累積和, 正方形の中の和, 矩形の和, 長方形の中の個数]
---

# 2次元累積和

更新が無いグリッドで、長方形の中の和を O(1) で答える。前計算は O(HW)。

コード: [cumsum2d.h](cumsum2d.h)

## 使う兆候

- グリッドが書き換わらず、長方形の中の和や個数を何度も聞かれる。

## 使い方

```cpp
#include "ds/cumsum2d.h"

CumSum2D cs(a);
ll s = cs.prod(i1, j1, i2, j2);
```

- `a` は `vvll`。文字のグリッドなら、数えたいマスを 1、それ以外を 0 にした `vvll` を作って渡す。
- `prod(i1, j1, i2, j2)` は、行 `[i1, i2)`、列 `[j1, j2)` の和。
- 問題文が左上 (r1, c1)、右下 (r2, c2) を1始まり・両端を含む形で与えるなら、`cs.prod(r1 - 1, c1 - 1, r2, c2)`。

検証: [test/ds/cumsum2d_test.cpp](../../test/ds/cumsum2d_test.cpp)（愚直と突き合わせ）
