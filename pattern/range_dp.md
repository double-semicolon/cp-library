---
title: DP の遷移が区間
level: E
area: dp
words: [DPの高速化, 遷移元が区間, 差がK以下, 累積和DP, セグ木DP, 累積和で高速化, 直前との差が D 以下, 位置の差が R 以下, 距離 R 以内で低い所へ移動, 高さが D 以上低い, 移動できる回数の最大値, 区切って分ける 種類数の和, 連続する部分列に分割 種類数, K 個に分割して最大]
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
6. 条件が2つ（位置の差が R 以下、かつ値の差が D 以上）→ 値の順に dp を決め、セグ木は位置を添字にする。値が D 以上離れたものだけを、遅らせてセグ木に入れる（4つ目の雛形）。
7. 列を K 個の連続する部分列に区切って分け、部分ごとの値（種類数など）の和を最大にする → `dp[i] = max(前の段の dp[j] + (区間 [j, i) の値))`。i を 1 つ進めると「区間 `[j, i)` の値」が j の連続した範囲で同じだけ増えるなら、前の段の dp を遅延セグ木（`L_AddMax`）に載せ、区間に足して最大を取る（5つ目の雛形）。種類数は、右端を 1 つ伸ばすと、左端が「前に同じ値が出た位置」より後ろの区間だけ 1 増える。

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

条件が2つのとき。足場 i から、位置の差が r 以下で、高さが d 以上低い足場へだけ移動できるときの、移動できる回数の最大値。`h[i]` が高さ、d は 1 以上。

```cpp
vll od(n), dp(n, 0);
iota(all(od), 0);
sort(all(od), [&](ll x, ll y) { return h[x] < h[y]; });
SegTree<M_Max> seg(vll(n, -1));
ll k = 0;
for (ll i : od)
{
    for (; h[od[k]] <= h[i] - d; k++) seg.set(od[k], dp[od[k]]);
    dp[i] = seg.prod(max(0LL, i - r), min(n, i + r + 1)) + 1;
}
ll ans = *maxel(dp);
```

- `dp[i]`：i から始めて移動できる回数の最大。移動で高さは必ず下がるので、高さの小さい順に決まる。
- セグ木には、今見ている高さより d 以上低いものだけが入っている。入っていない位置は −1 なので、移れる先が無ければ `dp[i]` は 0。
- 「高さが d 以上高い所へ」なら、並べ替えを大きい順にして、条件を `h[od[k]] >= h[i] + d` にする。
- 回数の最大ではなく、i から始まる移動のしかたの数（1回も動かないのも1通り）を数えるなら、`SegTree<M_Sum> seg(vll(n, 0));` にして、`dp[i]` の行を `(seg.prod(…) + 1) % P` にする。

列 a を、ちょうど kn 個の連続する部分列（空でない）に分割するときの、部分ごとの種類数の和の最大。a の値は 0 以上 m 未満。[LazySegTree](../src/ds/lazy_segtree.md) を使う。

```cpp
vll f(n + 1, -INF);
f[0] = 0;
rep(tt, kn)
{
    LazySegTree<L_AddMax> seg(f);
    vll g(n + 1, -INF), last(m, -1);
    rep(i, n)
    {
        seg.apply(last[a[i]] + 1, i + 1, 1);
        last[a[i]] = i;
        g[i + 1] = seg.prod(0, i + 1);
    }
    f = g;
}
ll ans = f[n];
```

- `f[j]`：先頭 j 個を、今までの段の個数に分けたときの最大。セグ木の位置 j には「`f[j]` + 区間 `[j, i + 1)` の種類数」が入っている。
- `a[i]` を足すと、前に同じ値が出た位置 `last[a[i]]` より後ろから始まる区間だけ、種類数が 1 増える。
- kn は n 以下（n より大きいと分けられない）。O(K N log N)。
- 2 個に分けるだけなら、前からの種類数と後ろからの種類数を足すだけで、セグ木は要らない。

## 例題

- [ABC179 D Leaping Tak](https://atcoder.jp/contests/abc179/tasks/abc179_d)：累積和
- [EDPC M Candies](https://atcoder.jp/contests/dp/tasks/dp_m)：累積和。dp が2次元なので、子ども1人ごとに、前の行の累積和 s を作り直す。配れる上限が a なら `dp[j] = s[j + 1] - s[max(0LL, j - a)]`
- [ABL D Flat Subsequence](https://atcoder.jp/contests/abl/tasks/abl_d)：セグ木
- [ABC339 E Smooth Subsequence](https://atcoder.jp/contests/abc339/tasks/abc339_e)：セグ木
- [ABC370 E Avoid K Partition](https://atcoder.jp/contests/abc370/tasks/abc370_e)：3つ目の雛形そのまま
- [ABC408 F Athletic](https://atcoder.jp/contests/abc408/tasks/abc408_f)：位置の差が R 以下で、高さが D 以上低い足場へ移動する回数の最大。4つ目の雛形そのまま
- [ABC397 F Variety Split Hard](https://atcoder.jp/contests/abc397/tasks/abc397_f)：列を区切って 3 個に分割し、種類数の和を最大にする。5つ目の雛形で kn = 3
