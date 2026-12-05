---
title: bit 全探索
level: C
area: idea
words: [選ぶか選ばないか, 部分集合を全部試す, Nが20以下, 2のN乗通り, 組み合わせを全部]
---

# bit 全探索

N 個のものそれぞれについて「選ぶ／選ばない」を決める 2^N 通りを、全部試す。

## 兆候

- N が 20 程度まで。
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
- `1LL << n` の `LL` を忘れて `1 << n` と書くと、n が 31 以上で壊れる。いつも `1LL` と書く。

## 例題

- [ABC128 C Switches](https://atcoder.jp/contests/abc128/tasks/abc128_c)：スイッチの on / off
- [ABC147 C HonestOrUnkind2](https://atcoder.jp/contests/abc147/tasks/abc147_c)：正直者の集合を決めて、証言と矛盾しないか確かめる
- [ABC173 C H and V](https://atcoder.jp/contests/abc173/tasks/abc173_c)：行の選び方と列の選び方で、ビットを2つ持つ
