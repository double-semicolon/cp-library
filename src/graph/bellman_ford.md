---
title: ベルマン・フォード法
status: 検証済み
level: E
words: [負の辺, 負の閉路, いくらでも小さくできる, いくらでも大きくできる, inf, Bellman-Ford, ベルマンフォード, 負閉路, 最長路]
---

# ベルマン・フォード法

負の重みの辺があるグラフで、始点から各頂点までの最短距離を O(NM) で求める。回るほど得をする閉路があって「いくらでも小さくできる」頂点も分かる。

コード: [bellman_ford.h](bellman_ford.h)

## 使う兆候

- 負の重みの辺がある最短路。
- 「いくらでも大きく（小さく）できるなら inf（または -1）を出力せよ」。
- 「2 つの変数の差が c 以下」という条件がたくさんあり、解があるかや差の最大・最小を問われる。[差が c 以下という条件がたくさん（牛ゲー）](../../pattern/diff_constraint.md)。
- N も M も数千まで。

## 使い方

`g[a]` に {行き先, 重み} を入れる。

```cpp
#include "graph/bellman_ford.h"

vvpll g(n);
rep(i, m)
{
    ll a, b, c;
    cin >> a >> b >> c;
    a--, b--;
    g[a].pub({b, c});
}
vll d = bellman_ford(g, s);
```

`d[v]` は次の3通り。使う前に必ず上の2つを先に判定する。

| 値 | 意味 |
|---|---|
| `INF` | s から v に行けない |
| `-INF` | いくらでも小さくできる（s から行ける負の閉路があり、そこから v に行ける） |
| それ以外 | 最短距離 |

- 負の閉路があっても、そこから v に行けないなら、`d[v]` は普通の最短距離になる。
- 合計を最大にしたい問題は、重みを `-c` にして入れ、答えの符号を戻す。「いくらでも大きくできる」が `-INF` として返る（[ABC061 D Score Attack](https://atcoder.jp/contests/abc061/tasks/abc061_d)、[ABC137 E Coins Respawn](https://atcoder.jp/contests/abc137/tasks/abc137_e)）。

検証: [test/graph/shortest_test.cpp](../../test/graph/shortest_test.cpp)（負の閉路がある場合を含めて愚直と突き合わせ）
