---
title: メモ化再帰
level: D
area: dp
words: [f(N) = f(N/2) + f(N/3), 再帰的に定義される, N が 10^18, 同じ計算を何度もする, map に覚える]
---

# メモ化再帰

「大きい値の答えが、小さい値の答えから決まる」式をそのまま関数にして、一度計算した答えを `map` に覚えておく。

## 兆候

- 答えが、より小さい値についての同じ問いの答えから決まる（f(N) が f(N ÷ 2) や f(N ÷ 3) で書ける）。
- N は 10^18 まであるが、割り算で一気に小さくなるので、実際に出てくる値の種類は少ない。
- DP にしたいが、使う状態が飛び飛びで、配列の添字にできない。

## 考える手順

1. 式をそのまま再帰の関数にする。
2. 計算した答えを `map` に入れ、同じ値で2回目に呼ばれたら、それを返す。
3. 出てくる値の種類を見積もる。N を 2 や 3 で割っていくだけなら、数千個以下。

## 雛形

f(0) = 1、f(x) = f(x ÷ 2) + f(x ÷ 3)（割り算は切り捨て）のときの f(n)。

```cpp
map<ll, ll> memo;
auto f = [&](auto &&f, ll x) -> ll
{
    if (x == 0)
        return 1;
    if (memo.count(x))
        return memo[x];
    return memo[x] = f(f, x / 2) + f(f, x / 3);
};
ll ans = f(f, n);
```

- 自分自身を呼ぶラムダは、1つ目の引数を `auto &&f` にして、呼ぶときも `f(f, …)` と自分を渡す。
- 状態が2つ以上あるときは、`map<pll, ll> memo;` にして `memo[{x, y}]` と書く。

## 落とし穴

- 再帰が深くなる形（f(x) が f(x − 1) を呼ぶ）は、10^5 段を超えるあたりから手元で落ちることがある。その形は、小さいほうから順にループで埋める DP にする。

## 例題

- [ABC275 D Yet Another Recursive Function](https://atcoder.jp/contests/abc275/tasks/abc275_d)：雛形そのまま
- [ABC340 C Divide and Divide](https://atcoder.jp/contests/abc340/tasks/abc340_c)：f(1) = 0、f(x) = x + f(x ÷ 2 の切り捨て) + f(x ÷ 2 の切り上げ)
