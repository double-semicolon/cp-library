---
title: 区間クエリを真ん中で分けて答える（分割統治）
level: G
area: query
words: [区間のナップサック, L から R の品物, 区間ごとに DP, 分割統治, 真ん中をまたぐクエリ, 区間 クエリ DP, 区間内の品物から選ぶ]
---

# 区間クエリを真ん中で分けて答える（分割統治）

書き換えの無い区間クエリで、区間ごとに DP が要るとき。列を真ん中 m で分け、m をまたぐクエリは「m から左へ伸ばした DP」と「m から右へ伸ばした DP」を合わせて答える。またがないクエリは、左半分・右半分に渡して同じことをする。

## 兆候

- 書き換えが無く、「l 番目から r 番目の品物だけを使ったときの DP の答え」をたくさん聞かれる。先に全部読んでよい。
- DP の表が小さい（重さの上限 C が 500 くらい）。品物を1つ足すのは O(C) でできるが、外すことはできない（だから [Mo](mo.md) は使えない）。
- 左側の表と右側の表から、1つのクエリに O(C) くらいで答えられる。

## 考える手順

1. 範囲 [l, r) の真ん中を m とする。i を m − 1 から l へ動かして、[i, m) の品物での表 `dl` を作る。j を m から r へ動かして、[m, j) の品物での表 `dr` を作る。
2. ql ≤ m ≤ qr のクエリは、[ql, m) の表と [m, qr) の表を合わせて答える。ナップサックなら、重さの分け方 x を全部試す。
3. qr < m のクエリは左半分 [l, m) へ、ql > m のクエリは右半分 [m + 1, r) へ渡す。
4. 表を作るのは1段で O(N × C)、段は log N。全体 O(C (N log N + Q))。

## 雛形

例は「[ql, qr) の品物から、重さの合計が c 以下になるように選んだときの、価値の合計の最大」。`w[i]`、`v[i]` が重さと価値、`qs[i]` が {ql, qr}（`vpll`）、`qc[i]` が重さの上限、`C` は `qc` の最大、`q` はクエリの数。

```cpp
vll ans(q);
auto put = [&](vll d, ll i)
{
    for (ll x = C; x >= w[i]; x--) chmax(d[x], d[x - w[i]] + v[i]);
    return d;
};
auto rec = [&](auto &&self, ll l, ll r, vll ids) -> void
{
    if (ids.empty() || l >= r)
        return;
    ll m = (l + r) / 2;
    vvll dl(m - l + 1, vll(C + 1)), dr(r - m + 1, vll(C + 1));
    for (ll i = m - 1; i >= l; i--) dl[i - l] = put(dl[i + 1 - l], i);
    rep(j, m, r) dr[j + 1 - m] = put(dr[j - m], j);
    vll lo, hi;
    for (ll i : ids)
    {
        auto [ql, qr] = qs[i];
        if (qr < m)
            lo.pub(i);
        else if (ql > m)
            hi.pub(i);
        else
            rep(x, qc[i] + 1) chmax(ans[i], dl[ql - l][x] + dr[qr - m][qc[i] - x]);
    }
    self(self, l, m, lo);
    self(self, m + 1, r, hi);
};
vll ids(q);
iota(all(ids), 0);
rec(rec, 0, n, ids);
```

- `put(d, i)`：表 d に品物 i を足した表を返す。別の DP にするなら、ここと、合わせている行（`chmax(ans[i], ...)`）を書き換える。
- `dl[i - l]` が [i, m) の表、`dr[j - m]` が [m, j) の表。表の中身は「重さの合計が x 以下のときの最大」。
- 表は1段で (r − l + 2) × (C + 1) 個。N × C が 10^7 くらいまでなら収まる。

## 例題

- [ABC426 G Range Knapsack Query](https://atcoder.jp/contests/abc426/tasks/abc426_g)：雛形そのまま。`qs[i] = {l - 1, r}`
