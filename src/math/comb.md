---
title: 二項係数
status: 検証済み
level: D
words: [nCk, 組合せ, 選び方は何通り, 998244353で割った余り, 階乗, 順列, 重複組合せ, 組み合わせ, コンビネーション, nCr, nPk, nHk, 階乗の逆元, i の逆元, 1 から N までの逆元]
---

# 二項係数

「n 個から k 個選ぶ選び方の数」を、素数で割った余りで O(1) で求める。最初に階乗の表を O(N) で作る。

コード: [comb.h](comb.h)

## 使う兆候

- 答えを 998244353 や 10^9 + 7 で割った余りで求める数え上げで、nCk や階乗が式に出てくる。n は 10^6 程度まで。

## 使い方

最初に1回書く。

```cpp
#include "math/comb.h"

Comb cb(mx);
```

- かっこの中は、あとで使う一番大きい数。`cb.C(x, y)` の x がこの数を超えると配列の外を読む。迷ったら大きめにする（2 × 10^6 でも一瞬で作れる）。
- 割る数は、何も書かなければ 998244353。10^9 + 7 のときは `Comb cb(n, 1000000007);`。

式の中で呼ぶ。返る値はどれも、割った余り。

| 書き方 | 意味 | 計算量 |
|---|---|---|
| `Comb cb(mx);` | mx までの階乗の表を作る。`C(n, k)` の n に入りうる最大を渡す | O(mx) |
| `cb.C(n, k)` | n 個から k 個選ぶ選び方の数。k が負や n より大きいときは 0 | O(1) |
| `cb.Cbig(n, k)` | `C` と同じだが、n が表より大きくてもよい（10^18 まで）。k は表の大きさ以下 | O(k) |
| `cb.P(n, k)` | n 個から k 個選んで並べる並べ方の数 | O(1) |
| `cb.H(n, k)` | n 種類から、同じ種類を何個選んでもよいとして k 個選ぶ選び方の数。表は n + k − 1 まで使うので、最初の数をそのぶん大きくしておく | O(1) |
| `cb.fact[n]` | n の階乗 | O(1) |
| `cb.ifact[n]` | n の階乗で割ることに当たる数（掛けて使う） | O(1) |
| `cb.fact[i - 1] * cb.ifact[i] % cb.mod` | i で割ることに当たる数（掛けて使う）。i は 1 以上 | O(1) |

- 掛け算のたびに `% cb.mod` を付ける。`cb.C(a, b) * cb.C(c, d) % cb.mod` のように、2つ掛けたらすぐ余りを取る（3つ続けて掛けるとあふれる）。
- 累乗は [mpow](mpow.md) の `mpow(a, e, mod)`。`#include "math/comb.h"` だけで一緒に使える。
- 式の立て方（配り方、隣り合わない選び方、道の数など）は [数え上げ](../../guide/counting.md) の「よく使う言い換え」。

## 例題

- [ABC145 D Knight](https://atcoder.jp/contests/abc145/tasks/abc145_d)：(+1, +2) を a 回、(+2, +1) を b 回とすると a = (2Y − X) ÷ 3、b = (2X − Y) ÷ 3。X + Y が 3 の倍数で、どちらも 0 以上のとき `cb.C(a + b, a)`
- [ABC156 D Bouquet](https://atcoder.jp/contests/abc156/tasks/abc156_d)：n が 10^9 なので `cb.Cbig`。`mpow(2, n, mod) - 1 - cb.Cbig(n, a) - cb.Cbig(n, b)`
- [ABC132 D Blue and Red Balls](https://atcoder.jp/contests/abc132/tasks/abc132_d)：`cb.C(n - k + 1, i) * cb.C(k - 1, i - 1)`

検証: [test/math/comb_test.cpp](../../test/math/comb_test.cpp)（パスカルの三角形と突き合わせ）
