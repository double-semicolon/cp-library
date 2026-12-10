---
title: 最大流（最小カット・二部マッチング）
status: 検証済み
level: G
words: [最大流, 最小カット, 二部マッチング, できるだけ多くのペアを作る, 切り離すのに必要な最小, 同時に通れる道の本数, 割り当て, フロー, maxflow, 最大マッチング, Dinic, 頂点に容量, 頂点を取り除いて切り離す, 頂点を入口と出口に分ける, ドミノ, 1 × 2 のタイル, 隣り合う 2 マスに置く, 2 マスを組にする, 市松模様]
---

# 最大流（最小カット・二部マッチング）

向きのある辺それぞれに「流せる量の上限（容量）」があるとき、s から t へ流せる量の最大を求める。「2つのグループの間でペアを最大いくつ作れるか」「s と t を切り離すのに必要な最小のコスト」も、同じ道具で解ける。

コード: [maxflow.h](maxflow.h)

## 使う兆候

- 左のグループと右のグループがあり、組める相手が決まっている。1つは1回しか使えない。組を最大いくつ作れるか。
- 全員を 1 対 1 に割り当てて、時間や距離の最大を最小にする。答え x を決め打ち、x 以下の組だけを「組める相手」にして、全員ぶんの組ができるかを二部マッチングで判定する（[答えで二分探索](../../pattern/answer_bsearch.md) の「判定でよく出る形」）。
- マス目の隣り合う 2 マスを組にする（ドミノ、1 × 2 を重ならないように置く）。(行 + 列) が偶数のマスを左、奇数のマスを右にすると二部マッチングになる。置いた所に点数があり、合計を最大・最小にするなら [最小費用流](../../guide/acl.md) の `slope`。
- 辺を取り除いて s から t へ行けなくする。取り除くコストの合計の最小。
- N が数百から数千程度で、貪欲や DP では選び方どうしのぶつかり合いを扱えない。
- 使えない形：左右に分けられないグラフ（奇数の長さの閉路がある）で組を作る問題。最大流では解けない（一般グラフのマッチングという別の道具で、ここには無い）。

## 使い方

```cpp
#include "graph/maxflow.h"

MaxFlow mf(n);
ll id = mf.add_edge(u, v, c);
ll f = mf.flow(s, t);
```

| 書き方 | 意味 | 計算量 |
|---|---|---|
| `MaxFlow mf(n);` | 頂点 0 から n − 1 で作る | O(N) |
| `mf.add_edge(u, v, c)` | u から v へ、容量 c の辺を足す。辺の番号（足した順に 0、1、2、…）を返す | O(1) |
| `mf.flow(s, t)` | s から t へ流せる量の最大。1回だけ呼ぶ | O(N^2 × M)。実際はずっと速い。二部マッチングは O(M × √N) |
| `mf.used(id)` | `flow` のあとで、番号 id の辺に流れた量 | O(1) |
| `mf.cut(s)` | `flow` のあとで、長さ n の `vll`。s の側に残る頂点が 1、t の側が 0 | O(N + M) |

- 辺には向きがある。両方向に流せる辺は、`add_edge(u, v, c)` と `add_edge(v, u, c)` の2本を足す。
- 最小カットの値は `mf.flow(s, t)` と同じ。取り除く辺は、`mf.cut(s)` が 1 の頂点から 0 の頂点へ向かう辺。
- 容量に「いくらでも」を入れたいときは `INF`。ただし、`INF` の辺だけでできた道が s から t へ何本もあると、答えがあふれる。その心配があるときは、`INF` の代わりに「ほかの容量の合計 + 1」を使う。
- s と t は違う頂点にする（同じだと止まらない）。
- コスト付きの割り当ては、[ACL にある道具](../../guide/acl.md) の最小費用流。

## 二部マッチング

左が L 個（頂点 0 から L − 1）、右が R 個（頂点 L から L + R − 1）。`ok[i][j]` が、左 i と右 j を組めるか。

```cpp
ll s = L + R, t = L + R + 1;
MaxFlow mf(L + R + 2);
rep(i, L) mf.add_edge(s, i, 1);
rep(j, R) mf.add_edge(L + j, t, 1);
vector<array<ll, 3>> es;
rep(i, L) rep(j, R) if (ok[i][j]) es.pub({mf.add_edge(i, L + j, 1), i, j});
ll cnt = mf.flow(s, t);
vpll pairs;
for (auto [id, i, j] : es)
    if (mf.used(id) == 1)
        pairs.pub({i, j});
```

- `cnt`：作れる組の最大数。
- `pairs`：そのときの組 {左の番号, 右の番号} の一覧。
- 「1つの頂点を k 回まで使える」なら、s からの辺（または t への辺）の容量を k にする。

## 頂点に上限があるとき

頂点 v を通れる量に上限 `cap[v]` があるとき、または頂点を取り除いて s と t を切り離すときは、頂点 v を「入口 v」と「出口 v + n」の2つに分け、その間に容量 `cap[v]` の辺を張る。

```cpp
MaxFlow mf(2 * n);
rep(v, n) mf.add_edge(v, v + n, cap[v]);
rep(i, m) mf.add_edge(a[i] + n, b[i], c[i]);
ll f = mf.flow(s, t + n);
```

- 元の辺 a → b は、a の出口から b の入口へ張る。向きの無い辺なら `mf.add_edge(b[i] + n, a[i], c[i]);` も足す。
- 上限の無い頂点（取り除けない頂点）は `cap[v]` を `INF` にする。s と t もふつうは `INF`。
- 「取り除く頂点のコストの合計の最小」は、`cap[v]` を v のコスト、辺の容量 `c[i]` を `INF` にしたときの `f`。取り除く頂点は、`mf.cut(s)` で入口が 1、出口が 0 のもの。

## 例題

- [ABC091 C 2D Plane 2N Points](https://atcoder.jp/contests/abc091/tasks/arc092_a)：赤い点を左、青い点を右にして、二部マッチングの雛形そのまま
- [ACL Practice D Maxflow](https://atcoder.jp/contests/practice2/tasks/practice2_d)：マス目を市松模様に塗り分けて左右にし、隣り合う空きマスを組める相手にする
- [ABC239 G Builder Takahashi](https://atcoder.jp/contests/abc239/tasks/abc239_g)：「頂点に上限があるとき」の形。`cap[v]` を c_v（頂点 1 と N は `INF`）、辺の容量を `INF` にする
- [ABC401 G Push Simultaneously](https://atcoder.jp/contests/abc401/tasks/abc401_g)：人とボタンを 1 対 1 に割り当て、着く時間の最大を最小に。答えで二分探索し、判定に二部マッチングの雛形を使う（[答えで二分探索](../../pattern/answer_bsearch.md) の「判定でよく出る形」）。雛形の `ok[i][j]` の所を「距離が t 以下か」に変え、判定は `cnt == N`。最小を探すので、二分探索は `ok = 3e18`、`ng = 0` から始める

検証: [test/graph/maxflow_test.cpp](../../test/graph/maxflow_test.cpp)（全部の切り分け方を試す愚直、マッチングは bit DP の愚直と突き合わせ）
