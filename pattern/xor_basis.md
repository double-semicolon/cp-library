---
title: いくつか選んだ xor で作れる値を調べる（基底）
level: G
area: math
words: [いくつか選んで xor, xor で作れる値の種類数, xor の最大, x を xor で作れるか, 線形基底, 掃き出し, xor 基底, 線形独立, 掃き出し法, ランク]
---

# いくつか選んだ xor で作れる値を調べる（基底）

数の集まりから好きなだけ選んで xor を取るとき、作れる値の全体は、高々 60 個の数（基底）だけで表せる。作れる値の種類数、最大値、ある値を作れるかが、基底から求まる。

## 兆候

- 「いくつか選んで（0 個でもよい）xor を取った値」について、種類数・最大・作れるかどうかを聞かれる。
- 「全部の値を xor で作れるようにする、最小コストの選び方」。

## 考える手順

1. 数を1つずつ基底に入れようとする。今の基底で作れる値なら入れない。作れない値なら入れる。
2. 基底が k 個なら、作れる値は 2^k 種類。
3. コストがあるときは、コストの小さい順に入れようとして、入ったものだけ買う。

## 雛形

`add(x)` は、x が今の基底で作れなければ基底に入れて true を返す。作れるなら false を返す。

```cpp
vll bs;
auto add = [&](ll x)
{
    for (ll b : bs) x = min(x, x ^ b);
    if (x == 0)
        return false;
    bs.pub(x);
    sort(rall(bs));
    return true;
};
```

- 値は 0 以上。1回の `add` は、基底の個数（60 以下）に比例する時間に、並べ替えの時間が付く。
- 作れる値の種類数は、`1LL << bs.size()`。
- x を作れるかは、`for (ll b : bs) x = min(x, x ^ b);` のあと、x が 0 かどうか。
- 作れる値の最大は、`ll r = 0; for (ll b : bs) r = max(r, r ^ b);`
- 元の数が n 個、基底が k 個なら、作れる値はどれも、ちょうど 2^(n − k) 通りの選び方で作れる。

## 小さいほうから k 番目に作れる値

全部の数を `add` したあとに書く。

```cpp
ll sz = bs.size();
rep(i, sz) rep(j, i) bs[j] = min(bs[j], bs[j] ^ bs[i]);
sort(all(bs));
```

- これで、作れる値のうち小さいほうから k 番目（1 始まり）は、k − 1 を2進法で書いて、ビット j が立っている所の `bs[j]` を全部 xor したものになる。
- このあとは `add` を呼ばない。

## 例題

- [ABC236 F Spices](https://atcoder.jp/contests/abc236/tasks/abc236_f)：手順 3 そのまま
- [ABC141 F Xor Sum 3](https://atcoder.jp/contests/abc141/tasks/abc141_f)：全体で奇数個立っているビットは、どう分けても片方にだけ立つ。そのビットを全部の数から消してから、残りで作れる最大の 2 倍を足す
- [ABC283 G Partial Xor Enumeration](https://atcoder.jp/contests/abc283/tasks/abc283_g)：「小さいほうから k 番目に作れる値」そのまま
