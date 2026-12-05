---
title: マス目を回す・ずらして比べる
level: C
area: grid
words: [90 度回転, 回転して一致, 平行移動して一致, 同じ形, 図形を重ねる, 右に 90 度, 反時計回り, 左に 90 度, 180 度, 裏返し, 左右反転, 1マスの行き先]
---

# マス目を回す・ずらして比べる

マス目を 90 度回す式と、「ずらせば同じ形か」を調べる方法。

## 兆候

- 「90 度回転をくり返して一致させられるか」。
- 「平行移動して、'#' の位置をぴったり重ねられるか」。

## 考える手順

1. 回転は 4 回で元に戻る。0 回、1 回、2 回、3 回の4通りを全部試す。
2. 平行移動で一致するかは、'#' の位置を「最初に見つかる '#' からの差」に直した一覧どうしを比べる。
3. 裏返しも許すなら、各行を左右逆にしたものについても同じことをする。

## 雛形

`rot(a)` は、a を時計回りに 90 度回したもの。縦 h 横 w なら、結果は縦 w 横 h。

```cpp
auto rot = [&](const vs &a)
{
    ll h = a.size(), w = a[0].size();
    vs b(w, string(h, '.'));
    rep(i, h) rep(j, w) b[j][h - 1 - i] = a[i][j];
    return b;
};
```

- マス (i, j) は、1回回すと (j, h − 1 − i) に移る。マスごとに回す回数が違う問題は、表をまるごと回さず、この式を必要な回数だけ使う（[ABC375 C Spiral Rotation](https://atcoder.jp/contests/abc375/tasks/abc375_c)）。
- 反時計回りに 90 度は `b[w - 1 - j][i] = a[i][j]`（b は縦 w 横 h）。180 度は `b[h - 1 - i][w - 1 - j] = a[i][j]`（b は縦 h 横 w）。
- 数のマス目なら、`vs` を `vvll` に、`string(h, '.')` を `vll(h)` に変える。
`shape(a)` は、'#' の位置を、最初に見つかる '#' からの差に直した一覧。2つのマス目の `shape` が等しいとき、そのときに限り、平行移動で '#' がぴったり重なる。

```cpp
auto shape = [&](const vs &a)
{
    vpll p;
    rep(i, a.size()) rep(j, a[0].size()) if (a[i][j] == '#') p.pub({i, j});
    for (ll k = (ll)p.size() - 1; k >= 0; k--)
    {
        p[k].first -= p[0].first;
        p[k].second -= p[0].second;
    }
    return p;
};
```

- 回転も平行移動も許すなら、`rep(k, 4) { if (shape(a) == shape(b)) ok = true; a = rot(a); }`

## 例題

- [ABC218 C Shapes](https://atcoder.jp/contests/abc218/tasks/abc218_c)：上の最後の行そのまま
- [ABC298 B Coloring Matrix](https://atcoder.jp/contests/abc298/tasks/abc298_b)：数のマス目なので `rot` を `vvll` 用に変える。4通り作り、条件を満たすものがあるか調べる
