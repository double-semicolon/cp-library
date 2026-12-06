---
title: bit DP
level: E
area: dp
words: [Nが16以下, 全部を1回ずつ回る, 順番を決める, 巡回セールスマン, 並べ方の最適化, 集合を状態にする, 3 の N 乗, 部分集合の部分集合, ビット DP, 始点が自由, 分け方の数, ハミルトン路, 同じ種類は連続, 同じ種類をひとかたまりに, 種類が 10 種類]
---

# bit DP

「順番を決める」問題で、N! 通りを全部は試せないとき、「もう使ったものの集合」を状態にして 2^N 通りにまとめる。

## 兆候

- N が 16 から 20 程度。
- 全部を1回ずつ回る順番、並べる順番を決めて、コストを最小に（または通り数を数える）。
- 順番を全部試すと N! で間に合わない。

## 考える手順

1. 途中まで決めたとき、続きのコストに関係するのは「どれを使い終わったか」と「最後に使ったのはどれか」だけ、ということを確かめる。
2. `dp[s][v]`：集合 s を使い終わり、最後が v のときの最小コスト。s はビットで持つ（i 番目のビットが 1 なら、i はもう使った）。
3. s に入っていない u を次に使う：`dp[s | 1LL << u][u]` を `dp[s][v] + (v から u のコスト)` で更新する。
4. s を小さい順に回せばよい。配る先は必ず s より大きい数になるので、順番の問題は起きない。
5. 計算量は 2^N × N^2。N = 17 で約 4 × 10^7。
6. 「最後に使ったもの」が要らない問題（何番目に置くかだけで決まる）は、`dp[s]` だけにして 2^N × N に落とす。何番目かは `popcnt(s)` で分かる。
7. N が大きくても、種類の数が 20 以下なら、s を「今までに使った種類の集合」にできる。列を前から見る DP の状態に s を足す。[ABC215 E Chain Contestant](https://atcoder.jp/contests/abc215/tasks/abc215_e) は種類が 10 で、状態は (使った種類の集合, 最後の種類)。
8. 全体をいくつかのグループに分ける問題は、「s のうち t を1つのグループにして、残りの s − t は別に分ける」と考える。s の部分集合 t を全部回す書き方は3つ目の雛形。全体で 3^N 回（N = 16 で約 4 × 10^7）。N が 10 から 12 までなら、分け方をそのまま全部作ってもよい（[グループ分けを全部試す](partition_enum.md)）。全部の s について「s に含まれる集合全部の和」が要るだけなら [全部の集合について、その部分集合の和を求める](subset_sum.md)。

## 雛形

頂点 0 から出て、全部を1回ずつ回って 0 に戻る最小コスト。`d[v][u]` が v から u へのコスト。

```cpp
vvll dp(1LL << n, vll(n, INF));
dp[1][0] = 0;
rep(s, 1LL << n) rep(v, n)
{
    if (dp[s][v] == INF)
        continue;
    rep(u, n)
    {
        if (s >> u & 1)
            continue;
        chmin(dp[s | 1LL << u][u], dp[s][v] + d[v][u]);
    }
}
ll full = (1LL << n) - 1, ans = INF;
rep(v, n) if (dp[full][v] != INF) chmin(ans, dp[full][v] + d[v][0]);
```

- `dp[1][0] = 0;` が「0 だけ使い終わって、今 0 にいる」。
- 戻らなくてよい問題は、最後の行の `+ d[v][0]` を消す。
- どこから始めてもよい問題は、`dp[1][0] = 0;` を `rep(v, n) dp[1LL << v][v] = 0;` に変える（戻らないなら、最後の行の `+ d[v][0]` も消す）。

「i 番目の人に、まだ使っていない u を割り当てる」形。`ok[i][u]` が割り当ててよいか、`P` が割る数。

```cpp
vll dp(1LL << n, 0);
dp[0] = 1;
rep(s, 1LL << n)
{
    ll i = popcnt(s);
    rep(u, n)
    {
        if (s >> u & 1)
            continue;
        if (ok[i][u])
            dp[s | 1LL << u] = (dp[s | 1LL << u] + dp[s]) % P;
    }
}
ll ans = dp[(1LL << n) - 1];
```

全体をグループに分ける形。`good[t]` が「集合 t を1つのグループにしてよいか」。分けるグループの数の最小。

```cpp
vll dp(1LL << n, INF);
dp[0] = 0;
rep(s, 1, 1LL << n)
{
    for (ll t = s; t > 0; t = (t - 1) & s)
    {
        if (good[t])
            chmin(dp[s], dp[s ^ t] + 1);
    }
}
ll ans = dp[(1LL << n) - 1];
```

- `for (ll t = s; t > 0; t = (t - 1) & s)` で、t が「s の部分集合で、空でないもの」を全部回る。
- `s ^ t` は、s から t を取り除いた残り。
- 分け方の数を数えるときは、そのままだと同じ分け方を、グループの順番違いで何度も数える。t を「s の一番下のビットを含むもの」に限る。`ll low = s & -s;` として、条件を `(t & low) && good[t]` にする。

## 例題

- [ABC180 E Traveling Salesman among Aerial Cities](https://atcoder.jp/contests/abc180/tasks/abc180_e)：1つ目の雛形そのまま
- [EDPC O Matching](https://atcoder.jp/contests/dp/tasks/dp_o)：2つ目の雛形そのまま
- [ABC301 E Pac-Takahashi](https://atcoder.jp/contests/abc301/tasks/abc301_e)：スタート・ゴール・お菓子のマスだけを頂点にして、先に [グリッドの BFS](grid_bfs.md) で互いの距離を出す
- [ABC187 F Close Group](https://atcoder.jp/contests/abc187/tasks/abc187_f)：3つ目の雛形そのまま。`good[t]` は「t の中のどの2頂点も辺で結ばれている」
