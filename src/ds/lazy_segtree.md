---
title: 遅延セグメント木
status: 検証済み
level: F
words: [区間更新, 区間加算, 区間代入, 区間反転, 区間取得, 遅延評価, 遅延セグ木, 遅延セグメントツリー, 区間 chmin, 区間 chmax, 区間アフィン, 0 未満にならない, あるだけ全部, k 個未満ならあるだけ, 在庫, 区間から k ずつ引く, 最大値とその個数]
---

# 遅延セグメント木

区間をまとめて書き換え（加算・代入など）ながら、区間をまとめた値を O(log N) で取る。

コード: [lazy_segtree.h](lazy_segtree.h)

## 使う兆候

- 区間への更新と、区間の質問の両方がある。

## 使えないとき

- 区間に加算して1点の値を見るだけなら、[BIT](bit.md) に差分を入れるほうが短い。
- 更新が1点だけなら [SegTree](segtree.md)。区間への更新に見えても、1点の更新に言い換えられることがある（→ [区間クエリ](../../guide/range_query.md) の「まず確かめること」）。

## 使い方

区間に足して、区間の和を取る例。

最初に1回書く。

```cpp
#include "ds/lazy_segtree.h"

vector<SL> v(n);
rep(i, n) v[i] = {a[i], 1};
LazySegTree<L_AddSum> seg(v);
```

- `<L_AddSum>` で「区間に何をして、何を取るか」を選ぶ。選べるものは下の「種類の一覧」。
- 和を取る種類は、この例のように `vector<SL>` に {値, 1} を入れて渡す。それ以外の種類は `vll` の a をそのまま渡す（`LazySegTree<L_AddMin> seg(a);`）。どちらかは一覧の「渡す vector の中身」に書いてある。`L_AddMinCnt` だけは `vpll`。

クエリごとに、必要なものを呼ぶ。

```cpp
seg.apply(l, r, x);
ll s = seg.prod(l, r).s;
```

- `seg.apply(l, r, x)`：a[l] から a[r - 1] までの全部に x を足す。3つ目に何を渡すかは種類ごとに決まっている（一覧の「apply の3つ目」）。
- `seg.prod(l, r)`：a[l] から a[r - 1] までをまとめた値。和を取る種類は `.s` を付ける。
- 問題文の「l 番目から r 番目まで」（1始まり）は `seg.apply(l - 1, r, x)`、`seg.prod(l - 1, r)`。

ほかの呼び方は [SegTree](segtree.md) と同じ（`set`、`get`、`all_prod`、`max_right`、`min_left`）。`chop` は無い。どれも O(log N)。

- 和を取る種類では、`set` は `seg.set(p, {x, 1})`（長さの 1 を忘れると、そのあとの区間への足し算が効かなくなる）、`get` は `seg.get(p).s`、`max_right` に渡す関数は `[&](SL x) { return x.s < k; }`。
- `seg.apply(p, f)` と2つだけ渡すと、位置 p の1点だけに当たる。`L_FlipSum` で `seg.apply(l, r)` と書くと、`true` を忘れたのにコンパイルが通り、l の1点だけが反転する。必ず `seg.apply(l, r, true)` と3つ書く。

## 種類の一覧

| `<>` に書くもの | apply の3つ目 | apply で起きること | prod で取れるもの | 渡す vector の中身 |
|---|---|---|---|---|
| `L_AddMin` | 足す数 | 全部に足す | 最小 | a[i] |
| `L_AddMax` | 足す数 | 全部に足す | 最大 | a[i] |
| `L_AddSum` | 足す数 | 全部に足す | 和（`.s`） | {a[i], 1} |
| `L_UpdMin` | 入れる値 | 全部をその値にする | 最小 | a[i] |
| `L_UpdMax` | 入れる値 | 全部をその値にする | 最大 | a[i] |
| `L_UpdSum` | 入れる値 | 全部をその値にする | 和（`.s`） | {a[i], 1} |
| `L_ChminMin` | 上限 x | x より大きいものを x にする | 最小 | a[i] |
| `L_ChmaxMax` | 下限 x | x より小さいものを x にする | 最大 | a[i] |
| `L_AffineSum<998244353>` | `pll` の {b, c} | 全部を b×a[i]+c にする | 和を 998244353 で割った余り（`.s`） | {a[i], 1}。`<>` の中には割る数そのものを書く（`MOD` と書くと 10^9 + 7 になる）。b、c、a[i] は 0 以上・割る数未満（引くときは「割る数 − c」） |
| `L_FlipSum` | `true` | 0 と 1 を入れ替える | 1 の個数（`.s`） | {a[i], 1}。a[i] は 0 か 1 |
| `L_AddMinCnt` | 足す数 | 全部に足す | `pll` の {最小, 最小の個数} | `vpll` で {a[i], 1} |

- {最大, 最大の個数} が要るときは、符号を反転して `L_AddMinCnt` を使う（入れる値と足す数に −1 を掛け、取れた最小にも −1 を掛ける）。

## 自分で作るとき

一覧に無い種類は、いちばん近いものを lazy_segtree.h から解答に写して書き換える。本体は触らない。`L_AddSum` の中身は次のとおり。写すときは名前を変える（同じ名前のままだとコンパイルエラーになる）。

```cpp
struct L_AddSum
{
    using S = SL;
    using F = ll;
    static S op(S a, S b) { return {a.s + b.s, a.len + b.len}; }
    static S e() { return {0, 0}; }
    static S mapping(F f, S x) { return {x.s + f * x.len, x.len}; }
    static F composition(F f, F g) { return f + g; }
    static F id() { return 0; }
};
```

| 書くもの | 意味 | `L_AddSum` では |
|---|---|---|
| `S` | 区間をまとめた値の型 | {和, 長さ} |
| `F` | 更新の型。`apply` の3つ目に渡すもの | 足す数 |
| `op(a, b)` | 左の区間の値 a と右の区間の値 b から、つなげた区間の値を作る | 和どうし、長さどうしを足す |
| `e()` | 空の区間の値 | {0, 0} |
| `mapping(f, x)` | 値が x の区間の全部に更新 f を当てたときの、新しい値 | 和に f×長さ を足す |
| `composition(f, g)` | 「g を当ててから f を当てる」を1回の更新にしたもの | f + g |
| `id()` | 何も変えない更新 | 0 |

何を S と F にするかの考え方は [セグ木に載せるものを決める](../../pattern/seg_monoid.md)。

## 越えた要素だけ1つずつ処理する

区間にまとめて足し引きするが、しきい値を越えた要素だけ別の扱いになるとき（「k 個ずつ取る。k 個未満ならあるだけ全部」「0 未満にはならない」）。ふつうに区間へ足し、越えた要素を `max_right` で1つずつ探して直す。直した要素は、二度と引っかからない値（`INF`）にする。1つの要素が引っかかるのは1回だけなので、探す回数は全部で N + Q 回、O((N + Q) log N)。

例は「[l, r) の各商品から k 個ずつ取る。在庫が k 個未満の商品からは、あるだけ全部取る。取った個数の合計を答える」。`a` は在庫の `vll`。[BIT](bit.md) には、在庫が残っている商品に 1 を入れる。

```cpp
LazySegTree<L_AddMin> seg(a);
BIT bit(n);
rep(i, n) bit.add(i, 1);
auto take = [&](ll l, ll r, ll k)
{
    ll res = bit.prod(l, r) * k;
    seg.apply(l, r, -k);
    while (true)
    {
        ll j = seg.max_right(l, [&](ll x) { return x > 0; });
        if (j >= r)
            break;
        res += seg.get(j);
        seg.set(j, INF);
        bit.add(j, -1);
    }
    return res;
};
```

- `res` は、まず「在庫が残っている商品の数 × k」。在庫が 0 以下になった商品 j を見つけるたびに、取りすぎた分（`seg.get(j)` は 0 以下）を戻す。
- 上限を越えたものを探すなら `L_AddMax` にして、`x > 0` を `x <= 上限`、`INF` を `-INF` に変える。
- 越えた要素が消えずに何度も引っかかる形では、回数を抑えられないので使えない。

## 落とし穴

- `seg(n)` で作ると全要素が `e()` になる。和を取る種類は長さが 0 になるので、加算しても和が増えない。最小を取る種類は INF になり、加算しても INF のまま。0 から始めたいときも、`{0, 1}` や `0` を並べた vector を渡して作る。

## 例題

- [ACL Practice K Range Affine Range Sum](https://atcoder.jp/contests/practice2/tasks/practice2_k)：`L_AffineSum<998244353>`。`seg.apply(l, r, {b, c})` と `seg.prod(l, r).s`
- [典型90 029 Long Bricks](https://atcoder.jp/contests/typical90/tasks/typical90_ac)：`L_UpdMax`。`ll h = seg.prod(l, r) + 1;` を出力して `seg.apply(l, r, h);`
- [ABC426 F Clearance](https://atcoder.jp/contests/abc426/tasks/abc426_f)：「越えた要素だけ1つずつ処理する」の雛形そのまま。クエリごとに `take(l - 1, r, k)` を出力

検証: [test/ds/lazy_segtree_test.cpp](../../test/ds/lazy_segtree_test.cpp)（一覧の全部を愚直と突き合わせ）
