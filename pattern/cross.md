---
title: 外積で向きを調べる
level: D
words: [3点が同一直線上, 三角形になるか, 時計回り, 反時計回り, 凸かどうか, 点が直線のどちら側か, 三角形の面積, 座標]
---

# 外積で向きを調べる

平面の3点 a、b、c について、「a から b へ進んだあと、c は左にあるか右にあるか、まっすぐ先か」を、整数の掛け算と引き算だけで判定する。

## 兆候

- 3点が一直線に並ぶか。3点で三角形ができるか。
- 点が直線のどちら側にあるか。多角形が凸か。
- 三角形の面積。

## 考える手順

1. 下の `cross(a, b, c)` を計算する。
2. 正なら、c は「a から b へ進む向き」の左側（a → b → c が反時計回り）。負なら右側（時計回り）。0 なら3点は一直線。
3. 絶対値は、三角形 abc の面積の2倍。
4. 割り算、`sqrt`、`atan2` は使わない。実数にすると、ぎりぎりの入力で判定を間違える。

## 雛形

点は `pll` で {x, y}。

```cpp
auto cross = [&](pll a, pll b, pll c) -> ll
{
    return (b.first - a.first) * (c.second - a.second) - (b.second - a.second) * (c.first - a.first);
};
```

- 多角形が凸かどうかは、頂点を順に p0、p1、p2、… として、連続する3点の `cross` が全部同じ符号かを見る。
- 座標の絶対値が 10^9 までなら ll に収まる。それより大きいときは、掛ける前に `__int128` にする。

## 例題

- [ABC224 C Triangle?](https://atcoder.jp/contests/abc224/tasks/abc224_c)：3点の組を全部試し、`cross` が 0 でないものを数える
- [ABC266 C Convex Quadrilateral](https://atcoder.jp/contests/abc266/tasks/abc266_c)：4つの角について、連続する3点の `cross` が全部正か
