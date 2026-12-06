---
title: ランレングス圧縮
status: 検証済み
level: C
words: [同じ文字が連続, 連続する区間, かたまり, ランレングス, RLE, 連長圧縮, run length, 同じ文字が続く部分]
---

# ランレングス圧縮

同じ値が続いている所を、{値, 続く個数} の組にまとめる。`aabbbc` なら {a, 2}, {b, 3}, {c, 1}。

コード: [rle.h](rle.h)

## 使う兆候

- 「同じ文字が連続している部分」を1つのかたまりとして数える、長さを見る。

## 使い方

```cpp
#include "misc/rle.h"

auto r = rle(s);
for (auto [c, len] : r)
{
}
```

- `s` は `string` でも `vll` でもよい。
- `r` は {値, 続く個数} を前から順に並べたもの。かたまりの個数は `r.size()`。
- O(N)。
- 波かっこの中で、c がそのかたまりの値、len が長さ。
- かたまりの位置が要るときは、ループの前に `ll pos = 0;` を置き、波かっこの最後に `pos += len;` と書く。波かっこの中で、そのかたまりは s の `[pos, pos + len)`。

## 例題

- [ABC143 C Slimes](https://atcoder.jp/contests/abc143/tasks/abc143_c)：`rle(s).size()`
- [ABC259 C XX to XXX](https://atcoder.jp/contests/abc259/tasks/abc259_c)：S と T を両方 `rle` にかける。かたまりの数と文字が同じで、長さは「同じ」か「S 側が 2 以上で、T 側のほうが長い」
- [ABC329 C Count xxx](https://atcoder.jp/contests/abc329/tasks/abc329_c)：文字ごとに、かたまりの長さの最大を足す

検証: [test/dp/lis_test.cpp](../../test/dp/lis_test.cpp)（元に戻して一致することを確認）
