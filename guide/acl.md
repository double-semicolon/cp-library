---
title: ACL にある道具
words: [最小費用流, 割り当て, 接尾辞配列, suffix array, LCP, floor_sum, modint, mint, ACL, atcoder]
---

# ACL にある道具

AtCoder が用意しているライブラリ（ACL）のうち、このライブラリに同じものが無い道具の使い方。`#include <atcoder/…>` はテンプレートの下に書いてよく、展開したあともそのまま提出できる。

## 最小費用流

辺ごとに「容量」と「1流すごとのコスト」があるとき、s から t へ決まった量を流すための、コストの合計の最小を求める。「1対1の割り当てで、コストの合計を最小に」もこれで解ける。

```cpp
#include <atcoder/mincostflow>

atcoder::mcf_graph<ll, ll> g(n);
g.add_edge(u, v, cap, cost);
auto [f, c] = g.flow(s, t);
```

- `g.add_edge(u, v, cap, cost)`：u から v へ、容量 `cap`、1流すごとのコスト `cost` の辺。コストは 0 以上。
- `g.flow(s, t)`：流せるだけ流したときの {流れた量, コストの合計}。
- `g.flow(s, t, lim)`：流す量を `lim` までに制限する。
- 合計を最大にしたいときは、コストを「大きな定数 − 価値」にして 0 以上にする。答えは `流れた量 × 大きな定数 − コストの合計`。これが正しいのは、流れる量が決まっているとき（全員が必ず組まれるなど）だけ。
- 組まなくてもよい（流す量を自分で選べる）ときは、`g.slope(s, t)` を使う。流れた量とコストの組が、量の小さい順に入った列が返るので、その全部について上の式を計算して最大を取る。

左 n 個と右 n 個を1対1に組み、`w[i][j]` の合計を最小にする形。

```cpp
atcoder::mcf_graph<ll, ll> g(2 * n + 2);
ll s = 2 * n, t = 2 * n + 1;
rep(i, n) g.add_edge(s, i, 1, 0);
rep(j, n) g.add_edge(n + j, t, 1, 0);
rep(i, n) rep(j, n) g.add_edge(i, n + j, 1, w[i][j]);
ll ans = g.flow(s, t).second;
```

## 接尾辞配列

文字列 s の「i 文字目から最後まで」を全部の i について作り、辞書順に並べたときの順番を求める。

```cpp
#include <atcoder/string>

vector<int> sa = atcoder::suffix_array(s);
vector<int> lcp = atcoder::lcp_array(s, sa);
```

- `sa[k]`：辞書順で k 番目（0 始まり）に小さいものの、始まりの位置。
- `lcp[k]`：`sa[k]` から始まる部分と `sa[k + 1]` から始まる部分が、先頭から何文字一致するか。長さは n − 1。
- どちらも `vector<int>`。`ll` と混ぜて `max` や `min` に渡すときは `(ll)` を付ける。
- 違う部分文字列の種類数は、n × (n + 1) ÷ 2 から `lcp` の合計を引いたもの。

## 1次式を割った商の合計

(a × i + b) ÷ m の切り捨てを、i = 0 から n − 1 まで足したもの。O(log m)。

```cpp
#include <atcoder/math>

ll s = atcoder::floor_sum(n, m, a, b);
```

## 余りを取り忘れない数（modint）

足し算・引き算・掛け算・割り算のたびに、自動で 998244353 で割った余りになる数の型。`% P` の書き忘れや、引き算で負になる間違いが起きなくなる。

```cpp
#include <atcoder/modint>
using mint = atcoder::modint998244353;

mint x = 5;
x += 3;
x -= 10;
x *= 7;
x /= 2;
mint y = x.pow(10);
mint z = x.inv();
vector<mint> dp(n);
cout << x.val() << lf;
```

- 出力するときは `.val()` を付ける。`cout << x` とは書けない。
- 割り算と `inv()` は O(log P)。ほかは O(1)。
- `vector<mint>` の中身は、最初は 0。
- 大小の比較（`<`）はできない。`==` と `!=` だけ使える。
- 割る数が 10^9 + 7 なら `atcoder::modint1000000007`。入力で決まるなら、`using mint = atcoder::modint;` として、最初に `mint::set_mod(m);` を呼ぶ。
- このライブラリの [二項係数](../src/math/comb.md) などは `ll` を返す。`mint` の式にそのまま混ぜてよい（`x * cb.C(n, k)`）。

## このライブラリにあるもの

Union-Find、セグメント木、遅延セグメント木、BIT、強連結成分分解、2-SAT、最大流、畳み込み（[畳み込み](../pattern/convolution.md)）は、このライブラリのカードを見る。入口は [START.md](../START.md)。
