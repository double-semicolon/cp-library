---
title: 幅 K の窓の最小値を全部の位置で
level: E
area: seq
words: [連続する K 個の最小値, 連続する K 個の最大値, 幅 K の窓, 直前 K 個の中の最小, スライド最小値, deque, スライド最大値, スライディングウィンドウ, 単調キュー, 直前の K 個の最小]
---

# 幅 K の窓の最小値を全部の位置で

列の「連続する K 個」の最小値を、全部の位置について合計 O(N) で求める。

## 兆候

- 「連続する K 個の最小値（最大値）」を、全部の始まりの位置について使う。
- DP の移り方が「直前の K 個の中の最小値から」。そのままだと O(NK) で間に合わない。

1回だけ求めるなら、[セグメント木](../src/ds/segtree.md) の `prod(i, i + k)` を N 回呼んでも O(N log N) で間に合う。この雛形が要るのは、log を付けられないとき（DP の中で、行ごとにくり返すときなど）。

## 考える手順

1. 「この先、最小値になる可能性が残っている位置」だけを、`deque` に左から順に持つ。
2. 新しい要素 a[i] を入れる前に、後ろにある「a[i] 以上の要素」を全部捨てる。それらは a[i] より先に窓から出るので、もう最小値にならない。
3. 先頭が窓の外に出ていたら捨てる。
4. 先頭が、今の窓の最小値。

## 雛形

`mn[i]` が、a の [i, i + k) の最小値。

```cpp
vll mn(n - k + 1);
deque<ll> dq;
rep(i, n)
{
    while (!dq.empty() && a[dq.back()] >= a[i])
        dq.pop_back();
    dq.push_back(i);
    if (dq.front() <= i - k)
        dq.pop_front();
    if (i >= k - 1)
        mn[i - k + 1] = a[dq.front()];
}
```

- k は n 以下。
- 最大値にするなら、`>=` を `<=` に変える。
- `deque` に入れるのは値ではなく位置。窓の外に出たかどうかを位置で判定するため。

## DP の中で使う

`dp[i]` が、`c[i]` に「`dp[i - k]` から `dp[i - 1]` までの最小」を足したもの（k 個以内の手前から移ってくる）。

```cpp
vll dp(n);
deque<ll> dq;
dp[0] = c[0];
rep(i, 1, n)
{
    while (!dq.empty() && dp[dq.back()] >= dp[i - 1])
        dq.pop_back();
    dq.push_back(i - 1);
    if (dq.front() < i - k)
        dq.pop_front();
    dp[i] = dp[dq.front()] + c[i];
}
```

- `dp[i - 1]` が決まってから `deque` に入れる。k が n より大きくてもよい。

## 例題

- [ABC352 D Permutation Subsequence](https://atcoder.jp/contests/abc352/tasks/abc352_d)：値 v がある位置を pos[v] とする。pos の連続する K 個について、最大値 − 最小値の最小を求める
- [典型90 037 Don't Leave the Spice](https://atcoder.jp/contests/typical90/tasks/typical90_ak)：料理ごとに、`dp[w - R]` から `dp[w - L]` までの最大に V を足す。1つ目の雛形を最大にして（`<=`）、窓が k 個に満たない先頭の所でも `a[dq.front()]` を読む
