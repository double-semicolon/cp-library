---
title: 外積で向きを調べる
level: D
area: geom
words: [3点が同一直線上, 三角形になるか, 時計回り, 反時計回り, 凸かどうか, 点が直線のどちら側か, 三角形の面積, 角度の順に並べる, 偏角ソート, ccw, 共線, 傾きが等しい, 外積, 多角形の面積, 多角形の重心, 凸多角形, 幾何中心]
---

# 外積で向きを調べる

平面の3点 a、b、c について、「a から b へ進んだあと、c は左にあるか右にあるか、まっすぐ先か」を、整数の掛け算と引き算だけで判定する。

## 兆候

- 3点が一直線に並ぶか。3点で三角形ができるか。
- 点が直線のどちら側にあるか。多角形が凸か。
- 三角形の面積。
- 多角形の面積、重心。

距離・回転・円の話は [点を回す・距離を比べる・円が交わるか](geometry_basic.md)。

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

- 多角形が凸かどうかは、頂点を順に `p[0]`、`p[1]`、… として、i = 0 から n − 1 まで `cross(p[i], p[(i + 1) % n], p[(i + 2) % n])` を計算し、全部が同じ符号かを見る。最後から最初へ戻る組も入れる。
- 座標の絶対値が 10^9 までなら ll に収まる。それより大きいときは、掛ける前に `__int128` にする。

向き（x, y）の列 `ps` を、角度の小さい順に並べる。x 軸の正の向きを 0 度として、反時計回りに 360 度の手前まで。小数を使わない。

```cpp
auto up = [&](const pll &p)
{
    return p.second > 0 || (p.second == 0 && p.first > 0);
};
sort(all(ps), [&](const pll &p, const pll &q)
{
    if (up(p) != up(q))
        return up(p);
    return p.first * q.second - p.second * q.first > 0;
});
```

- `first` が x、`second` が y。(0, 0) は入れない。座標の絶対値は 10^9 まで。
- `up` は、角度が 0 度以上 180 度未満かどうか。

多角形の面積と重心。頂点を順に `p[0]`、…、`p[n - 1]` とする。

```cpp
ll s2 = 0, gx = 0, gy = 0;
rep(i, n)
{
    pll a = p[i], b = p[(i + 1) % n];
    ll c = a.first * b.second - b.first * a.second;
    s2 += c;
    gx += c * (a.first + b.first);
    gy += c * (a.second + b.second);
}
ld cx = (ld)gx / (3 * s2), cy = (ld)gy / (3 * s2);
```

- `s2` は面積の2倍。頂点が反時計回りなら正、時計回りなら負（面積は `abs(s2)` ÷ 2）。
- (cx, cy) は重心（一様な板とみたときの釣り合いの点）。頂点の座標の平均とは違う。
- `s2`・`gx`・`gy` はどれも辺ごとの値の和なので、[累積和](cumsum.md) にしておける。頂点が反時計回りのとき、「u から順に v まで進んだ側」（u から v へ向かう直線の右側）を対角線で切り取った多角形のぶんは、辺 u、u + 1、…、v − 1 の和に、戻りの辺（a = p[v]、b = p[u]）の1本ぶんを足すだけで出る。u > v なら [2周ぶん並べる](circular.md)。
- 累積和は整数のまま持ち、割るのは最後の1回だけにする。小数で累積すると、細い部分を切り取ったときに引き算で桁が消えて誤る。

## 例題

- [ABC224 C Triangle?](https://atcoder.jp/contests/abc224/tasks/abc224_c)：3点の組を全部試し、`cross` が 0 でないものを数える
- [ABC266 C Convex Quadrilateral](https://atcoder.jp/contests/abc266/tasks/abc266_c)：4つの角について、連続する3点の `cross` が全部正か
- [ABC139 F Engines](https://atcoder.jp/contests/abc139/tasks/abc139_f)：向きを角度の順に並べる。答えになる選び方は、角度の順で連続した範囲（一周してつながってもよい）なので、範囲を全部試す
- [ABC472 F Centroid of a Slice](https://atcoder.jp/contests/abc472/tasks/abc472_f)：多角形の面積と重心の雛形を、辺ごとの累積和（2周ぶん）にして、問いごとに切り取る
