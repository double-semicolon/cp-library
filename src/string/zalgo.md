---
title: Z アルゴリズム
status: 検証済み
level: F
words: [先頭と一致する長さ, 文字列の中から探す, 接頭辞, 共通接頭辞, 周期, Z algorithm, Z配列, 文字列検索, KMP, 最小の周期, くり返しでできている, 最短の回文, 回文にする, 末尾に追加して回文]
---

# Z アルゴリズム

文字列 s の各位置 i について、「i 文字目から始まる部分」と「s 全体」が先頭から何文字一致するかを、全部まとめて O(N) で求める。

コード: [zalgo.h](zalgo.h)

## 使う兆候

- 文字列 t が、文字列 s のどこに現れるかを全部調べる。
- 「先頭の何文字かと同じものが、後ろにも出てくるか」。くり返しの周期。

## 使えないとき

- 先頭とではなく、好きな2か所どうしが何文字一致するか、等しいかを調べる → [ローリングハッシュ](rhash.md)

## 使い方

```cpp
#include "string/zalgo.h"

vll z = z_algo(s);
```

- `z[i]`：s の i 文字目から始まる部分と、s 全体とで、先頭から一致する文字数。`z[0]` は s の長さ。
- `s` は `string` でも `vll` でもよい。

t が s のどこに現れるかを調べるときは、t と s を、どちらにも出てこない文字でつないで渡す。

```cpp
ll m = t.size();
vll z = z_algo(t + "$" + s);
vll pos;
rep(i, s.size()) if (z[m + 1 + i] >= m) pos.pub(i);
```

`pos` に、s の中で t が始まる位置が全部入る。

- くり返しの周期：`p + z[p] == n` となる p（1 以上 n 未満）が、「p 文字ずらすと重なる」ずれ幅。その最小が最小の周期（無ければ n）。同じものをぴったり並べて作れるのは、さらに `n % p == 0` のとき。
- `vll` で探すときは、`"$"` の代わりに、どちらにも出てこない数（-1 など）を1個はさむ。

末尾に文字を足して最短の回文にするときは、「途中から最後まで」が回文になっている一番長い所を探す。s を逆順にした r を前につなぐと、k 文字目から最後までが回文なのは `z[n + 1 + k] == n - k` のとき。その最小の k について、先頭 k 文字を逆順にして末尾に足す。

```cpp
ll n = s.size();
string r = s;
reverse(all(r));
vll z = z_algo(r + "$" + s);
ll k = 0;
while (z[n + 1 + k] < n - k) k++;
string t = s + r.substr(n - k);
```

- 先頭に足すなら、`z_algo(s + "$" + r)` に変え、最後の行を `r.substr(0, k) + s` にする（回文になっている一番長い先頭の部分を探すことになる）。
- 足す文字数の最小は k。s が空のときは、先に除く。

## 例題

- [ABC141 E Who Says a Pun?](https://atcoder.jp/contests/abc141/tasks/abc141_e)：s の i 文字目以降を取り出して `z_algo` に渡すのを、全部の i でやる（N が 5000 なので N 回呼べる）。`min(z[j], j)` の最大が答え
- [ABC257 G Prefix Concatenation](https://atcoder.jp/contests/abc257/tasks/abc257_g)：雛形と同じく `S + "$" + T` を渡して、T の各位置から S の先頭と何文字一致するかを出す（区切りを入れないと、S の長さを超えた値が出る）

- [ABC398 F ABCBA](https://atcoder.jp/contests/abc398/tasks/abc398_f)：S で始まる最短の回文。最短の回文の雛形そのまま（`t` が答え）

検証: [test/math/matrix_test.cpp](../../test/math/matrix_test.cpp)（1文字ずつ比べる愚直と突き合わせ）
