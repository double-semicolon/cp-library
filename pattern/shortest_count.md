---
title: 最短経路を数える
level: E
area: graph
words: [最短経路は何通り, 最短経路の個数, 最短で行く方法のうち, 最短路DAG, 最短経路数, 最短路の数え上げ]
---

# 最短経路を数える

最短距離を求めたあと、「最短経路に使える辺」だけを距離の小さい順にたどって、個数や最大値を配る。

## 兆候

- 「最短経路は何通りあるか」。
- 「最短で行く経路のうち、〜の合計が最大のもの」。

## 考える手順

1. 普通に最短距離 `d` を求める。
2. 辺 u → v（重み w）が最短経路に使えるのは、`d[u] + w == d[v]` のときだけ。
3. 頂点を `d` の小さい順に並べ、使える辺に沿って u の値を v に配る。個数なら足し算、最大値なら `chmax`。

## 雛形

重み付きグラフ `g` で、s からの最短経路の個数を P で割った余り。

```cpp
vll d = dijkstra(g, s);
vll ord(n), c(n, 0);
iota(all(ord), 0);
sort(all(ord), [&](ll a, ll b) { return d[a] < d[b]; });
c[s] = 1;
for (ll u : ord)
{
    if (d[u] == INF)
        continue;
    for (auto [v, w] : g[u])
        if (d[u] + w == d[v])
            c[v] = (c[v] + c[u]) % P;
}
```

- `c[v]`：s から v への最短経路の個数。
- 最大値の形は、`vll mx(n, -INF);` として `mx[s]` に始点の値を入れ、配る所を `chmax(mx[v], mx[u] + 値);` にする。
- 重みが無いグラフは、[BFS](../src/graph/bfs.md) で `d` を求め、`d[u] == -1` を飛ばし、条件を `d[u] + 1 == d[v]` にする。

## 落とし穴

- 重み 0 の辺があると、`d` が同じ頂点どうしで配る順番が決まらず、数え間違える。雛形は重みが全部 1 以上のときだけ使う。

## 例題

- [ABC211 D Number of Shortest paths](https://atcoder.jp/contests/abc211/tasks/abc211_d)：重みが無い形。P は 10^9 + 7
