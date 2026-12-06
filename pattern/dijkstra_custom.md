---
title: 辺のコストが着いた時刻で変わる
level: E
area: graph
words: [K の倍数の時刻に発車, 待ち時間, 時刻 t に出発すると, 混雑, 最も早く着く時刻, 電車, 時刻表, ダイクストラ, 信号, 待つと得をする]
---

# 辺のコストが着いた時刻で変わる

辺を通るのにかかる時間が、その辺の入口に着いた時刻によって変わる（発車を待つ、混んでいる時間帯は遅い）。「早く着いて損をすることがない」なら、ダイクストラ法がそのまま使える。ただし、部品の [`dijkstra`](../src/graph/dijkstra.md) には渡せないので、ループを自分で書く。

## 兆候

- 「電車は K の倍数の時刻に発車する」「時刻 t に出発すると、かかる時間は〜」。
- 求めるのは、一番早く着く時刻。

## 考える手順

1. 「頂点 u に時刻 d に着いたとき、辺を通って v に着く時刻」を式にする。
2. u に早く着いたほうが、v にも早く（同じか、より早く）着けることを確かめる。待てばよいだけなら成り立つ。
3. 下の雛形の、`nd` を計算する行を書き換える。
4. 成り立たないとき（遅く出たほうが得をする）は、出発を待つ時間も考えて、v に着く時刻の最小を式で求めてから使う。

## 雛形

辺は {行き先 v, かかる時間 c, 発車の間隔 k}。時刻が k の倍数のときにだけ発車できる。`dist[v]` が、s を時刻 0 に出て v に着く一番早い時刻。

```cpp
vector<vector<array<ll, 3>>> g(n);
```

```cpp
vll dist(n, INF);
priority_queue<pll, vpll, greater<pll>> pq;
dist[s] = 0;
pq.push({0, s});
while (!pq.empty())
{
    auto [d, u] = pq.top();
    pq.pop();
    if (d != dist[u])
        continue;
    for (auto [v, c, k] : g[u])
    {
        ll nd = (d + k - 1) / k * k + c;
        if (nd < dist[v])
        {
            dist[v] = nd;
            pq.push({nd, v});
        }
    }
}
```

- 辺を足すときは `g[a].pub({b, c, k}); g[b].pub({a, c, k});`
- `(d + k - 1) / k * k` は、d 以上で最小の k の倍数（次に発車できる時刻）。
- `if (d != dist[u]) continue;` は、すでにもっと早い時刻で処理した頂点を飛ばしている。
- `nd` のほかの形：時刻 t 以降しか通れない辺は `max(d, t) + c`。
- 行けない頂点は `INF` のまま。

## 例題

- [ABC192 E Train](https://atcoder.jp/contests/abc192/tasks/abc192_e)：雛形そのまま
- [ABC204 E Rush Hour 2](https://atcoder.jp/contests/abc204/tasks/abc204_e)：手順 4 の形。時刻 t に出ると、着くのは `t + C + D / (t + 1)`。r を √D の切り捨てとして、t = max(d, r + k)（k は −2 から 2）を試し、最小を `nd` にする
