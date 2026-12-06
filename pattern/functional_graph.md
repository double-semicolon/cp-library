---
title: 各頂点から辺が1本のグラフ
level: E
area: graph
words: [各頂点から出る辺はちょうど1本, i から A_i へ, N頂点N辺, 閉路, サイクル, 嫌いな人, 指名, なもりグラフ, functional graph, 出次数 1]
---

# 各頂点から辺が1本のグラフ

どの頂点からも、出ていく辺がちょうど1本あるグラフ（i → A_i）。どこから出発しても、進み続けると必ず閉路に入り、あとはそこを回り続ける。つながっているかたまり1つにつき、閉路はちょうど1つある。

## 兆候

- 入力が「長さ N の列 A（1 ≤ A_i ≤ N）」で、「i から A_i へ移る」「i は A_i を指名する」という形。
- 「くり返すとどうなるか」「自分に戻ってこられるか」。
- 「i は A_i より先」のような条件が1人1つずつあり、全部は守れないので、破るぶんの損を最小にする。

向きの無い「N 頂点 N 辺の連結なグラフ」は [頂点と辺が同じ数の連結グラフ（閉路が1つ）](namori.md)。

## 考える手順

1. 閉路を全部取り出す（下の雛形）。O(N)。
2. 問われていることを、「閉路の上」と「閉路に入るまでの道」に分けて考える。
   - 閉路の上の頂点は、進み続けると自分に戻ってくる。閉路の外の頂点は、一度出たら戻ってこない。
   - 閉路の外の頂点は、閉路に向かって流れ込む木の形になっている。
   - 条件が辺になっているとき、閉路の辺を全部守ることはできない。逆に、閉路ごとに1本だけ破れば、残りは全部守れる。だから、閉路ごとに一番損の小さい辺を破る。
3. K 回進んだ先だけが欲しいなら [ダブリング](../src/graph/doubling.md)。A が 1 から N の並べ替えなら、全部の頂点が閉路の上にある（[順列を輪に分ける](perm_cycle.md)）。

## 雛形

`to[v]` が v の行き先（0 始まり）。

```cpp
vll st(n, 0), on(n, 0), ord;
vvll cyc;
rep(s, n)
{
    if (st[s])
        continue;
    vll path;
    ll v = s;
    while (st[v] == 0)
    {
        st[v] = 1;
        path.pub(v);
        v = to[v];
    }
    if (st[v] == 1)
    {
        vll c(find(all(path), v), path.end());
        for (ll u : c) on[u] = 1;
        cyc.pub(c);
    }
    reverse(all(path));
    for (ll u : path)
    {
        st[u] = 2;
        ord.pub(u);
    }
}
```

- `cyc`：閉路の一覧。それぞれ、閉路の頂点を進む順に並べたもの。
- `on[v]`：v が閉路の上にあれば 1。
- `ord`：全部の頂点を並べたもの。閉路の外の頂点は、必ず自分の行き先より後ろに出てくる。
- `st[v]`：0 はまだ見ていない、1 は今たどっている道の上、2 は調べ終わり。たどった先が 1 の頂点なら、新しい閉路が見つかったということ。

閉路の外の頂点に、閉路の側から順に値を配るときは `ord` の順に見る。次の例は、`val[v]` が「v から進み続けたときに通る頂点の個数（v 自身を含む）」。

```cpp
vll val(n, 0);
for (auto &c : cyc)
    for (ll u : c) val[u] = c.size();
for (ll u : ord)
    if (!on[u])
        val[u] = val[to[u]] + 1;
```

## 例題

- [ABC311 C Find it!](https://atcoder.jp/contests/abc311/tasks/abc311_c)：`cyc[0]` を出力
- [ABC296 E Transition Game](https://atcoder.jp/contests/abc296/tasks/abc296_e)：閉路の上にある頂点の個数
- [ABC256 E Takahashi's Anguish](https://atcoder.jp/contests/abc256/tasks/abc256_e)：手順 2 の3つ目。閉路ごとに、辺 v → `to[v]` の損の最小を足す
- [ABC357 E Reachability in Functional Graph](https://atcoder.jp/contests/abc357/tasks/abc357_e)：2つ目の雛形の `val` の合計
