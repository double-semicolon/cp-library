---
title: 木の直径
status: 検証済み
level: E
words: [木, 最も遠い2頂点, 最長の道, 直径, 辺を1本足して閉路]
---

# 木の直径

木の中で一番遠い2頂点の距離と、その2頂点を結ぶ道を O(N) で求める。

コード: [diameter.h](diameter.h)

## 使う兆候

- 木で、一番長い道の長さ。
- 木の全部の頂点を回る最短の歩き方（最後に戻らなくてよいなら、一番長い道を1回だけ通る形にする）。

## 使い方

```cpp
#include "graph/diameter.h"

auto [len, path] = diameter(g);
```

- `g` は木。重み無しなら `vvll`、重み付きなら `vvpll`（{行き先, 重み}）。作り方は [根付き木](tree.md) と同じ。
- `len`：一番遠い2頂点の距離（重み無しなら辺の本数）。
- `path`：その2頂点を結ぶ道の頂点を、端から端まで並べたもの。両端は `path[0]` と `path.back()`。
- どの頂点から見ても、一番遠い頂点は `path[0]` か `path.back()` のどちらかになる。

## 例題

- [典型90 003 Longest Circular Road](https://atcoder.jp/contests/typical90/tasks/typical90_c)：`len + 1`
- [ABC361 E Tree and Hamilton Path 2](https://atcoder.jp/contests/abc361/tasks/abc361_e)：辺の重みの合計 × 2 − `len`

検証: [test/graph/tree_test.cpp](../../test/graph/tree_test.cpp)（全部の2頂点の組と突き合わせ）
