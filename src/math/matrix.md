---
title: 行列累乗
status: 検証済み
level: F
words: [Kが10の18乗, 同じ遷移をK回, 漸化式のK項目, 長さKの歩き方の数, 行列, フィボナッチ]
---

# 行列累乗

「同じ移り方を K 回くり返す」DP や漸化式を、K が 10^18 でも求める。状態が n 個のとき O(n^3 log K)。

コード: [matrix.h](matrix.h)

## 使う兆候

- DP の1回ぶんの移り方が毎回同じで、回数 K だけが大きい（10^9 や 10^18）。状態は 100 個程度まで。
- 「長さがちょうど K の歩き方は何通りか」。
- 漸化式（前のいくつかの項の足し算）の K 項目。

## 使い方

1回ぶんの移り方を表にする。`m[i][j]` に「状態 j から状態 i に移る通り数（係数）」を入れる。

```cpp
#include "math/matrix.h"

vvll m = {{1, 1}, {1, 0}};
vvll p = mat_pow(m, k, P);
```

- `m` は縦と横が同じ大きさ。中身は 0 以上 `P` 未満にしておく（大きい数は先に `% P` する）。
- `p` が「k 回ぶんをまとめた表」。`p[i][j]` は、状態 j から始めて k 回後に状態 i にいる通り数。
- 上の例はフィボナッチ数列で、状態は (今の項, 1つ前の項)。`p[1][0]` が k 項目（0 項目が 0、1 項目が 1）。

最初の状態が1つでないときは、最初の値を縦に並べて掛ける。

```cpp
vvll v = {{1}, {0}};
vvll res = mat_mul(p, v, P);
```

`res[i][0]` が、k 回後の状態 i の値。

## 例題

- [EDPC R Walk](https://atcoder.jp/contests/dp/tasks/dp_r)：辺の有無の表をそのまま `m` にして K 乗し、全部の要素を足す
- [ABC293 E Geometric Progression](https://atcoder.jp/contests/abc293/tasks/abc293_e)：`{{A, 1}, {0, 1}}` の X 乗の `[0][1]` が 1 + A + … + A^(X−1)。割る数が素数でなくても使える

検証: [test/math/matrix_test.cpp](../../test/math/matrix_test.cpp)（1回ずつ掛ける愚直と突き合わせ）
