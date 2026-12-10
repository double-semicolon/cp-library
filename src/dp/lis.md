---
title: 最長増加部分列
status: 検証済み
level: E
words: [増加部分列, だんだん大きくなるように選ぶ, 取り除く個数の最小, LIS, 単調増加, 狭義, 広義, 最長減少部分列, LIS に必ず含まれる, LIS の復元, a[i] を必ず使う, 広義単調増加, 狭義単調増加, 先頭 R 個, X 以下の要素だけで選ぶ, 部分列の長さの最大値, 増加部分列のクエリ]
---

# 最長増加部分列

列からいくつか選んで（順番は変えない）、だんだん大きくなるようにするとき、一番多く選べる個数を O(N log N) で求める。

コード: [lis.h](lis.h)

## 使う兆候

- 「左から順に、だんだん大きくなるように選ぶ。最大で何個選べるか」。
- 「列を増加にするために取り除く個数の最小」（N − 選べる最大の個数）。
- 2つの条件（幅も高さも大きい、など）は、片方の小さい順に並べ替えてから、もう片方の列でこれを使う。片方が同じものどうしは、もう片方の大きい順に並べておく（幅が同じ2つを両方選んでしまわないようにするため）。同じでもよい（幅も高さも「以上」）なら、両方とも小さい順に並べて `lis(a, false)`。

## 使えないとき

- 選んだものの重みの合計を最大にする、選び方の数を数える → 値を添字にした [SegTree](../ds/segtree.md) に dp を載せる（[DP の遷移が区間](../../pattern/range_dp.md)、[EDPC Q Flowers](https://atcoder.jp/contests/dp/tasks/dp_q)）

## 使い方

```cpp
#include "dp/lis.h"

vll len = lis(a);
ll ans = *maxel(len);
```

- `len[i]`：a[i] を最後に選ぶときの、選べる個数の最大。
- 全体の答えは `len` の最大。a が空のときは `maxel` が使えないので、先に分ける。
- 同じ値を続けて選んでもよい（大きくなるか、同じ）ときは、`lis(a, false)`。
- 「だんだん小さくなる」は、a の符号を全部反転してから渡す。

## a[i] を必ず使うとき、1つ取り出すとき

a[i] を必ず選ぶときの最大の個数は、「a[i] で終わる最大」と「a[i] から始まる最大」を足して 1 引く。後ろは、逆順にして符号を反転した列の `lis`。

```cpp
vll b(a.rbegin(), a.rend());
for (ll &x : b) x = -x;
vll r = lis(b);
reverse(all(r));
```

- `r[i]`：a[i] を最初に選ぶときの、選べる個数の最大。
- `len[i] + r[i] - 1` が全体の最大と同じなら、a[i] を使う最長の選び方がある。

最長の選び方を1つ取り出す。後ろから見て、`len` が 1 ずつ小さくなるように拾う。

```cpp
ll cur = *maxel(len);
vll idx;
for (ll i = n - 1; i >= 0; i--)
    if (len[i] == cur && (idx.empty() || a[i] < a[idx.back()]))
    {
        idx.pub(i);
        cur--;
    }
reverse(all(idx));
```

- `idx`：選ぶ位置を前から順に並べたもの。
- `lis(a, false)` のときは、`a[i] < a[idx.back()]` を `a[i] <= a[idx.back()]` にする。

## 先頭 R 個・X 以下だけで選ぶ最長を、クエリで何度も聞かれるとき

`lis(a)` は途中の表を返さないので、表を自分で持つ。`tb[j]` は「j + 1 個選ぶ選び方の、最後の値の最小」（小さい順に並ぶ）。クエリを R の小さい順に並べ、a を先頭から R 個入れた時点の表で、X 以下のものを数える。`qr[j]` と `qx[j]` が j 番目のクエリの R と X、`q` がクエリの数。

```cpp
vll od(q), ans(q), tb;
iota(all(od), 0);
sort(all(od), [&](ll x, ll y) { return qr[x] < qr[y]; });
ll k = 0;
for (ll j : od)
{
    for (; k < qr[j]; k++)
    {
        auto it = lower_bound(all(tb), a[k]);
        if (it == tb.end())
            tb.pub(a[k]);
        else
            *it = a[k];
    }
    ans[j] = upper_bound(all(tb), qx[j]) - tb.begin();
}
```

- `ans[j]`：先頭 R 個のうち X 以下の値だけで選ぶ、部分列の長さの最大値。X 以下が1つも無ければ 0。
- 同じ値を続けて選んでもよいときは、`lower_bound(all(tb), a[k])` を `upper_bound` に変える。
- X の条件が無く、先頭 R 個の最長だけなら `ans[j] = tb.size();`。R が全部のクエリで n なら、並べ替えは要らない。
- 「X 以上だけ」は、この表では答えられない。a を後ろから入れてよい形（末尾 R 個のうち X 以上だけ）なら、a を逆順にして符号を反転し、`qx` も符号を反転して同じ雛形に渡す。

## 例題

- [ABC038 D プレゼント](https://atcoder.jp/contests/abc038/tasks/abc038_d)：幅の小さい順（同じ幅は高さの大きい順）に並べ、高さの列で `lis`
- [ABC354 F Useless for LIS](https://atcoder.jp/contests/abc354/tasks/abc354_f)：上の「a[i] を必ず使うとき」
- [ABC393 F Prefix LIS Query](https://atcoder.jp/contests/abc393/tasks/abc393_f)：先頭 R 個のうち X 以下だけで選ぶ最長を Q 回。上の「クエリで何度も聞かれるとき」そのまま

検証: [test/dp/lis_test.cpp](../../test/dp/lis_test.cpp)（O(N^2) の愚直と突き合わせ）
