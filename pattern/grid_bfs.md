---
title: グリッドの BFS
level: C
area: grid
words: [マス目, グリッド, 迷路, 上下左右, 壁, 最小の移動回数, 壁を壊す, 8 方向, 島の数, かたまりの個数, 連結成分の個数, 障害物, マス目が大きい, 障害物が K 個, 到達できるか判定, 通れないマスが K 個]
---

# グリッドの BFS

マス目の上で、スタートから各マスまでの最小の移動回数を求める。グラフを作らず、マスの座標のまま BFS を書く。

## 兆候

- H 行 W 列のマス目。上下左右（または8方向）の隣へ1回で動ける。通れないマスがある。
- 最小で何回の移動で着くか、どのマスに行けるか。
- H も W も 10^5 以上でマスを全部は見られず、障害物（通れないマス）が K 個だけ与えられる。左上から右下へ到達できるかの判定なら、BFS ではなく下の「マス目が大きく、障害物が K 個だけのとき」。

## 考える手順

1. 動ける方向と、通れないマスの文字を確かめる。
2. 下の雛形を貼り、その2点を合わせる。計算量は O(HW)。
3. 移動に「ただのもの」と「1回と数えるもの」が混ざるなら、2つ目の雛形を使う。
4. マスの位置だけでは次の動きが決まらない（残り回数、向き、鍵など）なら、[状態を頂点にする](state_graph.md)。

## 雛形

上下左右、`#` が壁。`s` がマス目、(sy, sx) がスタート。

```cpp
const vll dy = {0, 1, 0, -1}, dx = {1, 0, -1, 0};
vvll d(h, vll(w, -1));
queue<pll> q;
d[sy][sx] = 0;
q.push({sy, sx});
while (!q.empty())
{
    auto [y, x] = q.front();
    q.pop();
    rep(k, 4)
    {
        ll ny = y + dy[k], nx = x + dx[k];
        if (ny < 0 || ny >= h || nx < 0 || nx >= w)
            continue;
        if (s[ny][nx] == '#' || d[ny][nx] != -1)
            continue;
        d[ny][nx] = d[y][x] + 1;
        q.push({ny, nx});
    }
}
```

- `d[y][x]`：スタートから (y, x) までの最小の移動回数。行けないマスは -1。
- スタートが複数あるときは、`d[sy][sx] = 0;` と `q.push({sy, sx});` の2行を、スタートの数だけ繰り返す。`d` は一番近いスタートからの回数になる（[始点をまとめる](multi_source.md)）。
- 8方向にするときは、`dy = {0, 1, 0, -1, 1, 1, -1, -1}`、`dx = {1, 0, -1, 0, 1, -1, 1, -1}` にして、`rep(k, 4)` を `rep(k, 8)` にする。
- 「壁に囲まれていて、外へ出られないマス」を調べるときは、マス目の周りを空きマスで1周囲んだもの（縦 h + 2、横 w + 2）を作り、その (0, 0) から始める。`d` が -1 のまま残った空きマスが、囲まれているマス。
- つながっているかたまりの個数は、`d` が -1 の空きマスを見つけるたびに、そこをスタートにして数える。

## 雛形（コストが 0 と 1 のとき）

「歩くのはただ、ワープは1回と数える」のように、2種類の移動があるとき（[01-BFS](../src/graph/bfs01.md) を、マス目のまま書いたもの）。下は、歩く（コスト 0）と、周り 5 × 5 マスへのワープ（コスト 1）の例。`dy` と `dx` は上と同じ。

```cpp
vvll d(h, vll(w, INF));
deque<pll> q;
d[sy][sx] = 0;
q.push_back({sy, sx});
auto go = [&](ll y, ll x, ll ny, ll nx, ll c)
{
    if (ny < 0 || ny >= h || nx < 0 || nx >= w || s[ny][nx] == '#')
        return;
    if (d[y][x] + c >= d[ny][nx])
        return;
    d[ny][nx] = d[y][x] + c;
    if (c == 0)
        q.push_front({ny, nx});
    else
        q.push_back({ny, nx});
};
while (!q.empty())
{
    auto [y, x] = q.front();
    q.pop_front();
    rep(k, 4) go(y, x, y + dy[k], x + dx[k], 0);
    rep(i, -2, 3) rep(j, -2, 3) go(y, x, y + i, x + j, 1);
}
```

- `go(y, x, ny, nx, c)`：(y, x) から (ny, nx) へ、コスト c（0 か 1）で動けるとして距離を更新する。
- 問題に合わせるのは、最後の2行（どこへ、コストいくらで動けるか）と、`go` の1行目の「入れないマス」の条件。たとえば「コスト 1 の移動は壁にも入れる」なら、壁の条件を `c == 0 && s[ny][nx] == '#'` にする。
- `d[y][x]`：コストの合計の最小。行けないマスは INF（-1 ではない）。

## 雛形（マス目が大きく、障害物が K 個だけのとき）

上下左右に動いて左上から右下へ行けるかの判定。行けないのは、障害物が8方向（斜めも含む）につながって、「左の辺か下の辺」から「上の辺か右の辺」まで届くときだけ。障害物を頂点にして [Union-Find](../src/graph/uf.md) でつなぐ。O(K log K)。

```cpp
map<pll, ll> id;
rep(i, K) id[{r[i], c[i]}] = i;
UF uf(K + 2);
rep(i, K)
{
    rep(dx, -1, 2) rep(dy, -1, 2)
    {
        auto it = id.find({r[i] + dx, c[i] + dy});
        if (it != id.end())
            uf.unite(i, it->se);
    }
    if (c[i] == 0 || r[i] == h - 1)
        uf.unite(i, K);
    if (r[i] == 0 || c[i] == w - 1)
        uf.unite(i, K + 1);
}
bool can = !uf.same(K, K + 1);
```

`r[i]`、`c[i]` は i 個目の障害物の行と列（0 始まり）、`h`、`w` はマス目の大きさ。頂点 K が「左の辺か下の辺」、K + 1 が「上の辺か右の辺」。`#include "graph/uf.h"` が要る。

- 左下から右上へ行けるかなら、組を「左の辺か上の辺」と「下の辺か右の辺」にする（`r[i] == h - 1` と `r[i] == 0` を入れ替える）。
- 上の辺のどこかから下の辺のどこかへ行けるかなら、組を「左の辺」と「右の辺」だけにする。

## 例題

- [ABC007 C 幅優先探索](https://atcoder.jp/contests/abc007/tasks/abc007_3)：1つ目の雛形そのまま
- [ABC088 D Grid Repainting](https://atcoder.jp/contests/abc088/tasks/abc088_d)：最短経路に使うマス以外を全部塗る。答えは 白マスの数 − (ゴールまでの回数 + 1)
- [ABC383 C Humidifier 3](https://atcoder.jp/contests/abc383/tasks/abc383_c)：スタートが複数
- [ABC176 D Wizard in Maze](https://atcoder.jp/contests/abc176/tasks/abc176_d)：2つ目の雛形そのまま
- [ABC213 E Stronger Takahashi](https://atcoder.jp/contests/abc213/tasks/abc213_e)：2つ目の雛形で、コスト 1 の移動先を「周り 5 × 5 から四隅を除いたマス」にする。コスト 1 のときは壁にも入れるので、`go` の壁の条件を `c == 0 && s[ny][nx] == '#'` にする
- [ABC413 G Big Banned Grid](https://atcoder.jp/contests/abc413/tasks/abc413_g)：H も W も 2 × 10^5 で、障害物が K 個。(1, 1) から (H, W) へ行けるか。3つ目の雛形そのまま（行と列を 0 始まりにして入れる）
