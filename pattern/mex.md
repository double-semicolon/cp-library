---
title: 入っていない最小の数（mex）を保つ
level: E
area: query
words: [mex, 含まれない最小の非負整数, 書き換えるたびに mex, 空いている最小の番号, N 以下だけ見ればよい, 最小の非負整数, 窓の中の mex]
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
4. 値が毎回動く問題でも、0 以上 N 以下にいる間だけ見ればよい。「i 番目に毎回 i を足す」なら、i 番目がその範囲にいるのは N ÷ i 回程度で、全部の i を合わせても N log N 回にしかならない。回ごとに、範囲にいる値だけを集めて mex を出す（[ABC272 E Add and Mex](https://atcoder.jp/contests/abc272/tasks/abc272_e)）。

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
- 入れるだけで取り除かないなら、`set` は要らない。`vll has(n + 2, 0);` に印を付け、`while (has[m]) m++;` で進める。m は戻らないので、全体で O(N)。
- ゲームの Grundy 数に出てくる mex は、[2人ゲームの勝敗](game.md) の2つ目の雛形。

## 例題

- [ABC330 E Mex and Update](https://atcoder.jp/contests/abc330/tasks/abc330_e)：最初に全部の要素を `add` してから、クエリごとに上の3つ
- [ABC194 E Mex Min](https://atcoder.jp/contests/abc194/tasks/abc194_e)：幅 M の窓を右へ動かしながら、入る要素を `add`、出る要素を `del`。位置ごとの mex の最小を取る
