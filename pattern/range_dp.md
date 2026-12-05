---
title: DP の遷移が区間
level: E
area: dp
words: [DPの高速化, 遷移元が区間, 差がK以下, 累積和DP, セグ木DP, 累積和で高速化, 直前との差が D 以下]
---

# DP の遷移が区間

`dp[i]` を求めるのに連続した範囲の dp の和・最大・最小が要るとき、その集計を累積和か [SegTree](../src/ds/segtree.md) に任せて、遷移1回を O(1)〜O(log N) にする。

## 兆候

- 素直な DP が O(N²) や O(NK) で間に合わず、内側のループが「連続した範囲を全部見る」形になっている。
- 「直前に選んだ要素との差が D 以下」。位置では連続していなくても、値を添字にすると連続した範囲になる。

## 考える手順

1. 素直な DP を書き、内側のループが添字の連続範囲かを見る。位置で連続でなければ、値を添字にして連続にならないか試す。
2. 集計が和で、dp を添字の小さい順に埋める → dp の累積和を一緒に更新していく。
3. 集計が最大・最小、または埋める順が添字順でない → `SegTree<M_Max>` などに dp を載せる。
4. 集計が最大・最小で、範囲が「直前の K 個」のように幅が決まっていて、log も付けられない → [幅 K の窓の最小値](slide_min.md)。
5. 移る元が連続した範囲ではなく、「ある値と等しいもの」か「それ以外の全部」→ dp の和を値ごとに `map` で持つ（3つ目の雛形）。

## 雛形

累積和。`dp[i]` は `dp[i - k] 〜 dp[i - 1]` の和。

```cpp
vll dp(n + 1), s(n + 2);
dp[0] = 1, s[1] = 1;
rep(i, 1, n + 1)
{
    dp[i] = (s[i] - s[max(0LL, i - k)] + P) % P;
    s[i + 1] = (s[i] + dp[i]) % P;
}
```

- `s[i]` は、`dp[0]` から `dp[i - 1]` までの和。

セグ木。値を添字にして、直前の値との差が k 以下の最長。値は 0 以上 m 未満。

```cpp
SegTree<M_Max> seg(vll(m, 0));
rep(i, n)
{
    ll x = seg.prod(max(0LL, a[i] - k), min(m, a[i] + k + 1)) + 1;
    seg.chop(a[i], x);
}
ll ans = seg.all_prod();
```

移る元が「ある値と等しいもの以外の全部」のとき。dp の和を、全体と、値ごと（`map`）の両方で持ち、全体から引く。下は、列 a をいくつかの連続した部分に切り分ける方法のうち、和がちょうど k になる部分が1つも無いものの個数。

```cpp
map<ll, ll> by;
by[0] = 1;
ll tot = 1, s = 0, cur = 1;
rep(i, n)
{
    s += a[i];
    ll bad = by.contains(s - k) ? by[s - k] : 0;
    cur = (tot - bad + P) % P;
    by[s] = (by[s] + cur) % P;
    tot = (tot + cur) % P;
}
ll ans = cur;
```

- `by[x]` は、「そこまでの和が x になる切れ目」についての dp の和。`tot` は全部の切れ目についての和。

## 例題

- [ABC179 D Leaping Tak](https://atcoder.jp/contests/abc179/tasks/abc179_d)：累積和
- [EDPC M Candies](https://atcoder.jp/contests/dp/tasks/dp_m)：累積和。dp が2次元なので、子ども1人ごとに、前の行の累積和 s を作り直す。配れる上限が a なら `dp[j] = s[j + 1] - s[max(0LL, j - a)]`
- [ABL D Flat Subsequence](https://atcoder.jp/contests/abl/tasks/abl_d)：セグ木
- [ABC339 E Smooth Subsequence](https://atcoder.jp/contests/abc339/tasks/abc339_e)：セグ木
- [ABC370 E Avoid K Partition](https://atcoder.jp/contests/abc370/tasks/abc370_e)：3つ目の雛形そのまま
