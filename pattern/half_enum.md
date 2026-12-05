---
title: 半分全列挙
level: F
area: idea
words: [Nが40以下, 選び方を全部試せない, 合計がT以下で最大, 合計がちょうどX, 2つに分けて全列挙, meet in the middle, N が 30 から 40, 半分に分ける]
---

# 半分全列挙

N が 40 程度で 2^N 通りは試せないとき、前半と後半に分けてそれぞれ 2^(N/2) 通りを全部作り、組み合わせ方を二分探索で探す。

## 兆候

- N が 30 から 40 程度。「選ぶ／選ばない」の全探索をしたいが、2^N は大きすぎる。
- 重さや値が大きく、[ナップサック](knapsack.md) の表も作れない。
- N が 20 以下なら、分けずに [bit 全探索](bit_search.md) で足りる。

## 考える手順

1. 品物を前半と後半に分ける。
2. それぞれについて、選び方を全部試した結果（合計）の一覧を作る。それぞれ 2^(N/2) 個。
3. 後半の一覧を並べ替える。
4. 前半の値を1つずつ見て、組み合わせる相手を後半から二分探索で探す（[並べ替えて個数を引く](sorted_count.md)）。
5. 計算量は 2^(N/2) × N 程度。N = 40 で約 4 × 10^7。

## 雛形

いくつか選んで、合計が t 以下で最大になるようにする。`a[i]` も t も 0 以上のとき。

```cpp
auto gen = [&](ll l, ll r)
{
    vll res = {0};
    rep(i, l, r)
    {
        ll m = res.size();
        rep(j, m) res.pub(res[j] + a[i]);
    }
    return res;
};
vll x = gen(0, n / 2), y = gen(n / 2, n);
sort(all(y));
ll ans = 0;
for (ll v : x)
{
    if (v > t)
        continue;
    ll c = upper_bound(all(y), t - v) - y.begin();
    chmax(ans, v + y[c - 1]);
}
```

- `gen(l, r)`：a[l] から a[r − 1] までの選び方を全部試した、合計の一覧（何も選ばない 0 を含む）。
- `y[c - 1]` が、`t - v` 以下で一番大きい後半の合計。
- 「合計がちょうど X になる選び方の数」なら、`for` の中身を `cnt += upper_bound(all(y), X - v) - lower_bound(all(y), X - v);` だけにする。
- 負の数が混ざるときは、`if (v > t) continue;` を消し、`ll ans = -INF;` から始めて、`if (c > 0) chmax(ans, v + y[c - 1]);` にする。

## 例題

- [ABC184 F Programming Contest](https://atcoder.jp/contests/abc184/tasks/abc184_f)：雛形そのまま
- [典型90 051 Typical Shop](https://atcoder.jp/contests/typical90/tasks/typical90_ay)：選んだ個数ごとに一覧を分けて持つ
- [ABC271 F XOR on Grid Path](https://atcoder.jp/contests/abc271/tasks/abc271_f)：経路を対角線のマスで前半と後半に分ける
