---
title: 根付き木
status: 検証済み
level: E
words: [木, N-1本の辺, 親, 深さ, 部分木, 共通の祖先, LCA, 2頂点間の距離, パス, オイラーツアー]
---

# 根付き木

木を1回渡すと、親・深さ・部分木の大きさ・2頂点の共通の祖先・2頂点間の距離が全部使えるようになる。再帰を使っていないので、頂点が一列に長くつながった木でも止まらない。

コード: [tree.h](tree.h)

## 使う兆候

- N 頂点で辺が N − 1 本、全体がつながっている（木）。
- 2頂点間の距離、道の途中の頂点、部分木についての問い。

## 使い方

最初に1回書く。

```cpp
#include "graph/tree.h"

vvll g(n);
rep(i, n - 1)
{
    ll a, b;
    cin >> a >> b;
    a--, b--;
    g[a].pub(b);
    g[b].pub(a);
}
Tree t(g, 0);
```

- `Tree t(g, 0);` の2つ目が根の頂点番号。
- 辺に重みがあるときは、`vvpll g(n);` にして `g[a].pub({b, c}); g[b].pub({a, c});` と入れる。あとは同じ。

使えるもの。作るのは O(N log N)、表の「log」と書いたもの以外は O(1)。

| 書き方 | 意味 |
|---|---|
| `t.par[v]` | v の親。根は -1 |
| `t.dep[v]` | 根から v までの辺の本数 |
| `t.wdep[v]` | 根から v までの重みの合計（重み無しなら `dep` と同じ） |
| `t.sz[v]` | v の部分木の頂点数（v 自身を含む） |
| `t.lca(u, v)` | u と v の共通の祖先のうち、一番深いもの。log |
| `t.dist(u, v)` | u から v までの道の重みの合計（重み無しなら辺の本数）。log |
| `t.up(v, k)` | v から親の方向に k 回上がった頂点。根を超えるなら -1。log |
| `t.in_sub(r, v)` | v が r の部分木に入っているか（r 自身も入る） |
| `t.ord` | 根から始まる頂点の並び。どの頂点も、自分の親より後ろに出てくる |
| `t.in[v]`、`t.out[v]` | `t.ord` の中で、v の部分木は `[t.in[v], t.out[v])` の範囲に固まっている |

## 部分木から集める・根から配る

`t.ord` を後ろから見ると、子が必ず親より先に出てくるので、再帰なしで「子の値を親に集める」ができる。

```cpp
vll dp(n, 1);
for (ll i = n - 1; i >= 1; i--)
{
    ll v = t.ord[i];
    dp[t.par[v]] += dp[v];
}
```

この例は部分木の頂点数。足し算の行を、問題に合わせた「子 v の値を親に取り込む式」に変える。

逆に、前から見れば「親の値を子に配る」になる（[ABC138 D Ki](https://atcoder.jp/contests/abc138/tasks/abc138_d)）。

```cpp
rep(i, 1, n)
{
    ll v = t.ord[i];
    dp[v] += dp[t.par[v]];
}
```

## 部分木への操作を区間にする

頂点 v の値を、列の `t.in[v]` 番目に置く。すると「v の部分木の全部」が区間 `[t.in[v], t.out[v])` になるので、[区間クエリ](../../guide/range_query.md) の道具がそのまま使える。

## 例題

- [ABC014 D 閉路](https://atcoder.jp/contests/abc014/tasks/abc014_4)：`t.dist(a, b) + 1`
- [ABC209 D Collision](https://atcoder.jp/contests/abc209/tasks/abc209_d)：`t.dist(c, d)` の偶奇

検証: [test/graph/tree_test.cpp](../../test/graph/tree_test.cpp)（愚直と突き合わせ）
