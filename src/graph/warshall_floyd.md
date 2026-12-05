---
title: ワーシャル・フロイド法
status: 検証済み
level: D
words: [全ての2点間, 全点対最短路, 辺を1本追加, Nが小さい, Warshall-Floyd, ワーシャルフロイド, Floyd, 全頂点間]
---

# ワーシャル・フロイド法

全部の2頂点の組について、最短距離を O(N^3) で求める。求めたあとに辺を1本足すのは O(N^2)。

コード: [warshall_floyd.h](warshall_floyd.h)

## 使う兆候

- N が 400 程度までで、いろいろな2点間の最短距離が要る。
- 辺が1本ずつ増えていき、そのたびに2点間の最短距離を聞かれる。

## 使えないとき

- N が大きい → 始点1つなら [ダイクストラ法](dijkstra.md)。全部の2点間が要るなら、始点を変えて N 回呼ぶ

## 使い方

N × N の表を作り、辺を入れてから関数に渡す。

```cpp
#include "graph/warshall_floyd.h"

vvll d(n, vll(n, INF));
rep(i, n) d[i][i] = 0;
rep(i, m)
{
    ll a, b, c;
    cin >> a >> b >> c;
    a--, b--;
    chmin(d[a][b], c);
    chmin(d[b][a], c);
}
d = warshall_floyd(d);
```

- 最後の行の後で、`d[i][j]` が i から j への最短距離になる。行けなければ INF。
- 代入ではなく `chmin` で入れるのは、同じ2点を結ぶ辺が複数あるときに短いほうを残すため。
- 一方通行なら、`chmin(d[b][a], c);` の行を消す。重みが無いグラフは c を 1 にする。
- 負の重みの辺があるとき、負の閉路があるかは、呼んだあとに `d[i][i] < 0` となる i があるかで分かる。

求め終わった `d` に、辺を後から足す。

```cpp
wf_add_edge(d, a, b, c);
wf_add_edge(d, b, a, c);
```

- 1行で、a から b への一方通行の辺（重み c）を足して、表全体を直す。両方向に通れる辺なら2行とも呼ぶ。
- 辺を消すことはできない。消す操作がある問題は、[逆から読んで追加にする](../../pattern/uf_reverse.md)（[ABC375 F Road Blocked](https://atcoder.jp/contests/abc375/tasks/abc375_f)）。

## 途中の段階を使うとき

関数の中身は次の3重ループ。

```cpp
rep(k, n) rep(i, n) rep(j, n) chmin(d[i][j], d[i][k] + d[k][j]);
```

一番外側の k は「途中で通ってよい頂点」を1つずつ増やしている。k のループを1回終えるごとに、`d[i][j]` は「途中で通るのは頂点 0 から k までだけ」という条件での最短距離になっている。この途中の値を使う問題は、関数を呼ばずに3重ループを自分で書き、k の1回ごとに集計する（[ABC208 D Shortest Path Queries 2](https://atcoder.jp/contests/abc208/tasks/abc208_d)）。負の重みの辺があるときは、部品と同じく INF かどうかの判定を入れる。

検証: [test/graph/shortest_test.cpp](../../test/graph/shortest_test.cpp)（愚直と突き合わせ。辺の追加は1本ごとに確認）
