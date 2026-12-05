---
title: 入っていない最小の数（mex）を保つ
level: E
area: query
words: [mex, 含まれない最小の非負整数, 書き換えるたびに mex, 空いている最小の番号]
---

# 入っていない最小の数（mex）を保つ

数の集まりに出し入れをしながら、「入っていない最小の 0 以上の整数（mex）」をいつでも答えられるようにする。

## 兆候

- 列を1か所書き換えるたびに、mex を答える。
- 「まだ使われていない最小の番号」を取り出す。

## 考える手順

1. 要素が N 個なら、mex は必ず N 以下。N より大きい値は、入っていても mex に関係しないので無視する。
2. 0 から N までの数のうち、「今入っていないもの」を `set` に持つ。mex はその先頭。
3. 同じ値が何個も入るので、値ごとの個数も持ち、個数が 0 になったときだけ `set` に戻す。

## 雛形

要素の個数は n 個以下。

```cpp
vll cnt(n + 1, 0);
set<ll> out;
rep(x, n + 1) out.insert(x);
auto add = [&](ll x)
{
    if (x <= n && cnt[x]++ == 0)
        out.erase(x);
};
auto del = [&](ll x)
{
    if (x <= n && --cnt[x] == 0)
        out.insert(x);
};
```

- `add(x)`：x を1個入れる。`del(x)`：x を1個取り除く。どちらも O(log N)。
- mex は `*out.begin()`。
- 列の p 番目を y に書き換えるときは、`del(a[p]); add(y); a[p] = y;` の3つでひと組。

## 例題

- [ABC330 E Mex and Update](https://atcoder.jp/contests/abc330/tasks/abc330_e)：最初に全部の要素を `add` してから、クエリごとに上の3つ
