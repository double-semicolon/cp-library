---
title: ナップサック
level: D
area: dp
words: [選ぶか選ばないか, 重さの合計がW以下, 価値の合計を最大, 合計をちょうどXにできるか, 部分和, 何個でも選べる, ナップザック, knapsack, 部分和問題, ちょうど払う, 戻す DP]
---

# ナップサック

品物を1つずつ「選ぶ／選ばない」と決めていき、「ここまでの重さの合計」を添字にして価値の最大を持つ。

## 兆候

- 品物ごとに重さと価値があり、重さの合計に上限がある。
- 「いくつか選んで、合計をちょうど X にできるか／何通りか」。
- 品物の数 × 重さの上限（または価値の合計）が 10^7 から 10^8 に収まる。

## 考える手順

どの形かを決める。

| 形 | 添字と値 | 内側のループの向き |
|---|---|---|
| 各品物は1個まで | `dp[j]`：重さの合計が j 以下での価値の最大 | j を大きいほうから |
| 同じ品物を何個でも選べる | 同じ | j を小さいほうから |
| 重さの上限が大きく（10^9）、価値の合計が小さい | `dp[j]`：価値の合計をちょうど j にする重さの最小 | j を大きいほうから |
| 合計をちょうど X にできるか・何通りか | `dp[j]`：合計がちょうど j の作り方（できるか、通り数） | j を大きいほうから |

「重さの合計がちょうど j」での最大にしたいときは、最初を `dp[0] = 0`、ほかを `-INF` にする（`-INF` のままの j は作れない）。
## 雛形

各品物は1個まで。`w[i]` が重さ、`v[i]` が価値、`W` が重さの上限。

```cpp
vll dp(W + 1, 0);
rep(i, n)
    for (ll j = W; j >= w[i]; j--)
        chmax(dp[j], dp[j - w[i]] + v[i]);
ll ans = dp[W];
```

何個でも選べるなら、内側の `for` を `rep(j, w[i], W + 1)` に変える。

重さの上限が大きいとき。価値の合計を添字にする。

```cpp
ll V = 0;
rep(i, n) V += v[i];
vll dp(V + 1, INF);
dp[0] = 0;
rep(i, n)
    for (ll j = V; j >= v[i]; j--)
        chmin(dp[j], dp[j - v[i]] + w[i]);
ll ans = 0;
rep(j, V + 1) if (dp[j] <= W) ans = j;
```

## 品物を取り消す（何通りかを数える DP のとき）

`dp[j]` が「合計がちょうど j になる選び方の数」（P で割った余り）のとき、重さ w の品物を足すのも、取り消すのも O(X) でできる。X は合計の上限。

```cpp
auto add = [&](ll w)
{
    for (ll j = X; j >= w; j--) dp[j] = (dp[j] + dp[j - w]) % P;
};
auto del = [&](ll w)
{
    rep(j, w, X + 1) dp[j] = (dp[j] - dp[j - w] + P) % P;
};
```

- 最初は `vll dp(X + 1, 0); dp[0] = 1;`。
- `del` は `add` のちょうど逆。ループの向きも逆になる。
- 最大値や「できるか」の DP は、この方法では取り消せない。

## 落とし穴

- 内側のループの向きを逆にすると、「1個まで」のつもりが同じ品物を何回も使ってしまう（またはその逆）。大きいほうから回すと、`dp[j - w[i]]` はまだこの品物を使う前の値のまま。小さいほうから回すと、もうこの品物を使った後の値になっている。

## 例題

- [EDPC D Knapsack 1](https://atcoder.jp/contests/dp/tasks/dp_d)：1つ目の雛形そのまま
- [EDPC E Knapsack 2](https://atcoder.jp/contests/dp/tasks/dp_e)：2つ目の雛形そのまま
- [ABC153 E Crested Ibis vs Monster](https://atcoder.jp/contests/abc153/tasks/abc153_e)：何個でも選べる形。体力は H を超えて減らしてよいので、`dp[j]` を「体力を j 以上減らすのに要る魔力の最小」にする。`dp[0] = 0`、ほかは INF から始めて、`rep(i, n) rep(j, 1, H + 1) chmin(dp[j], dp[max(j - a[i], 0LL)] + b[i]);`
- [ABC204 D Cooking](https://atcoder.jp/contests/abc204/tasks/abc204_d)：合計をちょうど j にできるか。全体の半分以上で作れる最小の合計を探す
- [ABC321 F #(subset sum = K) with Add and Erase](https://atcoder.jp/contests/abc321/tasks/abc321_f)：「品物を取り消す」の `add` と `del` そのまま
