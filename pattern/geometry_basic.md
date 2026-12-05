---
title: 点を回す・距離を比べる・円が交わるか
level: D
area: geom
words: [反時計回りに d 度回転, 距離が D 以下, 円が交わる, 円周が共有点を持つ, 正多角形の頂点, ユークリッド距離]
---

# 点を回す・距離を比べる・円が交わるか

座標の問題でよく使う式。距離の比べ合いは、2乗どうしで比べれば整数のまま済む。

## 兆候

- 「距離が D 以下」「いちばん遠い2点」。
- 「点を原点の周りに d 度回す」「正 N 角形の、となりの頂点」。
- 「2つの円が交わるか」「円をたどって行けるか」。

## 考える手順

1. 距離を比べるだけなら、ルートを取らずに、2乗どうしで比べる。整数のまま計算でき、誤差が出ない。
2. 点を回すときは、回す中心を引いて、原点の周りで回し、中心を足し戻す。
3. 2つの円は、中心の間の距離を d、半径を r1、r2 とすると、「r1 と r2 の差」≦ d ≦「r1 と r2 の和」のとき、そのときに限り、共有点を持つ。これも2乗で比べる。

## 雛形

2点の距離の2乗。距離が D 以下かどうかは、`d2(x1, y1, x2, y2) <= D * D`。

```cpp
auto d2 = [&](ll x1, ll y1, ll x2, ll y2)
{
    return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
};
```

点 (x, y) を、点 (cx, cy) の周りに、反時計回りに deg 度回した点 (nx, ny)。

```cpp
ld th = deg * acosl(-1) / 180;
ld nx = cx + (x - cx) * cosl(th) - (y - cy) * sinl(th);
ld ny = cy + (x - cx) * sinl(th) + (y - cy) * cosl(th);
```

- 90 度だけ回すなら小数は要らない。原点の周りで、(x, y) は (-y, x) に移る。
- x, y, cx, cy は `ld` にしておく。

2つの円（中心 (x1, y1) で半径 r1、中心 (x2, y2) で半径 r2）が共有点を持つか。

```cpp
ll dd = d2(x1, y1, x2, y2);
bool hit = (r1 - r2) * (r1 - r2) <= dd && dd <= (r1 + r2) * (r1 + r2);
```

- 片方がもう片方の内側にすっぽり入っていて触れていないときは、false になる。
- 座標と半径が 10^9 までなら、2乗しても ll に収まる。

## 例題

- [ABC259 B Counterclockwise Rotation](https://atcoder.jp/contests/abc259/tasks/abc259_b)：2つ目の雛形で、中心を原点にする
- [ABC197 D Opposite](https://atcoder.jp/contests/abc197/tasks/abc197_d)：p0 と反対側の頂点の真ん中が中心。p0 を中心の周りに 360 ÷ N 度回す
- [ABC259 D Circumferences](https://atcoder.jp/contests/abc259/tasks/abc259_d)：共有点を持つ円どうしを [Union-Find](../src/graph/uf.md) でつなぎ、始点が乗っている円と終点が乗っている円が同じグループかを見る
