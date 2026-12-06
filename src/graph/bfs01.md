---
title: 01-BFS
status: 検証済み
level: E
words: [コストが0か1, 壁を壊す回数, 向きを変える回数, ワープの回数, 01BFS, 0-1 BFS, deque, コストが 0 か 1]
---

# 01-BFS

辺の重みが 0 か 1 だけのグラフで、始点から各頂点までの最短距離を O(N + M) で求める。

コード: [bfs01.h](bfs01.h)

## 使う兆候

- 移動に「ただでできるもの」と「1回と数えるもの」の2種類がある。壁を壊す回数、向きを変える回数、特別な移動を使う回数を最小にする。

## 使えないとき

- マス目 → [グリッドの BFS](../../pattern/grid_bfs.md) の「コストが 0 と 1 のとき」（グラフを作ると辺が多すぎる）
- 重みが 0 と 1 以外 → [ダイクストラ法](dijkstra.md)

## 使い方

`g[a]` に {行き先, 重み} を入れる。重みは 0 か 1。

```cpp
#include "graph/bfs01.h"

vvpll g(n);
g[a].pub({b, w});

vll d = bfs01(g, s);
```

- `d[v]`：s から v までの重みの合計の最小。行けない頂点は INF（-1 ではない）。
- `g[a].pub({b, w});` が、a から b へ重み w（0 か 1）の辺。両方向に通れるなら `g[b].pub({a, w});` も書く。

## 例題

- [ABC277 E Crystal Switches](https://atcoder.jp/contests/abc277/tasks/abc277_e)：頂点 v と v + n の2層にする。a = 1 の辺は層 0 に、a = 0 の辺は層 n に、重み 1 で張る。スイッチのある頂点 s は、s と s + n を重み 0 でつなぐ。答えは `d[n - 1]` と `d[2 * n - 1]` の小さいほう

検証: [test/graph/shortest_test.cpp](../../test/graph/shortest_test.cpp)（愚直と突き合わせ）
