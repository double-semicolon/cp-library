---
title: 重み付き Union-Find
status: 検証済み
level: E
words: [差, 矛盾, 相対的な位置, A_y - A_x = d, ポテンシャル, Weighted UnionFind, 重み付きUF, ポテンシャル付き Union-Find, Weighted Union-Find, 差の制約]
---

# 重み付き Union-Find

「y の値は x の値より w 大きい」という情報を足していき、情報どうしが矛盾しないか、2つの値の差はいくつかを答える。値そのものは分からなくてよい。

コード: [wuf.h](wuf.h)

## 使う兆候

- 「A_y − A_x = d」「人 R は人 L より D だけ右にいる」のような、2つの間の差の情報がたくさん与えられる。
- 聞かれるのは、全部の情報が矛盾しないか、矛盾しない情報だけ採用するとどれが残るか、ある2つの差はいくつか。

## 使い方

最初に1回書く。

```cpp
#include "graph/wuf.h"

WUF uf(n);
```

情報やクエリごとに、必要なものを呼ぶ。

```cpp
bool ok = uf.unite(x, y, w);
bool f = uf.same(x, y);
ll d = uf.diff(x, y);
```

- `uf.unite(x, y, w)`：「y の値 − x の値 = w」を覚えさせる。今までの情報と矛盾するなら false を返し、何も覚えない。矛盾しなければ true（すでに分かっていた内容と同じ情報でも true）。
- 引く向きに注意する。「x は y より w 大きい」なら `uf.unite(y, x, w)`。
- `uf.same(x, y)`：x と y の差が決まっているか。
- `uf.diff(x, y)`：y の値 − x の値。`same` が true のときだけ使える。
- `uf.weight(v)`：v の値 − 「v のグループの代表の値」。条件を満たす値を1組出力する問題では、全部 `unite` したあとの `uf.weight(v)` をそのまま v の値として出せる（[ABC373 D Hidden Weights](https://atcoder.jp/contests/abc373/tasks/abc373_d)）。
- `uf.size(v)` は [Union-Find](uf.md) と同じ。グループの個数（`cnt`）は持っていない。
- 計算量は、作るのが O(N)、ほかはどれも1回ほぼ O(1)。

検証: [test/graph/uf_test.cpp](../../test/graph/uf_test.cpp)（愚直と突き合わせ）
