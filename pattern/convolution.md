---
title: 畳み込み
level: G
area: count
words: [和が k になる組の個数を全部の k で, i + j = k, 多項式の掛け算, 畳み込み, FFT, NTT, convolution, たたみ込み, 多項式の積]
---

# 畳み込み

2つの列 a、b から、「i + j = k となる全部の (i, j) について a_i × b_j を足したもの」を、全部の k についてまとめて求める。普通に計算すると O(N × M) かかる所が、O((N + M) log (N + M)) になる。

## 兆候

- 「和が k になる組の個数」を、全部の k について求める。
- DP の移り方が「新しい dp[k] = dp[i] × w[k − i] の合計」の形で、長さが 10^5 ある。
- 多項式どうしの掛け算。

## 考える手順

「和が k になる組の個数」なら、まず `a[v]` を「値が v のものの個数」にした列を作る（長さは値の上限 + 1）。
1. 添字の**和**が同じものどうしを足す形になっているかを確かめる。
2. 添字の**差**（j − i = k）で足す形なら、a を逆順にしてから畳み込む。答えは、ずれた位置に出てくる。
3. AtCoder に用意されているライブラリ（ACL）の関数を呼ぶ。

## 雛形

```cpp
#include <atcoder/convolution>

vll c = atcoder::convolution<998244353>(a, b);
```

- `c[k]`：i + j = k となる全部の (i, j) についての `a[i] * b[j]` の合計を、998244353 で割った余り。
- `c` の長さは、(a の長さ) + (b の長さ) − 1。
- 余りを取らない値が欲しいとき（個数を数えるだけで、結果が ll に収まるとき）は、`vll c = atcoder::convolution_ll(a, b);`
- 差で足す形：a の長さを n として、a を逆順にした列と b を畳み込むと、`c[k + n - 1]` が「j − i = k となる全部の (i, j) についての `a[i] * b[j]` の合計」になる。
- 割る数が 10^9 + 7 の問題では、この関数は使えない（実行時エラーになる）。値が小さくて結果が `ll` に収まるなら `atcoder::convolution_ll(a, b)` を呼び、あとで余りを取る。
- `#include <atcoder/…>` の行は、そのまま提出できる（[ACL にある道具](../guide/acl.md) の冒頭）。

## 例題

- [ATC001 C 高速フーリエ変換](https://atcoder.jp/contests/atc001/tasks/fft_c)：`convolution_ll` そのまま
- [ACL Practice F Convolution](https://atcoder.jp/contests/practice2/tasks/practice2_f)：雛形そのまま
- [ABC196 F Substring 2](https://atcoder.jp/contests/abc196/tasks/abc196_f)：差で足す形。「S が 1 で T が 0 の位置の数」と「S が 0 で T が 1 の位置の数」を、ずらし方ごとにまとめて求める
