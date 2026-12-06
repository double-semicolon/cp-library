---
title: 上位 K 個の和
status: 検証済み
level: E
words: [大きい方からK個の和, 小さい方からK個の和, K番目に大きい値, 値を追加・削除しながら, 中央値, 上位K個, K 番目に大きい値, 大きいほうから K 個の和]
---

# 上位 K 個の和

値を入れたり消したりしながら、「今入っている値のうち、大きいほうから K 個の合計」と「K 番目に大きい値」をいつでも O(1) で読めるようにする。出し入れは1回 O(log N)。

コード: [topk.h](topk.h)

## 使う兆候

- 値の集まりが少しずつ変わり（1つ書き換える、窓が1つずれる）、そのたびに上位 K 個の和や K 番目の値を答える。
- 毎回並べ替えると間に合わない。

## 使えないとき

- 値を入れるだけで消さない（K 個を超えたら一番小さいものを捨てるだけ） → `priority_queue` で足りる。[選べる候補から一番よいものを取る](../../pattern/pq_greedy.md)

## 使い方

最初に1回書く。

```cpp
#include "ds/topk.h"

TopK tk(k);
rep(i, n) tk.insert(a[i]);
```

変わるたびに呼ぶ。

```cpp
tk.erase(x);
tk.insert(y);
ll s = tk.tot;
ll v = *tk.hi.begin();
```

- `tk.insert(y)`：y を1個入れる。
- `tk.erase(x)`：x を1個消す。x が入っていないときに呼んではいけない。
- `tk.tot`：大きいほうから k 個の合計。入っている個数が k 未満なら、全部の合計。
- `*tk.hi.begin()`：k 番目に大きい値。k が 1 以上で、k 個以上入っているときだけ読む。
- 列の p 番目を y に書き換える操作は、`tk.erase(a[p]); tk.insert(y); a[p] = y;` の3つでひと組。
- 「小さいほうから k 個の合計」が欲しいときは、値の符号を反転して入れ、`-tk.tot` を読む。
- 途中で k を変えるときは、`tk.k = 新しい値; tk.fix();` と書く。変えた個数 × O(log N) かかる。
- 中央値は、入っている個数 m が決まっているなら `TopK tk((m + 1) / 2);` の `*tk.hi.begin()`（m が偶数なら、真ん中2つのうち大きいほう）。個数が変わるなら、出し入れのたびに `tk.k = (tk.size() + 1) / 2; tk.fix();`。

## 例題

- [ABC306 E Best Performances](https://atcoder.jp/contests/abc306/tasks/abc306_e)：書き換えのたびに `tk.tot` を出力
- [ABC281 E Least Elements](https://atcoder.jp/contests/abc281/tasks/abc281_e)：長さ M の窓を1つずつずらす。小さいほうから K 個なので符号を反転する
- [ABC376 E Max × Sum](https://atcoder.jp/contests/abc376/tasks/abc376_e)：A の小さい順に並べ、i 番目を A の最大と決める。それより前の B のうち小さいほうから K − 1 個の和を読み、B_i を足す

検証: [test/ds/topk_test.cpp](../../test/ds/topk_test.cpp)（毎回並べ替える愚直と突き合わせ）
