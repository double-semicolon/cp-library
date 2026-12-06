---
title: 根付き木
status: 検証済み
level: E
area: tree
words: [木, N-1本の辺, 親, 深さ, 部分木, 共通の祖先, LCA, 2頂点間の距離, パス, オイラーツアー, 最小共通祖先, 祖先, k 個上の親, パスに加算, 木の上のいもす法, 道の上にあるか, 子孫]
---

# 根付き木

木を1回渡すと、親・深さ・部分木の大きさ・2頂点の共通の祖先・2頂点間の距離が全部使えるようになる。再帰を使っていないので、頂点が一列に長くつながった木でも止まらない。

コード: [tree.h](tree.h)

## 使う兆候

- N 頂点で辺が N − 1 本、全体がつながっている（木）。
- 2頂点間の距離、道の途中の頂点、部分木についての問い。
- 一番遠い2頂点は [木の直径](diameter.md)、「全部の頂点について、そこを根にしたときの答え」は [全方位木 DP](reroot.md)。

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

使えるもの。

| 書き方 | 意味 | 計算量 |
|---|---|---|
| `Tree t(g, 0);` | 作る | O(N log N) |
| `t.par[v]` | v の親。根は -1 | O(1) |
| `t.dep[v]` | 根から v までの辺の本数 | O(1) |
| `t.wdep[v]` | 根から v までの重みの合計（重み無しなら `dep` と同じ） | O(1) |
| `t.sz[v]` | v の部分木の頂点数（v 自身を含む） | O(1) |
| `t.lca(u, v)` | u と v の共通の祖先のうち、一番深いもの | O(log N) |
| `t.dist(u, v)` | u から v までの道の重みの合計（重み無しなら辺の本数） | O(log N) |
| `t.up(v, k)` | v から親の方向に k 回上がった頂点（k は 0 以上）。根を超えるなら -1 | O(log N) |
| `t.jump(u, v, k)` | u から v への道を k 歩進んだ頂点（0 歩なら u）。v を通り過ぎるなら -1 | O(log N) |
| `t.in_sub(r, v)` | v が r の部分木に入っているか（r 自身も入る） | O(1) |
| `t.ord` | 根から始まる頂点の並び。どの頂点も、自分の親より後ろに出てくる | O(1) |
| `t.in[v]`、`t.out[v]` | `t.ord` の中で、v の部分木は `[t.in[v], t.out[v])` の範囲に固まっている | O(1) |

- v の子を全部見るには、`for (ll c : g[v]) if (c != t.par[v])`。
- w が、u から v への道の上にあるかは、`t.dist(u, w) + t.dist(w, v) == t.dist(u, v)`（重み 0 の辺があるときは使えない）。

## 根とつながっていない頂点

根から辺をたどって行けない頂点は、木に入らない。

- そういう頂点 v は `t.ord` に出てこない。`t.dep[v]`・`t.in[v]`・`t.out[v]` は -1、`t.sz[v]` は 0、`t.par[v]` は -1 になる。`lca` と `dist` には渡さない。
- `t.ord.size()` が、木に入った頂点の数。
- 頂点番号を1始まりのまま使うときは、`vvll g(n + 1);` で作って `Tree t(g, 1);` と書く。頂点 0 が「木に入らない頂点」になるだけで、ほかは同じ。

## 部分木から集める・根から配る

`t.ord` を後ろから見ると、子が必ず親より先に出てくるので、再帰なしで「子の値を親に集める」ができる。

```cpp
vll dp(n, 1);
ll m = t.ord.size();
for (ll i = m - 1; i >= 1; i--)
{
    ll v = t.ord[i];
    dp[t.par[v]] += dp[v];
}
```

この例は部分木の頂点数。足し算の行を、問題に合わせた「子 v の値を親に取り込む式」に変える。`dp` の長さは g と同じにする（1始まりなら n + 1）。型ごとの書き方は [木 DP](../../pattern/tree_dp.md)。

逆に、前から見れば「親の値を子に配る」になる（[ABC138 D Ki](https://atcoder.jp/contests/abc138/tasks/abc138_d)）。

```cpp
rep(i, 1, m)
{
    ll v = t.ord[i];
    dp[v] += dp[t.par[v]];
}
```

## 部分木への操作を区間にする

`Tree` は頂点の値を持っていない。値の列は自分で作る。頂点 v の値 `a[v]` を、新しい列 b の `t.in[v]` 番目に入れる。

```cpp
vll b(t.ord.size());
for (ll v : t.ord) b[t.in[v]] = a[v];
```

こうすると、v の部分木に入っている頂点の値が、b の `[t.in[v], t.out[v])` にちょうど並ぶ。あとは b を普通の列として、[区間クエリ](../../guide/range_query.md) の道具に載せる。

| やりたいこと | b の上での操作 |
|---|---|
| v の部分木の値の合計・最大 | 区間 `[t.in[v], t.out[v])` の和・最大 |
| v の部分木の全部の頂点に x を足す | 区間 `[t.in[v], t.out[v])` に x を足す |
| 頂点 v の値を変える・読む | `t.in[v]` 番目を変える・読む |
| v の部分木の中で、条件に合う頂点の個数（深さが d、色が c など） | 条件ごとに `t.in[u]` を集めた列を作り、`[t.in[v], t.out[v])` に入る個数を二分探索で数える（[値ごとに位置を並べて二分探索](../../pattern/pos_list.md)） |

## 道にまとめて足す

「u から v までの道の上の全部に x を足す」操作がたくさんあり、全部終わってから各辺（各頂点）の値を知りたいとき。道の両端と共通の祖先にだけ印を付けて、最後に子から親へ集める。

道の上の全部の**辺**に足す形。

```cpp
vll d(n, 0);
auto add_path = [&](ll u, ll v, ll x)
{
    d[u] += x;
    d[v] += x;
    d[t.lca(u, v)] -= 2 * x;
};
```

道の上の全部の**頂点**に足す形。

```cpp
vll d(n, 0);
auto add_path = [&](ll u, ll v, ll x)
{
    ll c = t.lca(u, v);
    d[u] += x;
    d[v] += x;
    d[c] -= x;
    if (t.par[c] != -1)
        d[t.par[c]] -= x;
};
```

どちらも、全部の `add_path` を呼び終わってから、1回だけ集める。

```cpp
for (ll i = (ll)t.ord.size() - 1; i >= 1; i--)
{
    ll v = t.ord[i];
    d[t.par[v]] += d[v];
}
```

- 辺の形では、集めたあとの `d[v]` が「v と v の親を結ぶ辺に足された合計」。根の `d` は使わない。
- 頂点の形では、集めたあとの `d[v]` が「頂点 v に足された合計」。
- 計算量は、1回の `add_path` が O(log N)、集めるのが O(N)。

## 例題

- [ABC202 E Count Descendants](https://atcoder.jp/contests/abc202/tasks/abc202_e)：上の表の4行目。深さごとに `t.in[u]` を集める
- [ABC014 D 閉路](https://atcoder.jp/contests/abc014/tasks/abc014_4)：`t.dist(a, b) + 1`
- [ABC209 D Collision](https://atcoder.jp/contests/abc209/tasks/abc209_d)：`t.dist(c, d)` の偶奇

検証: [test/graph/tree_test.cpp](../../test/graph/tree_test.cpp)（愚直と突き合わせ）
