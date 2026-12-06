---
title: ダイクストラ法
status: 検証済み
level: D
words: [最短距離, 最小の時間, 最小の料金, 重み付きグラフ, 経路復元, 最短路木, Dijkstra, 最短路, 最短経路, 経路を復元]
---

# ダイクストラ法

辺に 0 以上の重みがあるグラフで、始点から各頂点までの最短距離を O(M log N) で求める。経路も取り出せる。

コード: [dijkstra.h](dijkstra.h)

## 使う兆候

- 辺ごとに時間・料金・距離が違い、その合計を最小にする。重みは全部 0 以上。

## 使えないとき

- 負の重みの辺がある（間違った答えが出る） → [ベルマン・フォード法](bellman_ford.md)
- 全部の2点間が欲しくて、N が 400 程度まで → [ワーシャル・フロイド法](warshall_floyd.md)
- 重みが無い → [BFS](bfs.md)

## 使い方

グラフを読む。`g[a]` に {行き先, 重み} を入れる。

```cpp
#include "graph/dijkstra.h"

vvpll g(n);
rep(i, m)
{
    ll a, b, c;
    cin >> a >> b >> c;
    a--, b--;
    g[a].pub({b, c});
    g[b].pub({a, c});
}
```

- `a--, b--;` は、問題文の頂点番号が1始まりのとき。
- 一方通行なら、`g[b].pub({a, c});` の行を消す。

距離を求める。

```cpp
vll d = dijkstra(g, s);
```

- `d[v]`：s から v までの最短距離。行けない頂点は INF（-1 ではない）。出力や足し算の前に `d[v] == INF` を確かめる。

経路も欲しいときは、代わりにこちらを呼ぶ。

```cpp
auto [d, prev] = dijkstra_prev(g, s);
vll path = restore_path(prev, s, t);
```

- `d` は上と同じ。
- `prev[v]`：最短経路で v の1つ前に通る頂点。始点と、行けない頂点は -1。
- `path`：s から t までに通る頂点を順に並べたもの（s と t を含む）。行けなければ空。
- 「各頂点へ最短で行けるように辺を N − 1 本だけ残す」は、各 v について `prev[v]` と v を結ぶ辺を残せばよい（[ABC252 E Road Reduction](https://atcoder.jp/contests/abc252/tasks/abc252_e)）。

残す辺の番号が要るときは、入力の辺を `a[i]`、`b[i]`、`c[i]`（頂点は 0 始まり）に取っておき、次の形で引く。

```cpp
vll eid(n, -1);
rep(i, m)
{
    if (prev[b[i]] == a[i] && d[a[i]] + c[i] == d[b[i]] && eid[b[i]] == -1)
        eid[b[i]] = i;
    else if (prev[a[i]] == b[i] && d[b[i]] + c[i] == d[a[i]] && eid[a[i]] == -1)
        eid[a[i]] = i;
}
```

- `eid[v]`：最短経路で v に入る辺の番号（0 始まり）。始点と、行けない頂点は -1。

## 問題に合わせるとき

- 頂点にも重みがある（頂点 v を通ると A_v かかる）。辺 a → b の重みを `c + A[b]` にして張り、最後に始点のぶん `A[s]` を足す（[ABC362 D Shortest Path 3](https://atcoder.jp/contests/abc362/tasks/abc362_d)）。
- 辺の重みが出発する時刻で変わる（K の倍数の時刻にしか発車しない、など）。関数のままでは使えないので、ループを自分で書く。雛形は [辺のコストが着いた時刻で変わる](../../pattern/dijkstra_custom.md)。
- 残り回数・持ち物・向きなどで、次に行ける所や費用が変わる → [状態を頂点にする](../../pattern/state_graph.md)
- 始点や終点の候補がたくさんある → [始点をまとめる](../../pattern/multi_source.md)
- 「s から t へ、頂点 v（辺 e）を必ず通って行く」ときの最短 → [両端から距離を出す](../../pattern/two_ends.md)
- 最短経路が何通りあるか → [最短経路を数える](../../pattern/shortest_count.md)

検証: [test/graph/shortest_test.cpp](../../test/graph/shortest_test.cpp)（愚直と突き合わせ。経路は、辺をたどれて長さが最短距離に一致することを確認）
