---
title: 軽い辺から順につなぐ（最小全域木）
level: E
area: graph
words: [全部をつなぐ最小コスト, 最小全域木, 連結を保ったまま辺を取り除く, クラスカル法, Kruskal, MST, 連結のまま取り除く, 道の上の最大の辺, 最大全域木, 完全グラフ, 通れる高さ 最大, 2 点が初めてつながる, 以上だけを通って行ける, 通る高さの最小を最大に, 並列二分探索, 2 点の組が Q 個]
---

# 軽い辺から順につなぐ（最小全域木）

全部の頂点をつなぐのに必要な辺を、合計が最小になるように選ぶ。辺を重みの小さい順に見て、まだつながっていない2点を結ぶ辺だけ採用する。

## 兆候

- 「全部の頂点を行き来できるようにする最小コスト」。
- 「連結を保ったまま辺を取り除く。取り除いて得られる合計を最大にする」（残す辺の合計を最小にする、と読む）。
- 「重みが M 以上の所だけを通って行き来できる最大の M」「通る辺の最大を最小に」を、2 点の組ごとに答える。下の「2 点が初めてつながる重みを、組ごとに答える」。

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

## 雛形（2 点が初めてつながる重みを、組ごとに答える）

「重み（高さ）が M 以上の所だけを通って a から b へ行ける最大の M」「a から b への道で、通る辺の重みの最大を最小に」を、2 点の組 Q 個に答える形。辺を順に Union-Find でつないでいき、a と b が初めて同じグループになったときの辺の重みが答え。グループごとに「片方の端だけがこの中にある組の番号」を `set` で持ち、小さいほうを大きいほうへ移す。O((N + Q) log^2)。

```cpp
vector<set<ll>> qs(n);
rep(j, q) if (a[j] != b[j]) qs[a[j]].insert(j), qs[b[j]].insert(j);
vll ans(q, -1);
UF uf(n);
for (auto [w, x, y] : es)
{
    x = uf.root(x), y = uf.root(y);
    if (x == y)
        continue;
    uf.unite(x, y);
    ll p = uf.root(x), o = p ^ x ^ y;
    if (qs[p].size() < qs[o].size())
        swap(qs[p], qs[o]);
    for (ll j : qs[o])
    {
        if (qs[p].count(j))
            ans[j] = w, qs[p].erase(j);
        else
            qs[p].insert(j);
    }
    qs[o].clear();
}
```

- `es`：{重み, 端, 端} を、つなぐ順に並べた `vector<tuple<ll, ll, ll>>`。「M 以上だけを通る最大の M」なら重みの大きい順、「最大の辺を最小に」なら小さい順に、自分で並べ替えてから渡す。
- `a[j]`、`b[j]`：j 番目の組の 2 点。`ans[j]` が、初めてつながったときの辺の重み。最後までつながらない組と、`a[j] == b[j]` の組は -1 のまま。
- 頂点（マス）に高さがあり「高さ M 以上の頂点だけを通る」なら、隣り合う 2 つを「低いほうの高さ」を重みにした辺で結んで、大きい順。2 点が違えば、両端の高さもこの重みに入っている。
- `#include "graph/uf.h"` が要る。並列二分探索でも解けるが、こちらが短い。

## 例題

- [ABC282 E Choose Two and Eat One](https://atcoder.jp/contests/abc282/tasks/abc282_e)：全部の2個の組に辺を張り、合計が最大になるようにつなぐ
- [ABC394 G Dense Buildings](https://atcoder.jp/contests/abc394/tasks/abc394_g)：マス目のビルの間を、隣のビルの同じ階へ移る。通る階の最小を X にすると階段は Y + Z − 2X 回なので、X を最大にしたい。隣り合うマスを「低いほうの高さ」の辺で結んで大きい順に並べ、2つ目の雛形。答えは Y + Z − 2 × min(ans, Y, Z)（同じマスなら |Y − Z|）
