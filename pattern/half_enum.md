---
title: 半分全列挙
level: F
area: idea
words: [Nが40以下, 選び方を全部試せない, 合計がT以下で最大, 合計がちょうどX, 2つに分けて全列挙, meet in the middle, N が 30 から 40, 半分に分ける, N が 60 以下, 隣り合うものは両方選べない, 隣接しない部分列の個数, 総和が M の倍数になる選び方]
---

# 半分全列挙

N が 40 程度で 2^N 通りは試せないとき、前半と後半に分けてそれぞれ 2^(N/2) 通りを全部作り、組み合わせ方を二分探索で探す。

## 兆候

- N が 30 から 40 程度。「選ぶ／選ばない」の全探索をしたいが、2^N は大きすぎる。
- 重さや値が大きく、[ナップサック](knapsack.md) の表も作れない。
- N が 20 以下なら、分けずに [bit 全探索](bit_search.md) で足りる。
- N が 40 を超えていても（60 など）、選び方に条件があって通り数が 2^N よりずっと少ないなら使える。隣り合う2つを両方は選ばない選び方は、N = 30 で約 218 万通り（下の「隣り合う2つを選ばない」）。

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

## よくある変形

### 隣り合う2つを選ばない

隣り合う2つを両方は選ばない選び方のうち、合計が M の倍数になるものの個数（何も選ばない選び方も数える）。N が 60 まで。

```cpp
auto gen = [&](ll l, ll r)
{
    vll p = {0}, q;
    rep(i, l, r)
    {
        vll u = p;
        for (ll v : q) u.pub(v);
        q.clear();
        for (ll v : p) q.pub((v + a[i]) % M);
        p = u;
    }
    return pair(p, q);
};
auto cnt = [&](vll &x, vll y, vll &z)
{
    for (ll v : z) y.pub(v);
    sort(all(y));
    ll res = 0;
    for (ll v : x)
    {
        ll w = (M - v) % M;
        res += upper_bound(all(y), w) - lower_bound(all(y), w);
    }
    return res;
};
ll h = n / 2;
auto [x0, x1] = gen(0, h);
auto [y0, y1] = gen(h, n);
auto [z0, z1] = gen(h + 1, n);
ll ans = cnt(x0, y0, y1) + cnt(x1, z0, z1);
```

- `gen(l, r)`：a[l] から a[r − 1] までの、隣り合わない選び方の合計（M で割った余り）の一覧。1つ目は最後の a[r − 1] を選ばないもの、2つ目は選んだもの。`a[i]` は 0 以上。
- 境目の扱い：前半の最後 a[h − 1] を選ばなかった `x0` は、後半の全部と組める。選んだ `x1` は、後半の先頭 a[h] を選ばないもの（= `gen(h + 1, n)` の全部）とだけ組める。
- 合計が M の倍数：余り v の相手は、余り `(M - v) % M`。「合計がちょうど X」なら、`% M` を消して `w = X - v` にする。
- 条件が「隣り合わない」でないときも、境目をまたぐ条件に関わる情報（最後を選んだか）で一覧を分ければ同じ形。

## 例題

- [ABC184 F Programming Contest](https://atcoder.jp/contests/abc184/tasks/abc184_f)：雛形そのまま
- [典型90 051 Typical Shop](https://atcoder.jp/contests/typical90/tasks/typical90_ay)：選んだ個数ごとに一覧を分けて持つ
- [ABC271 F XOR on Grid Path](https://atcoder.jp/contests/abc271/tasks/abc271_f)：経路を対角線のマスで前半と後半に分ける
- [ABC427 F Not Adjacent](https://atcoder.jp/contests/abc427/tasks/abc427_f)：「隣り合う2つを選ばない」の雛形そのまま。N が 60 でも、前半と後半の選び方はそれぞれ約 218 万通り
