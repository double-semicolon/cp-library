---
title: 上のビットから順に決める
level: E
area: math
words: [AND の最大, OR の最大, xor の合計を最大, K 以下の X を選ぶ, ビットごとに決める, 上の桁から貪欲]
---

# 上のビットから順に決める

2進法では、上のビットが 1 つ立つことは、それより下のビットが全部立つことよりも大きい。だから「値を最大にする」問題は、上のビットから順に「このビットを 1 にできるか」を決めていけばよい。

## 兆候

- AND・OR・xor で作った値を最大（最小）にする。
- 「0 以上 K 以下の X を選ぶ」のように、選ぶ数に上限がある。

## 考える手順

1. 答えのビットを上から順に見る。「今までに決めたビットはそのままで、このビットも 1 にできるか」を判定し、できるなら 1 にする。
2. 判定は「必要なビットを全部持っている要素が足りるか」のような、単純な数え上げになることが多い。
3. 選ぶ数 X に「K 以下」の上限があるときは、上から決めながら、「ここまで K とぴったり同じ」「すでに K より小さい」の2つの場合の最大を持つ（[桁 DP](digit_dp.md) と同じ考え方）。すでに小さいほうは、残りのビットを自由に選べる。

## 雛形

a から k 個選んで、全部の AND を最大にする。

```cpp
ll ans = 0;
for (ll b = 59; b >= 0; b--)
{
    ll t = ans | (1LL << b), c = 0;
    for (ll x : a)
        if ((x & t) == t)
            c++;
    if (c >= k)
        ans = t;
}
```

手順 3 の形。0 以上 k 以下の X を選んで、(X xor a[i]) の合計を最大にする。`eq` が「X の上のビットが k とぴったり同じ」、`lo` が「すでに k より小さい」場合の最大。

```cpp
ll eq = 0, lo = -INF;
for (ll b = 40; b >= 0; b--)
{
    ll one = 0;
    for (ll x : a) one += x >> b & 1;
    ll g0 = one << b, g1 = (n - one) << b;
    ll nlo = lo == -INF ? -INF : lo + max(g0, g1);
    if (k >> b & 1)
    {
        nlo = max(nlo, eq + g0);
        eq += g1;
    }
    else
        eq += g0;
    lo = nlo;
}
ll ans = max(eq, lo);
```

- `g0` は X のこのビットを 0 にしたときに増える合計、`g1` は 1 にしたときに増える合計。
- 値は 2^41 未満。もっと大きいなら、最初の 40 を増やす。

## 例題

- [Dwango 5th 予選 B Sum AND Subarrays](https://atcoder.jp/contests/dwacon5th-prelims/tasks/dwacon5th_prelims_b)：連続する部分の和を全部作り、1つ目の雛形
- [ABC117 D XXOR](https://atcoder.jp/contests/abc117/tasks/abc117_d)：2つ目の雛形そのまま
