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
- 1始まりのまま (h + 1) × (w + 1) の表を渡したときは `cs.prod(r1, c1, r2 + 1, c2 + 1)`。
- 範囲がグリッドからはみ出すと、配列の外を読む。(i, j) から上下左右 d マス以内の正方形なら、`cs.prod(max(0LL, i - d), max(0LL, j - d), min(h, i + d + 1), min(w, j + d + 1))` のように切り詰める。

## 例題

- [ABC203 D Pond](https://atcoder.jp/contests/abc203/tasks/abc203_d)：[答えで二分探索](../../pattern/answer_bsearch.md)。x より大きいマスを 1 にした表を作り、K × K の和が K × K ÷ 2（切り捨て）以下の正方形があれば、中央値は x 以下
- [典型90 081 Friendly Group](https://atcoder.jp/contests/typical90/tasks/typical90_cc)：(身長, 体重) のマスに人数を置き、一辺 K + 1 の正方形の和の最大

検証: [test/ds/cumsum2d_test.cpp](../../test/ds/cumsum2d_test.cpp)（愚直と突き合わせ）
