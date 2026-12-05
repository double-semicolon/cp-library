---
title: 状態を頂点にする
level: E
words: [K回まで, ちょうど3回ずつ, 残り回数, スイッチ, 鍵を持っている, 拡張ダイクストラ, 頂点倍化]
---

# 状態を頂点にする

「今いる頂点」だけでは次にできることが決まらないとき、足りない情報を頂点に付け足して、(頂点, 情報) の組を新しい頂点にする。あとは普通の最短路になる。

## 兆候

- 「〜は K 回まで使える」「3回ずつ進む」「スイッチを押すと通れる辺が入れ替わる」「所持金で払う」のように、移動のルールが今までの経過で変わる。
- 付け足す情報の種類が少ない（数個から数千個）。

## 考える手順

1. 同じ頂点にいても、何が違えば次の動きや答えが変わるかを書き出す（残り回数、何歩目かを 3 で割った余り、スイッチの状態、持っている金額）。これが付け足す情報。
2. 情報が K 通りなら、新しい頂点は N × K 個。(v, k) の番号を `v * K + k` にする。
3. 元の辺1本ごとに、「どの情報のとき通れて、通ると情報がどう変わるか」を見て、新しい辺を張る。頂点を動かずに情報だけ変える操作（両替、スイッチを押す）も辺にする。
4. 辺の重みに合わせて [BFS](../src/graph/bfs.md)・[01-BFS](../src/graph/bfs01.md)・[ダイクストラ法](../src/graph/dijkstra.md) を、そのまま呼ぶ。
5. 答えは、ゴールの頂点の、条件に合う情報の中での最小。
6. 頂点 N × K 個、辺 M × K 本程度になる。これで間に合うか確かめる。

## 雛形

「ちょうど3回ずつ進む」の例（[ABC132 E](https://atcoder.jp/contests/abc132/tasks/abc132_e)）。情報は「何回進んだかを 3 で割った余り」。

```cpp
ll K = 3;
auto id = [&](ll v, ll k) { return v * K + k; };
vvll g(n * K);
rep(i, m)
{
    ll a, b;
    cin >> a >> b;
    a--, b--;
    rep(k, K) g[id(a, k)].pub(id(b, (k + 1) % K));
}
vll d = bfs(g, {id(s, 0)});
ll ans = d[id(t, 0)];
```

`ans` は進んだ回数（行けなければ -1）なので、この問題の答えは `ans / 3`。

## 落とし穴

- 情報の種類が多すぎて間に合わないときは、上限で切れないか考える。[ABC164 E Two Currencies](https://atcoder.jp/contests/abc164/tasks/abc164_e) の所持金は 10^9 まであるが、運賃は1回 50 以下で辺は多くても 49 本しか通らないので、2450 枚を超えるぶんは 2450 枚と同じに扱える。

## 例題

- [ABC132 E Hopscotch Addict](https://atcoder.jp/contests/abc132/tasks/abc132_e)：雛形そのまま
- [ABC164 E Two Currencies](https://atcoder.jp/contests/abc164/tasks/abc164_e)：(都市, 銀貨の枚数)。両替は、都市を動かず枚数だけ増える辺
- [ABC277 E Crystal Switches](https://atcoder.jp/contests/abc277/tasks/abc277_e)：(頂点, スイッチを押した回数の偶奇)。移動は 1、スイッチは 0 なので 01-BFS
- [ABC224 D 8 Puzzle on Graph](https://atcoder.jp/contests/abc224/tasks/abc224_d)：駒の配置そのものが頂点。番号を付けにくいので、配置を文字列にして `map<string, ll>` に回数を持ち、BFS を直接書く
