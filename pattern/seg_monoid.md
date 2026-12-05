---
title: セグ木に載せるものを決める
level: F
area: query
words: [括弧列, 連続する最長, 最大部分和, 2番目に大きい, 区間をつなげる, モノイド, セグ木, セグメント木, 単位元]
---

# セグ木に載せるものを決める

和・最小・最大で答えられない区間クエリでも、「左半分の情報と右半分の情報から全体の情報を作れる」形にできれば [SegTree](../src/ds/segtree.md) に載る。本体は触らず、載せるものを表す struct を解答に書く。

## 兆候

- 1点更新と区間の質問があり、答えが単純な和や最大ではない。
- 区間を2つに割ったとき、境目をまたぐ分を足せば答えになりそう。

## 考える手順

1. まず、区間の答えそのものを S に入れる。
2. 左の S と右の S から全体の答えを作ろうとしてみて、足りない情報を S に足す。境目をまたぐ分のために、左端から見た情報と右端から見た情報が要ることが多い。
3. 足した情報も左右から作れるか確かめる。作れなければ、さらに足す。
4. 長さ1の区間の S と、空の区間の S（`e()`）を決める。
5. `op(a, b)` は a が左、b が右。左右を入れ替えると結果が変わるものは、この順を守る。

区間更新もあるとき（[LazySegTree](../src/ds/lazy_segtree.md)）は、さらに2つ確かめる。

6. 更新 f を、区間全体の S に直接当てられるか（`mapping`）。区間の長さが要るなら S に持たせる。
7. 更新を2つ続けたものを、1つの F で表せるか（`composition`）。

## 雛形

括弧列が正しいか。S は {合計, 左から足していく途中の最小}。`(` は `{1, 0}`、`)` は `{-1, -1}`。区間が正しい括弧列なのは、合計が 0 で最小が 0 以上のとき。「途中の最小」には、まだ何も足していないときの 0 も含める（だから `(` は `{1, 1}` ではなく `{1, 0}`）。`v` は `vpll`。

```cpp
struct M_Par
{
    using S = pll;
    static S op(S a, S b) { return {a.fi + b.fi, min(a.se, a.fi + b.se)}; }
    static S e() { return {0, 0}; }
};
SegTree<M_Par> seg(v);
```

区間更新つきの形は、lazy_segtree.h の `L_AddSum` などを写して書き換える。

## 例題

- [ABC223 F Parenthesis Checking](https://atcoder.jp/contests/abc223/tasks/abc223_f)：雛形の形
- [ABC473 F A/AB Insertion](https://atcoder.jp/contests/abc473/tasks/abc473_f)：同じく {合計, 途中の最小}
- [ABC343 F Second Largest Query](https://atcoder.jp/contests/abc343/tasks/abc343_f)：{最大, その個数, 2番目, その個数}
- [ABC331 F Palindrome Query](https://atcoder.jp/contests/abc331/tasks/abc331_f)：前から読んだハッシュと、後ろから読んだハッシュ。つなげるときに「基数の（長さ）乗」を掛けるので、それも S に持つ
- [ABC322 F Vacation Query](https://atcoder.jp/contests/abc322/tasks/abc322_f)：区間反転つき。0 と 1 の両方について、左端から・右端から・全体の連続長を持つ
- [ABC357 F Two Sequence Queries](https://atcoder.jp/contests/abc357/tasks/abc357_f)：区間加算つき。{A の和, B の和, A×B の和, 長さ}

## 落とし穴

- 「何と合わせても相手を変えない値」を `e()` に選べないことがある（空でない部分列の最大和など）。そのときは S に「空」の印を持たせ、`op` の最初で、空なら相手をそのまま返す。segtree.h の `M_MaxSubarray` がこの形。
- `composition(f, g)` は「g を先に、f を後に」当てたもの。加算と代入が混ざると順番で結果が変わる（「3 を足してから 5 を代入」は 5、「5 を代入してから 3 を足す」は 8）ので、逆に書くと壊れる。
