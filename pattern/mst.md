---
title: 軽い辺から順につなぐ（最小全域木）
level: E
area: graph
words: [全部をつなぐ最小コスト, 最小全域木, 連結を保ったまま辺を取り除く, クラスカル法, Kruskal, MST, 連結のまま取り除く, 道の上の最大の辺, 最大全域木, 完全グラフ]
---

# 軽い辺から順につなぐ（最小全域木）

全部の頂点をつなぐのに必要な辺を、合計が最小になるように選ぶ。辺を重みの小さい順に見て、まだつながっていない2点を結ぶ辺だけ採用する。

## 兆候

- 「全部の頂点を行き来できるようにする最小コスト」。
- 「連結を保ったまま辺を取り除く。取り除いて得られる合計を最大にする」（残す辺の合計を最小にする、と読む）。

## 使えないとき

- 小さくしたいのが「選んだ辺の合計」ではなく、「ある頂点からの距離」やその合計。[ダイクストラ法](../src/graph/dijkstra.md) の `prev` で、残す辺を決める（[ABC252 E Road Reduction](https://atcoder.jp/contests/abc252/tasks/abc252_e)）。

## 考える手順

1. 辺を重みの小さい順に並べる。
2. [Union-Find](../src/graph/uf.md) で、両端が別のグループならつないで採用し、同じグループなら捨てる。
3. 計算量は O(M log M)。辺が N^2 本あって多すぎるときは、候補の辺を先に絞る。

## 雛形

```cpp
vector<array<ll, 3>> es(m);
for (auto &[c, a, b] : es)
{
    cin >> a >> b >> c;
    a--, b--;
}
sort(all(es));
UF uf(n);
ll res = 0;
for (auto [c, a, b] : es)
    if (uf.unite(a, b))
        res += c;
```

- `res`：採用した辺の重みの合計。
- 終わったあと `uf.cnt > 1` なら、全部はつながらない。
- 合計を最大にしたいときは、`sort(all(es));` を `sort(rall(es));` にして重い順に見る。

## よくある変形

- 捨てた辺に意味がある。[ABC218 E Destruction](https://atcoder.jp/contests/abc218/tasks/abc218_e) は取り除く辺の合計を最大にする問題で、雛形で `unite` が false だった辺のうち、重みが正のものの合計が答え。
- 「この辺を足したら、最小全域木に入るか」をたくさん聞かれる。[ABC235 E MST + 1](https://atcoder.jp/contests/abc235/tasks/abc235_e) は、質問の辺も元の辺と一緒に重み順に並べ、質問の辺は `same` を見るだけでつながない。
- 辺が多すぎる。[ABC065 D Built?](https://atcoder.jp/contests/abc065/tasks/arc076_b) は、x の順で隣り合う2点と、y の順で隣り合う2点の辺だけを候補にすれば足りる。 重みが gcd(A_i, A_j) で合計を最大にするなら、d を大きい順に見て、A が d の倍数である頂点を1本の鎖につなぐ（`unite` が true になった回数 × d を足す。gcd が d より大きい組は、もう先につながっている。[倍数をまとめて回す](harmonic.md)、[ABC469 F GCD Maximum Spanning Tree](https://atcoder.jp/contests/abc469/tasks/abc469_f)）。
- 木の全部の2頂点について、道の上の辺の重みの最大を合計する。辺を軽い順に Union-Find でつなぐと、重み w の辺をつなぐ瞬間に初めてつながる組は、どれも最大が w。つなぐ直前の `uf.size(u) * uf.size(v) * w` を足していく（[ABC214 D Sum of Maximum Weights](https://atcoder.jp/contests/abc214/tasks/abc214_d)）。

## 例題

- [ABC282 E Choose Two and Eat One](https://atcoder.jp/contests/abc282/tasks/abc282_e)：全部の2個の組に辺を張り、合計が最大になるようにつなぐ
