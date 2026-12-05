---
title: 削除は逆から読んで追加にする
level: E
area: graph
words: [辺を取り除く, 橋が崩落, 頂点を削除, 通れなくなる, 逆順, 後ろから, クエリを逆から読む, 逆から処理, 辺の削除, Union-Find]
---

# 削除は逆から読んで追加にする

辺や頂点が消えていく問題を、最後の状態から始めて、時間を逆にたどりながら足していく問題に読み替える。[Union-Find](../src/graph/uf.md) も [ワーシャル・フロイド法](../src/graph/warshall_floyd.md) の辺の追加も、足すことはできるが、消すことはできないため。

## 兆候

- 辺や頂点を「消す」「通れなくする」操作が並び、そのたびに、つながり方や距離を聞かれる。
- 入力を全部読んでから答えてよい。

## 考える手順

1. 入力を全部読む。
2. 最後まで消されない辺だけを入れて、最後の状態を作る。
3. 操作を後ろから順に見て、「消す」を「足す」として実行する。
4. 答えを操作の番号の位置に入れておき、最後に前から出力する。
5. 答えを記録するのが、足す前か後かを確かめる。「i 番目を消した直後の答え」は、逆向きでは「i 番目を足す直前の状態」の答え。

## 雛形

辺 i を i の小さい順に消していき、消した直後の答えを毎回出す形。

```cpp
UF uf(n);
vll ans(m);
ll cur = n * (n - 1) / 2;
for (ll i = m - 1; i >= 0; i--)
{
    ans[i] = cur;
    if (uf.same(a[i], b[i]))
        continue;
    cur -= uf.size(a[i]) * uf.size(b[i]);
    uf.unite(a[i], b[i]);
}
rep(i, m) clf(ans[i]);
```

- `a[i]` と `b[i]` は辺 i の両端（0始まりに直したもの）。
- `cur` は今の状態の答え。この例では「行き来できない頂点の組の数」で、辺が1本も無いときの n * (n - 1) / 2 から始まり、別々のグループをつなぐと大きさの積だけ減る。問題に合わせるのは `cur` の初期値と更新のしかた。
- `ans[i] = cur;` を `unite` より前に書いているのが、手順 5 の「足す直前」。

## 例題

- [ABC120 D Decayed Bridges](https://atcoder.jp/contests/abc120/tasks/abc120_d)：雛形そのまま
- [ABC229 E Graph Destruction](https://atcoder.jp/contests/abc229/tasks/abc229_e)：頂点を番号の小さい順に消す。逆に、番号の大きい順に頂点を足し、自分より番号の大きい相手への辺だけつなぐ
- [ABC264 E Blackout 2](https://atcoder.jp/contests/abc264/tasks/abc264_e)：発電所を全部1つの頂点にまとめておくと、「電気が通っている都市の数」が、そのグループの大きさ − 1 で出る
- [ABC375 F Road Blocked](https://atcoder.jp/contests/abc375/tasks/abc375_f)：距離を聞かれるので、Union-Find の代わりに `wf_add_edge` を使う
