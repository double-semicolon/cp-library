---
title: 値ごとに位置を並べて二分探索
level: E
area: seq
words: [区間の中に X は何個, L番目からR番目に含まれる X の個数, 次に X が出る位置, 部分木の中で深さが D の頂点の個数, lower_bound, 出現位置, 色ごとの位置]
---

# 値ごとに位置を並べて二分探索

値 x ごとに「x が出てくる位置」を小さい順に並べた列を作っておく。「区間の中に x は何個あるか」「位置 p 以降で次に x が出るのはどこか」に、二分探索で答えられる。

## 兆候

- クエリが「区間」と「値（種類）」の2つで決まる。「L 番目から R 番目の中に X は何個」。
- 値の種類が多く、種類ごとに累積和を作ると N × 種類数 になって足りない。
- 木で「v の部分木の中に、深さが d の頂点は何個」。部分木は区間に直せるので、同じ形になる（[根付き木](../src/graph/tree.md) の「部分木への操作を区間にする」）。

## 考える手順

1. `pos[x]` に、値が x である位置を前から順に入れる。前から入れれば、並べ替えなくても小さい順になっている。
2. 区間 `[l, r)` の中の x の個数は、「`pos[x]` の中で r 未満のものの個数」から「l 未満のものの個数」を引いたもの。
3. 列の長さは全部合わせて N なので、メモリは O(N)。問い1回は O(log N)。

## 雛形

値は 0 以上 m 未満。

```cpp
vvll pos(m);
rep(i, n) pos[a[i]].pub(i);
auto cnt = [&](ll x, ll l, ll r) -> ll
{
    return lower_bound(all(pos[x]), r) - lower_bound(all(pos[x]), l);
};
```

- `cnt(x, l, r)`：a の `[l, r)` の中にある x の個数。
- `-> ll` は消さない。消すと、手元ではコンパイルできるのに AtCoder ではコンパイルエラーになる書き方（`max(ans, cnt(x, l, r))` など）ができてしまう。
- 位置 p 以降で最初に x が出る位置は、`auto it = lower_bound(all(pos[x]), p);` の `*it`。`it == pos[x].end()` なら、もう出てこない。位置 p より前で最後に x が出る位置は、`it != pos[x].begin()` のとき `*prev(it)`。
- 値が大きいときは `map<ll, vll> pos;` にする。

## 例題

- [ABC248 D Range Count Query](https://atcoder.jp/contests/abc248/tasks/abc248_d)：雛形そのまま
- [ABC202 E Count Descendants](https://atcoder.jp/contests/abc202/tasks/abc202_e)：`pos[深さ]` に `t.in[u]` を入れる（`t.ord` の順に入れれば小さい順になる）。答えは `cnt(d, t.in[v], t.out[v])`
