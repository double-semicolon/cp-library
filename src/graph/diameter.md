---
title: 木の直径
status: 検証済み
level: E
area: tree
words: [木, 最も遠い2頂点, 最長の道, 直径, 辺を1本足して閉路, 最遠点, 一番遠い頂点, 一番長い道, diameter, 直径の端点, 距離が直径に等しい組, 木の中心, 直径になる組の個数]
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

- `g` は木。重み無しなら `vvll`、重み付きなら `vvpll`（{行き先, 重み}）。作り方は [根付き木](tree.md) と同じ。頂点番号を1始まりのまま `g(n + 1)` で作ってもよい。
- 辺の重みは 0 以上であること（負があると、答えが違ってしまう）。
- `len`：一番遠い2頂点の距離（重み無しなら辺の本数）。
- `path`：その2頂点を結ぶ道の頂点を、端から端まで並べたもの。両端は `path[0]` と `path.back()`。
- どの頂点から見ても、一番遠い頂点は `path[0]` か `path.back()` のどちらかになる。だから、各頂点から一番遠い頂点までの距離は、`path[0]` からの距離と `path.back()` からの距離の大きいほう（距離は [BFS](bfs.md) を2回。[全方位木 DP](reroot.md) の1つ目の例でも出せる）。

距離がちょうど `len` になる2頂点の組を数える・調べるとき（重み無しの木、n は 2 以上）。一番長い道はどれも真ん中を通るので、真ん中の頂点 `path[len / 2]` を根にする。`len` が偶数なら、根からの深さが `len / 2` の頂点のうち、根の別々の子の部分木にある2つ。奇数なら、真ん中の辺で木を2つに分けて、両側から1つずつ。

```cpp
#include "graph/diameter.h"
#include "graph/tree.h"

auto [len, path] = diameter(g);
ll h = len / 2, r = path[h];
Tree t(g, r);
vll grp(n, -1);
rep(v, n)
{
    if (len % 2 == 0)
    {
        if (t.dep[v] == h)
            grp[v] = t.up(v, h - 1);
    }
    else
    {
        ll b = path[h + 1];
        if (t.in_sub(b, v) && t.dep[v] == h + 1)
            grp[v] = b;
        if (!t.in_sub(b, v) && t.dep[v] == h)
            grp[v] = r;
    }
}
```

- u と v の距離が `len` になるのは、`grp[u]` と `grp[v]` がどちらも -1 でなく、互いに違うときだけ。
- 「`path[0]` か `path.back()` からの距離が `len`」の頂点どうしを組にすると、同じ枝にある2頂点まで数えてしまう。

## 例題

- [典型90 003 Longest Circular Road](https://atcoder.jp/contests/typical90/tasks/typical90_c)：`len + 1`
- [ABC361 E Tree and Hamilton Path 2](https://atcoder.jp/contests/abc361/tasks/abc361_e)：辺の重みの合計 × 2 − `len`
- [ABC482 E Diameter Endpoint Colors](https://atcoder.jp/contests/abc482/tasks/abc482_e)：上の `grp` を作り、色ごとに「`grp` が -1 でない頂点どうしの組」−「`grp` も同じ組」を数える

検証: [test/graph/tree_test.cpp](../../test/graph/tree_test.cpp)（全部の2頂点の組と突き合わせ）
