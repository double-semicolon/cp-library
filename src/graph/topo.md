---
title: トポロジカルソート
status: 検証済み
level: D
words: [AはBより先, 順序の条件, 閉路があるか, DAG, 有向グラフ, 辞書順最小の並び, 最長の道, トポソ, topological sort, 入次数, 依存関係, 辞書順で最小の並び, 閉路にたどり着ける頂点]
---

# トポロジカルソート

向きのある辺 a → b を「a は b より前」と読み、全部の辺の条件を満たす頂点の並びを作る。閉路があるかの判定と、向きのあるグラフの上での DP の順番決めに使う。

コード: [topo.h](topo.h)

## 使う兆候

- 「A は B より先に」という条件がたくさんあり、全部満たす順番を作る、または作れるか答える。
- 向きのあるグラフに閉路があるか。
- 閉路の無い向きのあるグラフで、一番長い道や道の本数を求める。

## 使い方

```cpp
#include "graph/topo.h"

vvll g(n);
rep(i, m)
{
    ll a, b;
    cin >> a >> b;
    a--, b--;
    g[a].pub(b);
}
vll ord = topo_sort(g);
```

- `g[a].pub(b);` が「a は b より前」。
- `ord`：条件を全部満たす頂点の並び。何通りもあるときは、辞書順で一番小さいものが返る。
- 計算量は O((N + M) log N)。
- 閉路があると、条件を満たす並びは作れない。そのとき `ord` の長さが n より短くなるので、`(ll)ord.size() < n` で判定する。
- 閉路があるとき `ord` に入らないのは、閉路の上の頂点と、閉路から辺をたどって行ける頂点。
- 辺を全部逆向きに張って呼ぶと、`ord` に入らないのは「辺をたどって閉路へ行ける頂点」（閉路の上の頂点を含む）になる。
- 頂点番号を1始まりのまま `vvll g(n + 1);` で作ると、使っていない頂点 0 が `ord` の先頭に入る。出力は `ord[1]` から。閉路の判定は `(ll)ord.size() < n + 1` にする。

## 並びの順に DP する

`ord` の順に見れば、頂点 u を見る時点で、u に入ってくる辺の元は全部処理済みになっている。

```cpp
vll dp(n, 0);
for (ll u : ord)
    for (ll v : g[u])
        chmax(dp[v], dp[u] + 1);
```

- `dp[v]`：v で終わる道の、辺の本数の最大（[EDPC G Longest Path](https://atcoder.jp/contests/dp/tasks/dp_g)）。
- 道の本数を数えるなら、始点の `dp` を 1 にして、`chmax` の行を足し算にする。
- 条件を満たす並びが1通りだけかどうかは、`dp` の最大が n − 1 かどうかで分かる（全部の頂点を1本の道で通れるときだけ1通り。[ABC291 E Find Permutation](https://atcoder.jp/contests/abc291/tasks/abc291_e)）。
- 閉路があるグラフで同じことをしたいときは、[強連結成分分解](scc.md) で閉路を1つの頂点にまとめてから。

## 例題

- [ABC223 D Restricted Permutation](https://atcoder.jp/contests/abc223/tasks/abc223_d)：`ord` をそのまま出力。長さが n より短ければ -1
- [ABC245 F Endless Walk](https://atcoder.jp/contests/abc245/tasks/abc245_f)：辺を逆向きに張って呼び、`n - ord.size()` が答え

検証: [test/graph/tree_test.cpp](../../test/graph/tree_test.cpp)（全部の並びを試す愚直と突き合わせ）
