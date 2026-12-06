---
title: BFS
status: 検証済み
level: C
words: [最小で何回, 最短, 辺の本数, 到達できるか, 幅優先探索, 最短経路, 距離, 始点が複数]
---

# BFS

辺に重みが無い（どの辺も1回の移動）グラフで、始点から各頂点までの最小の移動回数を O(N + M) で求める。

コード: [bfs.h](bfs.h)

## 使う兆候

- 「最小で何回の移動で着くか」。どの移動も同じ1回。
- 始点から行ける頂点はどれか。

## 使えないとき

- マス目 → [グリッドの BFS](../../pattern/grid_bfs.md)（グラフを作らずに書く）
- 辺に重みがある → [ダイクストラ法](dijkstra.md)。重みが 0 と 1 だけなら [01-BFS](bfs01.md)

## 使い方

グラフを読む。`g[a]` に、a から1回で行ける頂点を入れる。

```cpp
#include "graph/bfs.h"

vvll g(n);
rep(i, m)
{
    ll a, b;
    cin >> a >> b;
    a--, b--;
    g[a].pub(b);
    g[b].pub(a);
}
```

- `a--, b--;` は、問題文の頂点番号が1始まりのとき。
- 一方通行（a から b にだけ行ける）なら、`g[b].pub(a);` の行を消す。

距離を求める。

```cpp
vll d = bfs(g, {s});
```

- `d[v]`：s から v までの最小の移動回数。行けない頂点は -1。
- 始点が複数のときは `bfs(g, {s1, s2})` のように並べるか、`vll` を渡す。`d[v]` は一番近い始点からの回数になる。使いどころは [始点をまとめる](../../pattern/multi_source.md)。
- 経路を出したいとき。無向グラフなら、v の隣のうち `d` が 1 小さい頂点が、最短経路での1つ前の頂点（[ABC168 D .. (Double Dots)](https://atcoder.jp/contests/abc168/tasks/abc168_d)）。有向グラフなら、重みを全部 1 にして [ダイクストラ法](dijkstra.md) の `dijkstra_prev` を使う。
- 最短経路が何通りあるかは [最短経路を数える](../../pattern/shortest_count.md)。

## 例題

- [ABC204 C Tour](https://atcoder.jp/contests/abc204/tasks/abc204_c)：始点を変えて N 回 `bfs` を呼び、`d[v] != -1` の個数を足す。N も M も 2000 以下なので、N × (N + M) 回で間に合う

検証: [test/graph/shortest_test.cpp](../../test/graph/shortest_test.cpp)（愚直と突き合わせ）
