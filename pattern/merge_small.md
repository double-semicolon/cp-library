---
title: 小さいほうを大きいほうに移す
level: E
area: query
words: [箱の中身を全部別の箱に移す, 2つの集まりを1つにまとめる, 種類数を答える, マージテク, set を合併, 部分木の中の種類数, small to large, データ構造をマージ, ボールを移す]
---

# 小さいほうを大きいほうに移す

2つの集まりを1つにまとめる操作を何度もするとき、毎回「要素が少ないほうの中身を、多いほうへ移す」と決めておく。1つの要素が移される回数は log N 回以下になるので、全体で O(N log N) 回の移動で済む。

## 兆候

- 「箱 a の中身を全部、箱 b に移す」をくり返し、そのたびに箱 b の種類数などを答える。
- グループをつなぎながら、グループごとの `set` や `map` を持ちたい（[Union-Find](../src/graph/uf.md) の「グループごとに集計するとき」）。

## 考える手順

1. a の中身を b に移すとき、a のほうが多ければ、先に a と b の中身を丸ごと入れ替える。`swap` は一瞬で終わる。
2. 少ないほうの要素を1つずつ、多いほうへ入れる。
3. 移したあと、元のほうを空にする。

## 雛形

`box[i]` が箱 i に入っている値の集まり。箱 a の中身を全部、箱 b に移す。

```cpp
if (box[a].size() > box[b].size())
    swap(box[a], box[b]);
for (ll x : box[a]) box[b].insert(x);
box[a].clear();
```

- `box` は `vector<set<ll>>`。個数も要るなら `vector<map<ll, ll>>` にして、`box[b][x] += c;` で足す。
- 入れ替えているので、「箱の番号」と「中身」の対応は保たれる（a が空、b が全部、になる）。
- a と b が同じときは、中身が消えてしまう。同じ箱が指定されうるなら、先に `if (a == b)` で分けて何もしない。
- 箱ごとに別の集計（合計、一番多い値など）も持っているなら、それも一緒に `swap` する。

## 木の上で使う：部分木ごとの集まり

「頂点 v の部分木に、色は何種類あるか」を全部の頂点について求める。子の集まりを親の集まりへ、小さいほうを大きいほうに移しながらまとめていく。`t` は [根付き木](../src/graph/tree.md)、`c[v]` は頂点 v の色。

```cpp
vector<set<ll>> box(n);
vll ans(n);
for (ll i = (ll)t.ord.size() - 1; i >= 0; i--)
{
    ll v = t.ord[i], p = t.par[v];
    box[v].insert(c[v]);
    ans[v] = box[v].size();
    if (p == -1)
        continue;
    if (box[v].size() > box[p].size())
        swap(box[v], box[p]);
    for (ll x : box[v]) box[p].insert(x);
    box[v].clear();
}
```

- `t.ord` を後ろから見ると、子が必ず親より先に出てくる。v を見る時点で、v の子孫は全部 `box[v]` に入っている。
- 答えは、親へ移す前に記録する。移したあとの `box[v]` は空になる。
- 全体で O(N log^2 N)。

## 例題

- [ABC329 F Colored Ball](https://atcoder.jp/contests/abc329/tasks/abc329_f)：雛形そのまま。移したあと `box[b].size()` を出力
