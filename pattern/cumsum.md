---
title: 累積和
level: C
area: seq
words: [区間の和, 連続する部分列の和, 和がK, 長方形の和, 区間和, 和が M の倍数, 和がちょうど K になる区間の個数, 連続部分列の総和, 総和が L 以上 R 以下の区間の個数, 3次元の累積和, 多次元の累積和, 桁ごとに範囲がある]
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
- [ABC366 D Cuboid Sum Query](https://atcoder.jp/contests/abc366/tasks/abc366_d)：3次元。下の「範囲の条件が3つ以上あるとき」で d = 3、b = N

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
- マス目の中で、条件を満たす長方形の個数（和が K、2種類のマスの個数が等しい、など）は、上の行と下の行を固定して列ごとの和の列に直し、この「和が K の区間の個数」にする。短い辺を縦にすれば、短い辺の2乗 × 長い辺で間に合う（H × W が 3 × 10^5 以下なら、短い辺は 547 以下）。和の範囲が狭ければ、`map` ではなく配列で数える（添字に H × W を足して負を無くす。上下の行の組ごとに全体を 0 に戻すと間に合わないので、数え終わったら足した所だけ引いて戻す）。
- 掛ける数が、位置 j と問いの L・R の式になっているとき（Σ (j − L + 1) × (R − j + 1) × A_j など）。j について展開し、A_j、j × A_j、j^2 × A_j の累積和を1本ずつ持つ。L と R だけの部分は和の外に出る。この例は −S2 + (L + R) × S1 − (L − 1) × (R + 1) × S0（S0・S1・S2 は、それぞれの列の L から R までの和。j・L・R は 1 始まり）。[ABC423 E Sum of Subarrays](https://atcoder.jp/contests/abc423/tasks/abc423_e)
- 区間に足す操作がまとめて来るなら [いもす法](imos.md)。条件を満たす区間の個数や最長なら [しゃくとり法](two_pointers.md)。途中で値が書き換わるなら [BIT](../src/ds/bit.md)。

和が lo 以上 hi 以下になる区間の個数（負の数があって、しゃくとり法が使えないとき）。`s[r] - hi` 以上 `s[r] - lo` 以下の `s[l]` が、今までに何個出たかを数える。`map` では範囲の個数を速く数えられないので、s を [座標圧縮](../src/misc/compress.md) して [BIT](../src/ds/bit.md) に入れる。

```cpp
Compress cp(s);
BIT bit(cp.size());
ll ans = 0;
rep(r, n + 1)
{
    ans += bit.prod(cp.id(s[r] - hi), cp.id(s[r] - lo + 1));
    bit.add(cp.id(s[r]), 1);
}
```

- [ABC484 E Subsegment Sum Finder](https://atcoder.jp/contests/abc484/tasks/abc484_e) はこの形そのまま。

## 範囲の条件が3つ以上あるとき

3次元以上の累積和。添字を「d 桁の b 進法の数」にして、1本の配列 `f`（長さは b の d 乗）に値を置く。桁を1つずつ順に累積すると、`f[i]` は「どの桁も i の桁以下」の所の和になる。

```cpp
vll w(d, 1);
for (ll k = d - 2; k >= 0; k--) w[k] = w[k + 1] * b;
rep(k, d) rep(i, w[0] * b) if (i / w[k] % b > 0) f[i] += f[i - w[k]];
```

- `w[k]` は桁 k の重み。3次元の (x, y, z) なら、値を置く場所は `x * w[0] + y * w[1] + z * w[2]`。

桁 k の範囲を `[lo[k], hi[k])` としたときの和。桁ごとに `hi[k] - 1` か `lo[k] - 1` を選ぶ 2^d 通りを、足し引きする。

```cpp
ll res = 0;
rep(t, 1LL << d)
{
    ll id = 0;
    bool z = false;
    rep(k, d)
    {
        ll c = (t >> k & 1 ? lo[k] : hi[k]) - 1;
        if (c < 0)
            z = true;
        id += c * w[k];
    }
    if (!z)
        res += popcnt(t) % 2 ? -f[id] : f[id];
}
```

- `lo[k] > hi[k]` の桁（範囲が逆）が1つでもあれば、この計算をせずに 0 を答える。そのまま計算すると負の値が出る。
- 前計算は b^d × d 回、問い1つは 2^d × d 回。
- [ABC465 F Sjeltzer?](https://atcoder.jp/contests/abc465/tasks/abc465_f)：6 桁の ID を添字にして d = 6、b = 10
