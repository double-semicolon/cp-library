---
title: 小さい順に K 個だけ取り出す
level: F
area: idea
words: [K 番目に小さい和, K 番目に大きい値, 候補が多すぎて全部は作れない, 小さい順に列挙, 優先度付きキューで広げる, 上位 K 個, 大きい順に K 個, priority_queue]
---

# 小さい順に K 個だけ取り出す

候補が N^2 個や N^3 個あって全部は作れないが、欲しいのは小さいほうから K 個だけ、というとき。いちばん小さい候補から始めて、「取り出したものの、すぐ次に小さい候補」だけを優先度つきキューに足していく。

## 兆候

- 「2つ（3つ）の列から1つずつ選んだときの値のうち、K 番目に小さい（大きい）もの」。K は 10^5 くらい。
- 列を並べ替えると、「添字を 1 進めると、値は必ず大きくなる（小さくならない）」と言える。

K が 10^9 以上で、取り出す回数として多すぎるときは、[答えで二分探索](answer_bsearch.md)（「x 以下のものは K 個以上あるか」）。

## 考える手順

1. それぞれの列を小さい順に並べる。全部の添字が 0 の候補が、いちばん小さい。
2. それをキューに入れる。
3. キューからいちばん小さいものを取り出す。これが次に小さい候補。取り出した候補の添字のうち、どれか1つを 1 進めたものを、全部キューに入れる。
4. 同じ候補を二度入れないように、入れた添字の組を `set` に覚えておく。
5. K 回くり返す。計算量は O(K log K)。

## 雛形

a と b から1つずつ選んだ和 a[i] + b[j] を、小さい順に k 個。`res` に入る。

```cpp
sort(all(a));
sort(all(b));
priority_queue<array<ll, 3>, vector<array<ll, 3>>, greater<array<ll, 3>>> pq;
set<pll> seen;
auto push = [&](ll i, ll j)
{
    if (i < (ll)a.size() && j < (ll)b.size() && seen.insert({i, j}).second)
        pq.push({a[i] + b[j], i, j});
};
push(0, 0);
vll res;
while ((ll)res.size() < k && !pq.empty())
{
    auto [v, i, j] = pq.top();
    pq.pop();
    res.pub(v);
    push(i + 1, j);
    push(i, j + 1);
}
```

- 大きい順に取り出すなら、大きい順に並べ（`sort(rall(a));`）、キューを `priority_queue<array<ll, 3>>` にする。
- 列が3つなら、添字を3つにして、`push` を3回呼ぶ。キューの要素は `array<ll, 4>`（値と添字3つ）、`seen` は `set<array<ll, 3>>` にする。

## 例題

- [ABC391 F K-th Largest Triplet](https://atcoder.jp/contests/abc391/tasks/abc391_f)：列が3つで、大きい順。3つとも大きい順に並べると、添字を進めるたびに値は大きくならない
- [ABC123 D Cake 123](https://atcoder.jp/contests/abc123/tasks/abc123_d)：3つの列から1つずつ選んだ和を、大きい順に K 個
