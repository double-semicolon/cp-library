---
title: ローリングハッシュ
status: 検証済み
level: F
words: [部分文字列が等しいか, 同じ文字列が2回現れる, 回文かどうか, 文字列の比較を高速に, ハッシュ, ロリハ, Rolling Hash, 何文字一致するか, LCP, 回文判定]
---

# ローリングハッシュ

文字列の好きな区間を「その中身を表す1つの数」に O(1) で変える。2つの区間の数が同じなら、中身の文字列も同じとみなせる。

コード: [rhash.h](rhash.h)

## 使う兆候

- 部分文字列どうしが等しいかを、たくさんの組について調べる。1文字ずつ比べると間に合わない。
- 部分文字列をたくさん `set` や `map` に入れたい。

## 使い方

最初に1回書く。O(N)。

```cpp
#include "string/rhash.h"

RHash rh(s);
```

比べたい所で呼ぶ。

```cpp
bool f = rh.get(l, r) == rh.get(l2, r2);
```

- `rh.get(l, r)`：s の l 文字目から r − 1 文字目までを表す数（型は `ull`）。
- 中身が同じ文字列なら必ず同じ数になる。違う文字列が同じ数になることは、まず起きない。`s` は `string` でも `vll` でもよい（負の値があってもよい）。
- 別の文字列から作った `RHash` の値とも比べられる（`RHash rt(t);` として `rh.get(l, r) == rt.get(l2, r2)`）。
- 部分文字列が回文かどうかは、s を逆順にした文字列でも `RHash` を作って比べる。`string t(s.rbegin(), s.rend()); RHash rt(t);` として、s の `[l, r)` が回文なのは `rh.get(l, r) == rt.get(n - r, n - l)` のとき（n は s の長さ）。
- 数は実行するたびに変わる（毎回違う乱数を使う）。数そのものを出力や答えに使わない。
- 途中で文字を書き換える問題には使えない。その場合は [セグ木に載せるものを決める](../../pattern/seg_monoid.md)。

s の i 文字目からと j 文字目からが、先頭から何文字一致するかは、長さで二分探索する。

```cpp
ll ok = 0, ng = min(n - i, n - j) + 1;
while (ng - ok > 1)
{
    ll m = (ok + ng) / 2;
    (rh.get(i, i + m) == rh.get(j, j + m) ? ok : ng) = m;
}
```

- `ok` が一致する文字数。1回 O(log N)。
- その次の1文字（`s[i + ok]` と `s[j + ok]`）を比べれば、2つの部分文字列の辞書順の大小も分かる。
- 比べる相手がいつも s の先頭なら、[Z アルゴリズム](zalgo.md) が全部の位置のぶんを O(N) で出す。

## 例題

- [ABC284 F ABCBAC](https://atcoder.jp/contests/abc284/tasks/abc284_f)：切れ目 i を全部試し、「前後をつないだ文字列」と「真ん中を逆順にした文字列」が等しいかを調べる。つないだ文字列は作らず、前の i 文字どうし、後ろの N − i 文字どうしの2回に分けて比べる
- [ABC141 E Who Says a Pun?](https://atcoder.jp/contests/abc141/tasks/abc141_e)：長さを [二分探索](../../pattern/answer_bsearch.md) し、その長さの部分文字列の数と位置を `map` に入れて、重ならずに2回出るか調べる

検証: [test/math/matrix_test.cpp](../../test/math/matrix_test.cpp)（全部の区間の組を、文字列そのものの比較と突き合わせ）
