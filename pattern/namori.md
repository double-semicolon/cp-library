---
title: 頂点と辺が同じ数の連結グラフ（閉路が1つ）
level: F
area: graph
words: [N 頂点 N 辺, 連結で辺が N 本, 閉路がちょうど1つ, なもりグラフ, 次数 1 の頂点を取り除く]
---

# 頂点と辺が同じ数の連結グラフ（閉路が1つ）

連結で辺が N − 1 本なら木。それより1本多い N 本なら、閉路がちょうど1つあり、閉路のそれぞれの頂点から木が生えた形になる。「閉路の上の頂点」と「どの木にいるか」を求めれば、あとは木の問題と閉路の問題に分かれる。

## 兆候

- 「N 頂点 N 辺の連結な無向グラフ」。

向きがあって、各頂点から出る辺が1本のときは [各頂点から辺が1本のグラフ](functional_graph.md)。

## 考える手順

1. 次数が 1 の頂点を、無くなるまで取り除く。取り除くと相手の次数が 1 減るので、新しく次数 1 になった頂点も取り除く。残った頂点が閉路。
2. 閉路のそれぞれの頂点から、閉路の外へだけ進んで、「この頂点から生えた木」に印を付ける。
3. 2頂点の関係を聞かれたら、「同じ木にいるか」で場合分けする。同じ木なら道は1通り、違う木なら閉路を右回りと左回りの2通り。

## 雛形

`g` は隣接リスト。`on[v]` が 1 なら v は閉路の上。`root[v]` は、v がいる木の根（閉路の上の頂点）。

```cpp
vll deg(n), on(n, 1);
rep(v, n) deg[v] = g[v].size();
queue<ll> q;
rep(v, n) if (deg[v] == 1) q.push(v);
while (!q.empty())
{
    ll u = q.front();
    q.pop();
    on[u] = 0;
    for (ll v : g[u])
        if (on[v] && --deg[v] == 1)
            q.push(v);
}
vll root(n, -1);
rep(s, n) if (on[s])
{
    root[s] = s;
    vll st = {s};
    while (!st.empty())
    {
        ll u = st.back();
        st.pob();
        for (ll v : g[u])
            if (!on[v] && root[v] == -1)
            {
                root[v] = s;
                st.pub(v);
            }
    }
}
```

- 全体で O(N)。
- 閉路の頂点を並んでいる順に取り出すなら、閉路の上の頂点を1つ選び、`on` が 1 の隣へ、来た頂点に戻らないように進む。

## 例題

- [ABC266 F Well-defined Path Queries on a Namori](https://atcoder.jp/contests/abc266/tasks/abc266_f)：`root[x] == root[y]` なら Yes
