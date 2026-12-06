---
title: Union-Find
status: 検証済み
level: C
words: [連結, つながっている, 同じグループ, 連結成分の個数, 辺を追加, 併合, 素集合, DSU, UnionFind, ユニオンファインド, Union Find, UF, 閉路ができるか, 連結成分, 連結かどうか]
---

# Union-Find

「a と b をつなぐ」を繰り返しながら、「a と b はつながっているか」「a のいるグループは何個の頂点か」に、ほぼ O(1) で答える。

コード: [uf.h](uf.h)

## 使う兆候

- 辺を足しながら、途中で何度も「つながっているか」を聞かれる。
- 連結成分の個数、各成分の大きさ。
- グラフでなくても、「同じ扱いにしてよいもの」をまとめていく（同じ値にそろえる位置どうし、など）。
- 辺を重みの小さい順に足していく（全体をつなぐ最小の費用、「重み x 以下の辺だけで行けるか」をたくさん聞かれる） → [軽い辺から順につなぐ（最小全域木）](../../pattern/mst.md)、[クエリ先読み](../../pattern/offline_query.md)
- 区間をまとめて処理し、済んだ所を飛ばして次の未処理の位置へ進む → [処理済みを飛ばして次へ](../../pattern/uf_skip.md)

## 使えないとき

- 辺を消す操作がある → [逆から読んで追加にする](../../pattern/uf_reverse.md)
- つなぐだけでなく「a は b より 3 大きい」のような差も覚えたい → [重み付き Union-Find](wuf.md)
- 距離が欲しい → [BFS](bfs.md)

## 使い方

最初に1回書く。

```cpp
#include "graph/uf.h"

UF uf(n);
```

頂点は 0 から n - 1 の n 個で、全部ばらばらの状態から始まる。

辺やクエリごとに、必要なものを呼ぶ。

```cpp
uf.unite(a, b);
bool f = uf.same(a, b);
ll s = uf.size(a);
ll c = uf.cnt;
ll r = uf.root(a);
```

- `uf.unite(a, b)`：a のグループと b のグループを1つにする。別々だったものをつないだら true、もともと同じグループなら false を返す。false は「この辺を足すと閉路ができる」と同じ意味。
- `uf.same(a, b)`：同じグループか。
- `uf.size(a)`：a のいるグループの頂点数。
- `uf.cnt`：今のグループの個数。かっこは付けない。
- `uf.root(a)`：a のいるグループの代表の頂点番号。同じグループの頂点は同じ値を返す。`unite` のたびに変わりうる。
- 計算量は、作るのが O(N)、ほかはどれも1回ほぼ O(1)。
- 問題文の頂点番号が1始まりなら、読んだ直後に `a--, b--;` とする。1始まりのまま `UF uf(n + 1);` で使うなら、`uf.cnt` は、使っていない頂点 0 のぶん 1 多い。
- マス目の (i, j) は `i * w + j` を頂点番号にする（`UF uf(h * w);`）。

## グループごとに集計するとき

全部つなぎ終わってから集計すれば足りるなら、`root` を添字にして数える。たとえばグループごとの辺の本数（[ABC292 D Unicyclic Components](https://atcoder.jp/contests/abc292/tasks/abc292_d)）。

```cpp
vll ec(n, 0);
rep(i, m) ec[uf.root(a[i])]++;
```

`ec[uf.root(v)]` が、v のいるグループの辺の本数。グループごとの頂点の一覧も同じ形で作れる。

```cpp
vvll gs(n);
rep(i, n) gs[uf.root(i)].pub(i);
```

つなぐ途中でも値を見たいときは、代表の番号を添字にした配列 `val` を自分で持ち、つなぐたびに合わせる。

```cpp
a = uf.root(a), b = uf.root(b);
if (a != b)
{
    uf.unite(a, b);
    ll r = uf.root(a), o = r == a ? b : a;
    val[r] += val[o];
}
```

- つないだあと、a と b のどちらが代表に残るかは決まっていない（頂点の多いほうが残る）。だから `root` を取り直し、残ったほう r に、消えたほう o の値を足す。
- v のいるグループの値は `val[uf.root(v)]`。
- 値が `map` や `vector` のときも同じ形で、o の中身を r へ移す。頂点の多いほうが残るので、移す回数は全部合わせても O(N log N) で済む（[ABC183 F Confluence](https://atcoder.jp/contests/abc183/tasks/abc183_f)、[ABC372 E K-th Largest Connected Components](https://atcoder.jp/contests/abc372/tasks/abc372_e)）。考え方は [小さいほうを大きいほうに移す](../../pattern/merge_small.md)。

検証: [test/graph/uf_test.cpp](../../test/graph/uf_test.cpp)（愚直と突き合わせ）
