---
title: 重み付き Union-Find
status: 検証済み
level: E
words: [差, 矛盾, 相対的な位置, A_y - A_x = d, ポテンシャル, Weighted UnionFind, 重み付きUF, ポテンシャル付き Union-Find, Weighted Union-Find, 差の制約, xor の条件, A_x xor A_y = w, 同じか違うか, 偶奇の条件, XUF]
---

# 重み付き Union-Find

「y の値は x の値より w 大きい」という情報を足していき、情報どうしが矛盾しないか、2つの値の差はいくつかを答える。値そのものは分からなくてよい。差の代わりに xor の情報（「同じ・違う」を含む）を扱う `XUF` も入っている。

コード: [wuf.h](wuf.h)

## 使う兆候

- 「A_y − A_x = d」「人 R は人 L より D だけ右にいる」のような、2つの間の差の情報がたくさん与えられる。
- 聞かれるのは、全部の情報が矛盾しないか、矛盾しない情報だけ採用するとどれが残るか、ある2つの差はいくつか。
- 「A_x xor A_y = w」「x と y は同じ」「x と y は違う」のような情報（下の「xor の条件」）。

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

## xor の条件、「同じ・違う」の条件

「x の値 xor y の値 = w」の形の情報は、同じファイルにある `XUF` を使う。呼び方も計算量も `WUF` と同じ。

```cpp
XUF uf(n);
bool ok = uf.unite(x, y, w);
bool f = uf.same(x, y);
ll d = uf.diff(x, y);
```

- `uf.unite(x, y, w)`：「x の値 xor y の値 = w」を覚えさせる。矛盾するなら false を返し、何も覚えない。x と y はどちらを先に書いても同じ。
- `uf.diff(x, y)`：x の値 xor y の値。`same` が true のときだけ使える。
- `uf.weight(v)`：v の値 xor 「v のグループの代表の値」。
- 「x と y は同じ」は w = 0、「x と y は違う」は w = 1 で入れる。
- 「違う」を `WUF` に w = 1 で入れてはいけない。`unite(0, 1, 1)` のあとの `unite(1, 0, 1)` が、+1 と −1 の食い違いで false になる。

条件を満たす 0 以上の値のうち、合計が最小のものを作る（[ABC396 E Min of Restricted Sum](https://atcoder.jp/contests/abc396/tasks/abc396_e)）。グループごと・ビットごとに、`weight` のそのビットが 1 の頂点のほうが多ければ、代表のそのビットを 1 にする（全員のそのビットが反転する）。

```cpp
vvll gs(n);
rep(v, n) gs[uf.root(v)].pub(v);
vll val(n);
rep(r, n)
{
    ll x = 0;
    rep(k, 30)
    {
        ll c = 0;
        for (ll v : gs[r]) c += uf.weight(v) >> k & 1;
        if (2 * c > (ll)gs[r].size())
            x |= 1LL << k;
    }
    for (ll v : gs[r]) val[v] = uf.weight(v) ^ x;
}
```

- `val[v]` が v の値。`30` は値のビット数に合わせる。O(N × ビット数)。

## 例題

- [ABC087 D People on a Line](https://atcoder.jp/contests/abc087/tasks/arc090_b)：`uf.unite(l, r, d)` が1回でも false なら No
- [ABC328 F Good Set Query](https://atcoder.jp/contests/abc328/tasks/abc328_f)：X_a − X_b = d なので `uf.unite(b, a, d)`。true を返した番号だけを出力する

検証: [test/graph/uf_test.cpp](../../test/graph/uf_test.cpp)（愚直と突き合わせ。`XUF` は、値の決め方を全部試す愚直と）
