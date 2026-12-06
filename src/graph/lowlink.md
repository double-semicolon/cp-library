---
title: 橋と関節点
status: 検証済み
level: F
words: [橋, 関節点, 取り除くと連結でなくなる辺, 取り除くと非連結になる頂点, その辺が無くても行き来できるか, 連結成分の個数がいくつ増えるか, lowlink, bridge, 二重辺連結成分, 取り除くと分かれる]
---

# 橋と関節点

向きの無いグラフで、「取り除くとグラフが分かれてしまう辺（橋）」と、「取り除くとグラフが分かれてしまう頂点（関節点）」を、全部まとめて O(N + M) で求める。

コード: [lowlink.h](lowlink.h)

## 使う兆候

- 「この辺を取り除いても、つながったままか」を全部の辺について答える。
- 「この頂点を取り除くと、つながっているかたまりの数はいくつになるか」を全部の頂点について答える。
- 辺や頂点を1つずつ取り除いて調べ直すと O(M × (N + M)) で間に合わない。

## 使い方

```cpp
#include "graph/lowlink.h"

vvll g(n);
rep(i, m)
{
    ll a, b;
    cin >> a >> b;
    a--, b--;
    g[a].pub(b);
    g[b].pub(a);
}
LowLink lk(g);
```

| 書き方 | 意味 | 計算量 |
|---|---|---|
| `LowLink lk(g);` | 作る | O(N + M) |
| `lk.bridges` | 橋の一覧。`vpll` で、それぞれ {小さいほうの頂点, 大きいほうの頂点} | O(1) |
| `lk.cut[v]` | 頂点 v と、v につながる辺を全部取り除いたとき、かたまりの数がいくつ増えるか | O(1) |

- `lk.cut[v]` が 1 以上なら、v は関節点。
- `lk.cut[v]` は、v がどことも結ばれていない頂点のとき -1（かたまりが1つ減る）。
- 同じ2頂点の間に辺が2本以上あれば、その辺は橋にならない。
- グラフ全体がつながっていなくてもよい。

辺 a − b が橋かどうかを引くときは、`set` に入れておく。

```cpp
set<pll> bs(all(lk.bridges));
bool f = bs.count({min(a, b), max(a, b)});
```

- 橋でない辺だけを [Union-Find](uf.md) で `unite` すると、同じグループが「辺をどれか1本消されても行き来できる頂点どうし」になる（二重辺連結成分）。

## 例題

- [ABC075 C Bridge](https://atcoder.jp/contests/abc075/tasks/abc075_c)：`lk.bridges.size()`
- [ABC334 G Christmas Color Grid 2](https://atcoder.jp/contests/abc334/tasks/abc334_g)：緑のマスを頂点、隣り合う緑どうしを辺にする。マス v を赤にしたあとのかたまりの数は、(今のかたまりの数) + `lk.cut[v]`

検証: [test/graph/lowlink_test.cpp](../../test/graph/lowlink_test.cpp)（辺や頂点を1つずつ取り除いて数え直す愚直と突き合わせ。多重辺・自己ループを含む）
