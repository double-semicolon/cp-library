---
title: ACL にある道具
words: [最小費用流, 割り当て, 区間に 1 を足す, 広義単調増加にする, 余りと不足, 輸送, 余りの総和, 余りの合計 1次式, (Ak + B) mod M, 一次式 余り 和, ドミノ, 隣り合う 2 マスに置く, 2 マスを組にする, 重み付きマッチング, 接尾辞配列, suffix array, LCP, floor_sum, modint, mint, ACL, atcoder]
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
- 組まなくてもよい（流す量を自分で選べる）ときは、`g.slope(s, t)` を使う。流れた量とコストの組が、量の小さい順に入った列が返るので、その全部について上の式を計算して最大を取る。大きな定数を `B` として `for (auto [f, c] : g.slope(s, t)) chmax(best, f * B - c);`。列の先頭は {0, 0}（何も流さない）。
- 割り当てではなく「余っている所から足りない所へ運ぶ」形（操作1回が、1個を u から v へ動かす）は、下の「最小費用流で、余っている所から足りない所へ運ぶ」。
- マス目の隣り合う 2 マスを組にする（ドミノを置く）ときは、(行 + 列) が偶数のマスを左、奇数のマスを右にする。[ABC407 G Domino Covering SUM](https://atcoder.jp/contests/abc407/tasks/abc407_g) は、置く枚数が自由で、覆うマスの和を最小にしたい（負の数もある）。辺のコストを「2 マスの和 + 大きな定数」にして `slope` を取り、`コストの合計 − 流れた量 × 大きな定数` の最小を、全体の和から引く。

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

- (a × i + b) を m で割った余りの合計（Σ (a × i + b) mod m）は、余り = 元の数 − m × 商 なので、`a * (n - 1) * n / 2 + b * n - m * s`。a × n × n が 9 × 10^18 を超えるなら、先に a と b を m で割った余りに直し、それでもあふれるなら `__int128` で計算する。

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

## 最小費用流で、余っている所から足りない所へ運ぶ

1対1の割り当てではない形。場所 v ごとに、余り（正）か不足（負）の量 `d[v]` がある。操作 i は「1個を `u[i]` から `v[i]` へ、コスト `c[i]` で動かす」で、何回でも使える。不足を全部埋めるコストの最小。

```cpp
atcoder::mcf_graph<ll, ll> g(n + 2);
ll s = n, t = n + 1, need = 0;
rep(x, n)
{
    if (d[x] > 0)
        g.add_edge(s, x, d[x], 0);
    if (d[x] < 0)
        g.add_edge(x, t, -d[x], 0), need -= d[x];
}
rep(i, m) g.add_edge(u[i], v[i], need, c[i]);
auto [f, co] = g.flow(s, t, need);
ll ans = f < need ? -1 : co;
```

- 余りは使い切らなくてよい（出せる量の上限として働く）。いくらでも出せる場所は、`d` を 10^18 にしておく。
- 流れた量 `f` が不足の合計 `need` に届かなければ、埋められない（-1）。
- 「区間の全部に 1 を足す」操作は、隣どうしの差の列で見ると「1個を右端の次から左端へ動かす」になる。[ABC421 G Increase to make it Increasing](https://atcoder.jp/contests/abc421/tasks/abc421_g) は、区間に 1 を足す操作を好きな回数使って広義単調増加にする最小回数。場所を 0 から N の N + 1 個にして、j = 1 から N − 1 は `d[j] = A[j] - A[j - 1]`（A は 0 始まり）、`d[0] = 0`、`d[N]` は 10^18（右端からはいくらでも出せる）。問題の区間 [L, R]（1 始まり）は `u = R`、`v = L - 1`、`c = 1`。

## このライブラリにあるもの

Union-Find、セグメント木、遅延セグメント木、BIT、強連結成分分解、2-SAT、最大流、畳み込み（[畳み込み](../pattern/convolution.md)）は、このライブラリのカードを見る。入口は [START.md](../START.md)。
