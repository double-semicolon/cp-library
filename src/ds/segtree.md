---
title: セグメント木
status: 検証済み
level: E
words: [1点更新, 区間の最小, 区間の最大, 区間取得, 条件を満たす最初の位置, RMQ, セグ木, セグメントツリー, Segment Tree, 区間最小, 区間最大, セグ木上の二分探索]
---

# セグメント木

1点を書き換えながら、区間をまとめた値（最小・最大・和など）を O(log N) で取る。

コード: [segtree.h](segtree.h)

## 使う兆候

- 1点更新と区間の質問があり、聞かれるのが和以外（和だけなら [BIT](bit.md) が短い）。
- 更新が無くても、区間の最小・最大を何度も聞かれる。
- 「l から右に見ていって、条件を満たさなくなる最初の位置」。
- DP の遷移元が連続した範囲（→ [DP の遷移が区間](../../pattern/range_dp.md)）。

## 使えないとき

- 区間にまとめて足す・書き換える → [遅延セグメント木](lazy_segtree.md)。道具の選び方は [区間クエリ](../../guide/range_query.md)
- 添字が 10^9 まであり、先に全部読めないので座標圧縮もできない → [動的セグメント木](../../pattern/dyn_segtree.md)

## 使い方

区間の最小を取る例。

最初に1回書く。

```cpp
#include "ds/segtree.h"

SegTree<M_Min> seg(a);
```

- `<M_Min>` で「区間をどうまとめるか」を選ぶ。選べるものは下の「まとめ方の一覧」。
- `a` は `vll`。元の列をそのまま渡す。全部 0 から始めるなら `SegTree<M_Min> seg(vll(n, 0));`。

クエリごとに、必要なものを呼ぶ。

```cpp
seg.set(p, x);
ll m = seg.prod(l, r);
```

- `seg.set(p, x)`：a[p] を x に書き換える。
- `seg.prod(l, r)`：a[l] から a[r - 1] までをまとめた値（この例なら最小）。
- 問題文の「i 番目」（1始まり）は `seg.set(i - 1, x)`、「l 番目から r 番目まで」は `seg.prod(l - 1, r)`。

ほかの呼び方。

| 呼び方 | 意味 | 計算量 |
|---|---|---|
| `seg.get(p)` | a[p] | O(1) |
| `seg.chop(p, x)` | a[p] を「今の値と x をまとめたもの」にする。`M_Sum` なら x を足す、`M_Max` なら大きいほうを残す | O(log N) |
| `seg.all_prod()` | 全体をまとめた値 | O(1) |
| `seg.max_right(l, f)` | l から右へ伸ばして、`f(prod(l, r))` が true のままでいられる最大の r | O(log N) |
| `seg.min_left(r, f)` | r から左へ伸ばして、`f(prod(l, r))` が true のままでいられる最小の l | O(log N) |
| `SegTree<M> seg(n)` | 長さ n で、全要素を「空の値」（最小なら INF、和なら 0）にして作る | O(N) |

`set` と `prod` は O(log N)、作るのは O(N)。

## 何を載せるか

- 区間の最小・最大・和など → 元の列をそのまま載せる。
- 区間の全部が条件を満たすか → 満たす位置を 1、満たさない位置を 0 にして `M_Min`。`prod` が 0 でなければ全部満たす。
- 区間に条件を満たすものが何個あるか → 同じ 0/1 を `M_Sum`。
- 区間に現れる文字の種類 → 文字ごとに別のビットを立てた数（`1LL << (c - 'a')`）を `M_Or`。種類数は `popcnt(seg.prod(l, r))`。
- どれでもない → 下の「自分で作るとき」。

## まとめ方の一覧

| `<>` に書くもの | まとめ方 | 渡す vector の中身 |
|---|---|---|
| `M_Sum` | 和 | a[i] |
| `M_Min` | 最小 | a[i] |
| `M_Max` | 最大 | a[i] |
| `M_Xor` | xor | a[i] |
| `M_Or` | ビットごとの or | a[i] |
| `M_And` | ビットごとの and | a[i] |
| `M_Gcd` | 最大公約数 | a[i] |
| `M_MinIdx` | 最小とその位置（同じ値なら左） | `vpll` で {a[i], i}。`prod` は {最小, 位置} |
| `M_MaxIdx` | 最大とその位置（同じ値なら左） | `vpll` で {a[i], -i}。`prod` は {最大, -位置} |
| `M_Affine<998244353>` | 一次関数 ax+b を左から順に当てたもの | `vpll` で {a, b}。x に当てた値は `M_Affine<998244353>::eval(seg.prod(l, r), x)`。`<>` の中には割る数そのものを書く（`MOD` と書くと、テンプレートの 10^9 + 7 になる）。a と b は 0 以上・割る数未満にして渡す |
| `M_MaxSubarray` | 空でない連続部分列の和の最大 | `vector<M_MaxSubarray::S>` で {a[i], a[i], a[i], a[i]}。答えは `seg.prod(l, r).best` |

- `M_MinIdx`・`M_MaxIdx`・`M_MaxSubarray` は、`set` も同じ形で渡す：`seg.set(p, {x, p})`、`seg.set(p, {x, -p})`、`seg.set(p, {x, x, x, x})`。
- 元の列を1始まり（a[0] が空き）のまま渡すと、a[0] も要素として混ざる。0 始まりにして渡すか、a[0] に `e()` と同じ値（最小なら INF、和なら 0）を入れる。

## 条件を満たす端を探す

`SegTree<M_Sum>` で、l から足していって、和が初めて k 以上になる位置。

```cpp
ll r = seg.max_right(l, [&](ll s) { return s < k; });
```

- 返ってくる r は、「`[l, r)` の和は k 未満で、r 番目まで足すと k 以上になる」位置。最後まで足しても届かなければ n。
- `SegTree<M_Min>` で、l 以降で最初に x 以下になる位置は `seg.max_right(l, [&](ll m) { return m > x; })`（無ければ n）。
- `SegTree<M_Max>` で、r より前で最後に x 以上になる位置は `seg.min_left(r, [&](ll m) { return m < x; }) - 1`（無ければ -1）。

## 自分で作るとき

一覧に無いまとめ方は、次の形の struct を解答に書いて `SegTree<M_Mul>` のように使う。セグ木の本体は触らない。下は「積を P で割った余り」。名前は、一覧にあるものと重ならないようにする。

```cpp
struct M_Mul
{
    using S = ll;
    static S op(S a, S b) { return a * b % P; }
    static S e() { return 1; }
};
```

| 書くもの | 意味 |
|---|---|
| `S` | 載せる値の型 |
| `op(a, b)` | 左の区間をまとめた値 a と、右の区間をまとめた値 b から、つなげた区間の値を作る |
| `e()` | 空の区間の値。何と `op` しても相手が変わらない値にする |

S に何を入れるかの考え方は [セグ木に載せるものを決める](../../pattern/seg_monoid.md)。

## 落とし穴

- `max_right` と `min_left` の f は、`f(e())` が true でなければならない（false だと assert で止まる）。たとえば `M_Sum` で「l から足していって和が初めて k 以上になる位置」が欲しいとき、f を `s >= k` と書くと f(0) が false になる。`s < k` と書き、返ってきた r がその位置（r == n なら最後まで足しても届かない）。

## 例題

- [ABC185 F Range Xor Query](https://atcoder.jp/contests/abc185/tasks/abc185_f)：`SegTree<M_Xor>`。書き換えは `seg.set(x, seg.get(x) ^ y)`
- [ABC157 E Simple String Queries](https://atcoder.jp/contests/abc157/tasks/abc157_e)：`SegTree<M_Or>` に `1LL << (c - 'a')` を載せる。種類数は `prod` の立っているビットの数
- [ACL Practice J Segment Tree](https://atcoder.jp/contests/practice2/tasks/practice2_j)：`SegTree<M_Max>`。x 以降で最初に v 以上になる位置は `seg.max_right(x, [&](ll m) { return m < v; })`

検証: [test/ds/segtree_test.cpp](../../test/ds/segtree_test.cpp)（一覧の全部を愚直と突き合わせ）
