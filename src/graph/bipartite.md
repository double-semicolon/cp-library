---
title: 二部グラフ判定
status: 検証済み
level: D
words: [2色に塗り分ける, 隣どうしは違う色, 2つのグループに分ける, 奇数長の閉路, 二部グラフ, 2部グラフ, bipartite, 奇数の長さの閉路, 2色で塗る]
---

# 二部グラフ判定

辺で結ばれた2頂点が必ず違う色になるように、全部の頂点を2色で塗る。塗れるかどうかと、塗り方を O(N + M) で返す。

コード: [bipartite.h](bipartite.h)

## 使う兆候

- 「隣り合うものは違う値にする」「2つのグループに分け、同じグループの中には辺が無いようにする」。
- 長さが奇数の閉路があるか（あるときだけ塗れない）。

## 使えないとき

- 「違う」だけでなく「同じ」の条件も混ざっている → [重み付き Union-Find](wuf.md) の `XUF`

## 使い方

```cpp
#include "graph/bipartite.h"

vll col = bipartite(g);
```

- `g` は向きの無いグラフ（`vvll`）。作り方は [BFS](bfs.md) と同じ。
- 塗れるとき、`col[v]` は 0 か 1 で、辺の両端は必ず違う値になっている。
- 塗れないとき、`col` は空。`col.empty()` で判定する。
- つながっていない部分ごとに、別々に塗っている（それぞれ、番号が一番小さい頂点が 0）。部分ごとに 0 と 1 を入れ替えても正しい塗り方になる。
- 2色に分けたあと、「辺で結ばれた2頂点の組を、同じ頂点を2回使わずに最大いくつ選べるか」は、色 0 を左、色 1 を右にして [最大流（最小カット・二部マッチング）](maxflow.md) の二部マッチング。

## 例題

- [ABC327 D Good Tuple Problem](https://atcoder.jp/contests/abc327/tasks/abc327_d)：A_i と B_i を辺で結んで、塗れるか
- [ABC282 D Make Bipartite 2](https://atcoder.jp/contests/abc282/tasks/abc282_d)：つながった部分ごとに、色 0 と色 1 の頂点数を数える（[Union-Find](uf.md) の `root` で部分を見分ける）

検証: [test/graph/tree_test.cpp](../../test/graph/tree_test.cpp)（全部の塗り方を試す愚直と突き合わせ）
