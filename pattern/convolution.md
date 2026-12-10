---
title: 畳み込み
level: G
area: count
words: [和が k になる組の個数を全部の k で, i + j = k, 多項式の掛け算, 畳み込み, FFT, NTT, convolution, たたみ込み, 多項式の積, 二項係数の総和, 二項係数の和, 全ての組について二項係数, 二項係数を階乗にばらす, 各 k = 1 … N について求めよ, ボールを箱に入れる方法, 区別できるボール, 区別できないボール, 個数が A の倍数, 母関数, 指数型母関数]
---

# 畳み込み

2つの列 a、b から、「i + j = k となる全部の (i, j) について a_i × b_j を足したもの」を、全部の k についてまとめて求める。普通に計算すると O(N × M) かかる所が、O((N + M) log (N + M)) になる。

## 兆候

- 「和が k になる組の個数」を、全部の k について求める。
- DP の移り方が「新しい dp[k] = dp[i] × w[k − i] の合計」の形で、長さが 10^5 ある。
- 多項式どうしの掛け算。
- 全部の組についての合計や、全部の k についての Σ_i の式に、二項係数 C(i, j) や C(i + k, i) が入っている（下の「二項係数が入った合計」）。
- ボールを箱に入れる方法の数で、箱ごとに個数の条件（A の倍数、L 個以上など）がある（下の「箱ごとに個数の条件がある配り方」）。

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

## よくある変形

### 二項係数が入った合計

式に C(i, j) があるときは、階乗にばらす: C(i, j) = i! ÷ (j! × (i − j)!)。「i だけの項」「j だけの項」「i − j だけの項」の積になれば、j と i − j の和が i なので畳み込みになる。C(i + k, i) も同じで、(i + k)! ÷ (i! × k!) は「i だけ」「k だけ」「i + k だけ」に分かれる。

全部の組 (p, q) についての C(A_p, B_q) の合計。先に、値ごとの個数の列に直す（`x[v]` は A の中の v の個数、`y[v]` は B の中の v の個数。長さはどちらも m = 値の上限 + 1）。`cb` は [二項係数](../src/math/comb.md) の `Comb cb(m);`。

```cpp
vll f(m), g(m);
rep(j, m) f[j] = y[j] % P * cb.ifact[j] % P, g[j] = cb.ifact[j];
vll h = atcoder::convolution<998244353>(f, g);
ll ans = 0;
rep(i, m) ans = (ans + x[i] % P * cb.fact[i] % P * h[i]) % P;
```

- `f` が「j だけの項」、`g` が「i − j だけの項」、最後に掛ける `x[i] * fact[i]` が「i だけの項」。
- 式が Σ_i C(i + k, i) × a_i × b_k を全部の和 s = i + k について求める形なら、`f[i] = a[i] * ifact[i]`、`g[k] = b[k] * ifact[k]` にして、`h[s] * fact[s]` が答え。
- 答えを j ごとに出す形（全部の j についての Σ_i C(i, j) × x_i）は、差で足す形になる。`u[m - 1 - i] = x[i] * fact[i]`（逆順に入れる）と `g[d] = ifact[d]` を畳み込むと、`h[m - 1 - j] * ifact[j]` が j の答え。Σ_i C(i + k, i) × a_i × c_(i+k) を k ごとに出す形も同じで、`u[m - 1 - s] = c[s] * fact[s]`（m は c の長さ）、`g[i] = a[i] * ifact[i]`、答えは `h[m - 1 - k] * ifact[k]`。

### 箱ごとに個数の条件がある配り方

- 区別しないボール N 個を箱に分ける: 箱ごとに「入れてよい個数 k なら 1、だめなら 0」の列を作り、箱の数だけ畳み込んだ N 番目。
- 区別するボール N 個を箱に分ける: 個数が (a, b, c) の分け方は N! ÷ (a! × b! × c!) 通りなので、上の列の k 番目に `cb.ifact[k]` を掛けてから畳み込み、N 番目に `cb.fact[N]` を掛ける。
- 書き方: `vll h = {1};` から始め、箱ごとに長さ N + 1 の列 `u` を作って `h = atcoder::convolution<998244353>(h, u); h.resize(N + 1);`。答えは `h[N]`。切り詰めないと、長さが箱の数だけ伸びていく。

### 選んだ個数を次数にした多項式

「いくつか選んだときの重みの積」を、選んだ個数ごとに合計したいとき。重み w のもの1つが 1 + w x で、全部掛けた多項式の x^i の係数が「i 個選んだときの合計」。

- 同じ重み w のものが c 個あるグループは (1 + w x)^c。x^i の係数は `cb.C(c, i) * mpow(w, i, P)`。グループごとに作って畳み込む（長さの短いものどうしから掛ける）。
- 全部掛けた h から、重み w の1つを除いたもの g は、1次式で割る: `g[0] = h[0]`、`g[i] = (h[i] - w * g[i - 1]) % P`（負になったら P を足す）。O(長さ)。[ナップサック](knapsack.md) の「品物を取り消す」と同じ計算。

## 例題

- [ATC001 C 高速フーリエ変換](https://atcoder.jp/contests/atc001/tasks/fft_c)：`convolution_ll` そのまま
- [ACL Practice F Convolution](https://atcoder.jp/contests/practice2/tasks/practice2_f)：雛形そのまま
- [ABC196 F Substring 2](https://atcoder.jp/contests/abc196/tasks/abc196_f)：差で足す形。「S が 1 で T が 0 の位置の数」と「S が 0 で T が 1 の位置の数」を、ずらし方ごとにまとめて求める
- [ABC432 G Sum of Binom(A, B)](https://atcoder.jp/contests/abc432/tasks/abc432_g)：「二項係数が入った合計」の雛形そのまま
- [ABC409 G Accumulation of Wealth](https://atcoder.jp/contests/abc409/tasks/abc409_g)：全部の k についての Σ_i C(i + k − 2, k − 2) × (i だけの項) × (N − k − i だけの項)。階乗にばらすと、添字の和が N − k の畳み込み（「二項係数が入った合計」の、答えを k ごとに出す形）
- [ABC422 G Balls and Boxes](https://atcoder.jp/contests/abc422/tasks/abc422_g)：「箱ごとに個数の条件がある配り方」の2つ。個数が A・B・C の倍数の所だけ 1 にした列を3本畳み込む
- [ABC390 G Permutation Concatenation](https://atcoder.jp/contests/abc390/tasks/abc390_g)：「選んだ個数を次数にした多項式」。桁数 k のグループが (1 + 10^k x)^(個数)。自分のぶんを1次式で割って除く
