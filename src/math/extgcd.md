---
title: 拡張ユークリッド（逆元・合同式）
status: 検証済み
level: E
words: [ax+by=c の整数解, modが素数でない逆元, 何回目で元に戻る, K ずつ進んで 0 に着く, ax≡b, m1で割るとr1余りm2で割るとr2余る, 中国剰余定理, 2つの周期が重なる, extgcd, CRT, 不定方程式, ax + by = c, 逆元, 一次不定方程式]
---

# 拡張ユークリッド（逆元・合同式）

「a × x を m で割った余りが b になる x」や「m1 で割ると r1 余り、m2 で割ると r2 余る数」を求める。m は素数でなくてよい。

コード: [extgcd.h](extgcd.h)

## 使う兆候

- 円の上を K ずつ進む。ちょうど目的の場所に着くのは何回目か。
- 2つの周期があり、両方の条件がそろう最初の時刻を求める。
- a × x + b × y = c を満たす整数 x、y を1組求める。
- 割る数が素数でないのに、割り算（逆元）が要る。[mpow](mpow.md) で作る逆元は、割る数が素数のときしか使えない。

## 使い方

```cpp
#include "math/extgcd.h"

auto [g, x, y] = ext_gcd(a, b);
ll iv = inv_mod(a, m);
ll t = lin_cong(a, b, m);
auto [r, l] = crt(r1, m1, r2, m2);
```

| 書き方 | 返るもの | 計算量 |
|---|---|---|
| `ext_gcd(a, b)` | a × x + b × y = g となる {g, x, y}。g は a と b の最大公約数（0 以上） | O(log) |
| `inv_mod(a, m)` | a × iv を m で割った余りが 1 になる iv（0 以上 m 未満）。無ければ -1 | O(log) |
| `lin_cong(a, b, m)` | a × t を m で割った余りが b と同じになる、0 以上で最小の t。無ければ -1 | O(log) |
| `crt(r1, m1, r2, m2)` | m1 で割ると r1 余り、m2 で割ると r2 余る数のうち、0 以上で最小の r。l は m1 と m2 の最小公倍数。無ければ {-1, -1} | O(log) |

- a、b、r1、r2 は負でもよい。m、m1、m2 は 1 以上。
- `crt` は、m1 と m2 の最小公倍数が 9 × 10^18 以下のときに使える。
- `crt` の答えは「r、r + l、r + 2l、…」の全部。条件が3つ以上あるときは、返ってきた {r, l} を次の `crt` の {r1, m1} に入れて、1つずつ足していく。
- a × x + b × y = c の解は、c が g で割り切れるときだけある。そのとき `ext_gcd` の x と y を c / g 倍したものが1組の解。掛けた結果が ll に収まるかを確かめる。
- a × x + b × y = c で、x を 0 以上で最小にしたいときは `lin_cong(a, c, abs(b))` が x（-1 なら解なし）。y は (c − a × x) / b。b は 0 以外。

## 例題

- [ABC186 E Throne](https://atcoder.jp/contests/abc186/tasks/abc186_e)：`lin_cong(k, -s, n)`
- [ABC193 E Oversleeping](https://atcoder.jp/contests/abc193/tasks/abc193_e)：電車が止まっている時刻の余りと、起きている時刻の余りの組を全部試し、`crt` の r の最小を取る
- [ABC340 F S = 1](https://atcoder.jp/contests/abc340/tasks/abc340_f)：面積が 1 になるのは X × B − Y × A = 2 のとき（−2 でもよい）。`ext_gcd(X, Y)` の {g, x, y} から B = x × 2 / g、A = −y × 2 / g。2 が g で割り切れなければ解なし

検証: [test/math/extgcd_test.cpp](../../test/math/extgcd_test.cpp)（小さい範囲は全部試す愚直と突き合わせ、大きい数は答えを式に入れて確認）
