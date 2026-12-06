---
title: bit 全探索
level: C
area: idea
words: [選ぶか選ばないか, 部分集合を全部試す, Nが20以下, 2のN乗通り, 組み合わせを全部, 全列挙, 3 択, 3 の N 乗通り, どの組に入れるか]
---

# bit 全探索

N 個のものそれぞれについて「選ぶ／選ばない」を決める 2^N 通りを、全部試す。

## 兆候

- N が 20 程度まで。
- 1つにつき3択や4択（どの組に入れるか）で、N が 13 程度まで（2つ目の雛形）。
- 選び方を1つ決めれば、条件を満たすかや値がすぐ計算できる。

## 考える手順

1. 何を「選ぶ／選ばない」にするかを決める（品物、スイッチ、行と列、正直者かどうか）。
2. 0 から 2^N − 1 までの整数を1つずつ見て、i 番目のビットが 1 なら「i 番目を選ぶ」と読む。
3. 計算量は 2^N × (1通りの確認にかかる時間)。N = 20 で 2^N は約 100 万。

## 雛形

a から何個か選んで、合計がちょうど k になる選び方の数。

```cpp
ll cnt = 0;
rep(bit, 1LL << n)
{
    ll s = 0;
    rep(i, n) if (bit >> i & 1) s += a[i];
    if (s == k)
        cnt++;
}
```

- `bit >> i & 1` が 1 のとき、i 番目を選んでいる。
- 選んだ個数は `popcnt(bit)`。

1つにつき3択。a の全部を3つの組に分けて、組ごとの合計の最大を最小にする。3^N 通り（N = 13 で約 160 万）。

```cpp
ll tot = 1, ans = INF;
rep(i, n) tot *= 3;
rep(m, tot)
{
    vll sm(3, 0);
    ll x = m;
    rep(i, n)
    {
        sm[x % 3] += a[i];
        x /= 3;
    }
    chmin(ans, *maxel(sm));
}
```

- `x % 3` が、i 番目をどの組に入れるか（[b 進法に直す](base_conv.md) と同じ取り出し方）。4択なら、3 を全部 4 に変える。
- 組に区別が無い分け方（グループの個数も自由）を全部試すなら [グループ分けを全部試す](partition_enum.md)。N が 20 を超えるなら [半分全列挙](half_enum.md)。順番も決めるなら [bit DP](bit_dp.md)。

## 例題

- [ABC128 C Switches](https://atcoder.jp/contests/abc128/tasks/abc128_c)：スイッチの on / off
- [ABC147 C HonestOrUnkind2](https://atcoder.jp/contests/abc147/tasks/abc147_c)：正直者の集合を決めて、証言と矛盾しないか確かめる
- [ABC173 C H and V](https://atcoder.jp/contests/abc173/tasks/abc173_c)：行の選び方と列の選び方で、ビットを2つ持つ
- [ABC119 C Synthetic Kadomatsu](https://atcoder.jp/contests/abc119/tasks/abc119_c)：竹ごとに「A に使う・B に使う・C に使う・使わない」の4択
