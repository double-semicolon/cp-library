---
title: 累積和
level: C
area: seq
words: [区間の和, 連続する部分列の和, 和がK, 長方形の和, 区間和, 和が M の倍数, 和がちょうど K になる区間の個数]
---

# 累積和

更新が無い列で、区間の和を O(1) で答える。前計算は O(N)。

## 兆候

- 列が書き換わらず、区間の和を何度も聞かれる。
- 「連続する K 個の和」「連続部分列の和」。
- 個数を聞かれていても、条件を満たす位置に 1 を立てた列の和にできる。

## 考える手順

1. 何の列の和を取るか決める（元の値、条件を満たすかの 0/1、種類ごとの 0/1）。
2. `s[i]` を先頭 i 個の和にする。区間 `[l, r)` の和は `s[r] - s[l]`。
3. グリッドの長方形なら [CumSum2D](../src/ds/cumsum2d.md) を使う。

## 雛形

```cpp
vll s(n + 1);
rep(i, n) s[i + 1] = s[i] + a[i];
ll x = s[r] - s[l];
```

## 例題

- [典型90 010 Score Sum Queries](https://atcoder.jp/contests/typical90/tasks/typical90_j)：クラスごとに累積和を1本ずつ持つ
- [ABC106 D AtCoder Express 2](https://atcoder.jp/contests/abc106/tasks/abc106_d)：(左端, 右端) を点とみて2次元の累積和
- [ABC366 D Cuboid Sum Query](https://atcoder.jp/contests/abc366/tasks/abc366_d)：3次元

## よくある変形

和がちょうど k になる区間の個数。`s` は上の累積和。`s[r] - s[l] = k` なので、r を左から動かしながら、今までに出た `s[l]` の値ごとの回数を持つ。

```cpp
map<ll, ll> cnt;
ll ans = 0;
rep(r, n + 1)
{
    ans += cnt[s[r] - k];
    cnt[s[r]]++;
}
```

- [ABC233 D Count Interval](https://atcoder.jp/contests/abc233/tasks/abc233_d) はこの形そのまま。
- 「和が M の倍数」の区間の個数は、`cnt` の添字を2か所とも「`s[r]` を M で割った余り」にする（負の値があるなら `((s[r] % M) + M) % M`）。[ABC105 D Candy Distribution](https://atcoder.jp/contests/abc105/tasks/abc105_d)
- xor も同じ形でできる（引き算の代わりに xor）。最小・最大はできない。
- 掛ける数が、位置 j と問いの L・R の式になっているとき（Σ (j − L + 1) × (R − j + 1) × A_j など）。j について展開し、A_j、j × A_j、j^2 × A_j の累積和を1本ずつ持つ。L と R だけの部分は和の外に出る。この例は −S2 + (L + R) × S1 − (L − 1) × (R + 1) × S0（S0・S1・S2 は、それぞれの列の L から R までの和。j・L・R は 1 始まり）。[ABC423 E Sum of Subarrays](https://atcoder.jp/contests/abc423/tasks/abc423_e)
- 区間に足す操作がまとめて来るなら [いもす法](imos.md)。条件を満たす区間の個数や最長なら [しゃくとり法](two_pointers.md)。途中で値が書き換わるなら [BIT](../src/ds/bit.md)。
