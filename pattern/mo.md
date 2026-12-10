---
title: 区間の両端を1つずつ動かして答える（Mo）
level: G
area: query
words: [Mo, Mo's algorithm, 区間の両端を動かす, クエリ平方分割, 平方分割, 書き換え無しの区間クエリ, 区間内で同じ値の組, 区間内の値ごとの個数, 区間を並べ替える何通り, 1つ足す1つ外す]
---

# 区間の両端を1つずつ動かして答える（Mo）

書き換えの無い区間クエリを先に全部読み、区間の両端が少しずつしか動かない順に並べ替える。「要素を1つ足す・1つ外すと答えがどう変わるか」さえ書ければ、どんな集計でも答えられる。

## 兆候

- 書き換えが無く、区間 [l, r) についての質問がたくさんある。先に全部読んでよい。
- 区間をまとめる方法（セグ木に載せる形）は思いつかないが、要素を1つ足す・外すときの変化は O(1) で書ける。値ごとの個数 `f[v]` から決まる量（種類数、同じ値の組の数、並べ替え方の数 = 個数の階乗の積）が多い。
- N、Q が 10^5 〜 2×10^5。

## 考える手順

1. 足す `add(i)` と外す `del(i)` を書く。持つものは、値ごとの個数と、今の答え。
2. クエリを「l を幅 B ごとに区切った番号 → r」の順に並べる。B は N ÷ √Q くらい。
3. 両端を1つずつ動かす。足す・外すの回数は全部で O(N√Q)。足す・外すが O(log N) だと、N = Q = 2×10^5 では 10^9 回を超えて危ない。
4. 答えを出すのに集計（「X 未満の値についての合計」など）が要るとき、BIT やセグ木を `add`・`del` の中で触ると遅い。値のほうを √N 個ずつのかたまりに分け、かたまりごとの合計も持つ（平方分割）。更新は O(1)、集計は「かたまりまるごと + 端の値を1つずつ」で O(√N)。全体 O(N√Q + Q√N)。

## 雛形

`qs[i]` が i 番目の質問の {l, r}（`vpll`、[l, r)）、`q` が質問の数。例は「区間の中の値の種類数」。`a` の値は 0 以上 n 未満（大きいなら先に [座標圧縮](../src/misc/compress.md)）。

```cpp
ll B = max(1LL, (ll)(n / sqrt((ld)max(q, 1LL))));
vll od(q);
iota(all(od), 0);
sort(all(od), [&](ll i, ll j)
{
    ll bi = qs[i].fi / B, bj = qs[j].fi / B;
    if (bi != bj)
        return bi < bj;
    return bi % 2 ? qs[i].se > qs[j].se : qs[i].se < qs[j].se;
});
vll f(n), ans(q);
ll cur = 0;
auto add = [&](ll i)
{
    if (f[a[i]]++ == 0)
        cur++;
};
auto del = [&](ll i)
{
    if (--f[a[i]] == 0)
        cur--;
};
ll l = 0, r = 0;
for (ll i : od)
{
    auto [ql, qr] = qs[i];
    while (l > ql) add(--l);
    while (r < qr) add(r++);
    while (l < ql) del(l++);
    while (r > qr) del(--r);
    ans[i] = cur;
}
```

- 書き換えるのは、`add` と `del` の中身と `cur`。同じ値の組の数なら、`add` を `cur += f[a[i]]++;`、`del` を `cur -= --f[a[i]];` にする。
- 答えが `cur` 1つで済まないとき（質問ごとに X が違う、など）は、`ans[i] = cur;` の所で集計する（考える手順の 4）。
- 4 つの `while` の順（広げてから縮める）は変えない。先に縮めると l > r になることがある。
- 問題文の「l 番目から r 番目」（1 始まり）は `qs[i] = {l - 1, r}`。

## 例題

- [ABC293 G Triple Index](https://atcoder.jp/contests/abc293/tasks/abc293_g)：区間の中で同じ値の3つ組の数。`add` は `cur += f[a[i]] * (f[a[i]] - 1) / 2; f[a[i]]++;`、`del` はその逆
- [ABC242 G Range Pairing Query](https://atcoder.jp/contests/abc242/tasks/abc242_g)：同じ値どうしで作れる組の最大数（f[v] ÷ 2 の切り捨ての和）。`add` は、足したあと `f[a[i]]` が偶数なら `cur++`
- [ABC405 G Range Shuffle Query](https://atcoder.jp/contests/abc405/tasks/abc405_g)：答えは (X 未満の f[v] の合計)! ÷ (X 未満の f[v]! の積)。X が質問ごとに違うので、値を √N 個ずつに分け、かたまりごとに「個数の合計」と「1 ÷ f[v]! の積」を持つ（考える手順の 4）

## 関連

- 右端やしきい値で並べれば済む形 → [クエリ先読み](offline_query.md)
