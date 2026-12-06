---
title: 座標圧縮
status: 検証済み
level: D
words: [値が大きい, 10^9, 大小関係だけ, 座圧, 圧縮, 順位に置き換える, compress]
---

# 座標圧縮

大きな値や座標を、大小関係を保ったまま 0, 1, 2, … の番号に置き換える。

コード: [compress.h](compress.h)

## 使う兆候

- 値や座標が 10^9 まであるが、個数は 2×10^5 程度しかない。
- その値を配列・BIT・セグ木の添字に使いたい。使い方の例は [値を添字にする](../../pattern/value_index.md)。

## 使い方

```cpp
#include "misc/compress.h"

Compress cp(a);
ll m = cp.size();
rep(i, n) a[i] = cp.id(a[i]);
```

- 1行目：出てくる値を全部入れた `vll` を渡す。
- 2行目：番号は 0 から m - 1 になる。m を BIT やセグ木の長さに使う。
- 3行目：a の中身を番号に置き換える。

| 呼び方 | 意味 | 計算量 |
|---|---|---|
| `Compress cp(v)` | `vll` から作る | O(N log N) |
| `cp.size()` | 値の種類数 | O(1) |
| `cp.id(x)` | x の番号。x が入っていなければ、x より大きい最小の値の番号（どの値よりも大きければ `cp.size()`） | O(log N) |
| `cp.val(i)` | 番号 i の元の値 | O(1) |

## 落とし穴

- 後でクエリに出てくる値も、作る前に全部入れておく。入れていない値に `id` を使うと、別の値と同じ番号になる。
- 番号の差は元の差ではない。長さや距離が要るときは `cp.val(i + 1) - cp.val(i)` のように元の値に戻して計算する（[ABC188 D](https://atcoder.jp/contests/abc188/tasks/abc188_d) を圧縮で解く場合など）。
- 値が lo 以上 hi 以下のものの番号の範囲は `[cp.id(lo), cp.id(hi + 1))`。lo や hi そのものが入っていなくてもよい。

## 例題

- [ABC213 C Reorder Cards](https://atcoder.jp/contests/abc213/tasks/abc213_c)：行の番号と列の番号を別々に `Compress` にかけ、`id` に 1 を足して出力する

検証: [test/misc/compress_test.cpp](../../test/misc/compress_test.cpp)（愚直と突き合わせ）
