---
title: セグ木に載せるものを決める
level: F
area: query
words: [括弧列, 連続する最長, 最大部分和, 2番目に大きい, 区間をつなげる, モノイド, セグ木, セグメント木, 単位元, 変更するたびに何通り, 更新のたびに数える, 書き換えるたびに最短, 更新のたびに答える, 行列をセグ木に載せる, DP をセグ木に載せる, 3 行 N 列, 1点更新 数え上げ, 昇順に並べたときの奇数番目の総和, 奇数番目の和]
---

# セグ木に載せるものを決める

和・最小・最大で答えられない区間クエリでも、「左半分の情報と右半分の情報から全体の情報を作れる」形にできれば [SegTree](../src/ds/segtree.md) に載る。本体は触らず、載せるものを表す struct を解答に書く。

## 兆候

- 1点更新と区間の質問があり、答えが単純な和や最大ではない。
- 区間を2つに割ったとき、境目をまたぐ分を足せば答えになりそう。
- 1か所を書き換えるたびに、前から順に決まる DP の最後の値（何通り、最短）を聞かれる。DP の状態の数が小さい（2〜4 個。3 行 N 列のグリッドなど）。下の「DP を載せる」の雛形。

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

DP を載せる（書き換えのたびに DP の答えを聞かれる）。先に、セグ木を使わない O(N) の DP を考える。その位置 i の1歩ぶんを、K×K の表 `v[i]` にする。`v[i][a][b]` は「i の直前の状態が a のとき、i の直後に状態 b になる通り数」（なれないなら 0）。`K` は状態の数、`v` は `vector<M_Mat::S>`。

```cpp
const ll K = 2;
struct M_Mat
{
    using S = array<array<ll, K>, K>;
    static S op(S a, S b)
    {
        S c{};
        rep(i, K) rep(j, K) rep(k, K) c[i][j] = (c[i][j] + a[i][k] * b[k][j]) % P;
        return c;
    }
    static S e()
    {
        S c{};
        rep(i, K) c[i][i] = 1;
        return c;
    }
};
SegTree<M_Mat> seg(v);
```

- 書き換えは、位置 p の表 m を作り直して `seg.set(p, m)`。
- 答えは `seg.all_prod()[a][b]`（a は初めの状態、b は終わりの状態）。終わりがどれでもよいなら b について足す。
- 1回の `op` が K^3 なので、全体で O(K^3 (N + Q log N))。
- 1歩ぶんではなく「区切りから次の区切りまで」を1つの表にするとき（値が決まっている位置で区切る、など）は、表を区切りの右端の位置に置き、ほかの位置は `M_Mat::e()` にする。区切りが増えたり減ったりしたら、その位置と、すぐ右の区切りの2か所を `seg.set` し直す。前後の区切りは `set<ll>` で探す。雛形は下の「区切りごとに表を載せる」。

最短（最小の費用）を聞かれるなら、足し算を min に、掛け算を + に変える。`v[i][a][b]` は「a から入って b に着く最小の費用」（行けないなら `INF`）。`K` は上と同じく自分で決める。使い方は同じで、終わりがどれでもよいなら b について最小を取る。

```cpp
struct M_MinPlus
{
    using S = array<array<ll, K>, K>;
    static S op(S a, S b)
    {
        S c;
        rep(i, K) rep(j, K)
        {
            c[i][j] = INF;
            rep(k, K) chmin(c[i][j], a[i][k] + b[k][j]);
        }
        return c;
    }
    static S e()
    {
        S c;
        rep(i, K) rep(j, K) c[i][j] = i == j ? 0 : INF;
        return c;
    }
};
SegTree<M_MinPlus> seg(v);
```

- 費用が 0 以上なら、行けないときの答えはちょうど `INF` になる（`op` の中で `INF` を上限にしているので、あふれない）。`seg.all_prod()[a][b] >= INF` なら行けない。

小さい順に並べたときの「奇数番目の和」。値を添字にしたセグ木（長さ `m` は値の種類の数。値が大きいなら先に [座標圧縮](../src/misc/compress.md)。先に全部読めないなら [動的セグメント木](dyn_segtree.md)）に、{個数, 奇数番目の和, 偶数番目の和} を載せる。左の個数が奇数なら、右の奇数番目と偶数番目が入れ替わる。

```cpp
struct M_Alt
{
    using S = array<ll, 3>;
    static S op(S a, S b)
    {
        if (a[0] % 2)
            swap(b[1], b[2]);
        return {a[0] + b[0], a[1] + b[1], a[2] + b[2]};
    }
    static S e() { return {0, 0, 0}; }
};
SegTree<M_Alt> seg(m);
```

- 値 x が c 個あるとき、`seg.set(x, {c, x * ((c + 1) / 2), x * (c / 2)})`（圧縮したなら、掛ける x は元の値）。
- `seg.all_prod()[1]` が奇数番目（1 番目、3 番目、…）の和、`[2]` が偶数番目の和。

区切りごとに表を載せる（「DP を載せる」で、1歩ぶんではなく区切りから次の区切りまでを1つの表にするとき）。`ks` は区切りの位置の集まりで、左端の番兵として位置 0 を入れておく。`mk(l, r)` は「区切り l の直後から、次の区切り r まで」の表を返す関数で、自分で書く。`seg` は全部の位置を `M_Mat::e()` にして作っておく。

```cpp
set<ll> ks = {0};
auto fix = [&](ll p)
{
    auto it = ks.find(p);
    if (it == ks.end() || it == ks.begin())
        seg.set(p, M_Mat::e());
    else
        seg.set(p, mk(*prev(it), p));
};
auto chg = [&](ll p, bool on)
{
    if (on)
        ks.insert(p);
    else
        ks.erase(p);
    fix(p);
    auto it = ks.upper_bound(p);
    if (it != ks.end())
        fix(*it);
};
```

- 位置 p を区切りにするなら `chg(p, true)`、区切りでなくするなら `chg(p, false)`。区切りのまま、そこの値だけ変わったときも `chg(p, true)`。
- `fix(p)` は位置 p の表を作り直す（区切りでない位置と番兵は `e()`）。`chg` は p と、p のすぐ右の区切りの 2 か所を作り直す。
- 答えは `seg.all_prod()[a][b]`。最後の区切り `*ks.rbegin()` より右は表に入っていないので、別に数えて掛ける。

## 例題

- [ABC223 F Parenthesis Checking](https://atcoder.jp/contests/abc223/tasks/abc223_f)：雛形の形
- [ABC473 F A/AB Insertion](https://atcoder.jp/contests/abc473/tasks/abc473_f)：同じく {合計, 途中の最小}
- [ABC343 F Second Largest Query](https://atcoder.jp/contests/abc343/tasks/abc343_f)：{最大, その個数, 2番目, その個数}
- [ABC331 F Palindrome Query](https://atcoder.jp/contests/abc331/tasks/abc331_f)：前から読んだハッシュと、後ろから読んだハッシュ。つなげるときに「基数の（長さ）乗」を掛けるので、それも S に持つ
- [ABC322 F Vacation Query](https://atcoder.jp/contests/abc322/tasks/abc322_f)：区間反転つき。0 と 1 の両方について、左端から・右端から・全体の連続長を持つ
- [ABC357 F Two Sequence Queries](https://atcoder.jp/contests/abc357/tasks/abc357_f)：区間加算つき。{A の和, B の和, A×B の和, 長さ}
- [ABC403 G Odd Position Sum Query](https://atcoder.jp/contests/abc403/tasks/abc403_g)：`M_Alt` の形。ただし、次の入力が前の答えで決まるので先に全部読んで座標圧縮することができず、値は 10^9 まである。触った所だけ節を作るセグ木が要る → [動的セグメント木](dyn_segtree.md) の雛形の 1 行目を `M_Alt` にする
- [ABC418 F We're teapots](https://atcoder.jp/contests/abc418/tasks/abc418_f)：値を決める・外すたびに何通りかを答える。`M_Mat` で K = 2。決まっている位置で列を区切り、区切り1つを「左端の直前に入れたか → 右端に入れたか」の 2×2 の表にして載せる（中身は、隣り合わないように n 個から r 個選ぶ C(n − r + 1, r)）。最後の区切りより右は個数が自由なので、表にせず別に掛ける。「区切りごとに表を載せる」の雛形で、`mk(l, r)` にこの表を書き（番兵の位置 0 は a = 0 として扱う）、クエリごとに `a[x] = y; chg(x, y != -1);`
- [ABC429 F Shortest Path Query](https://atcoder.jp/contests/abc429/tasks/abc429_f)：3 行 N 列で、壁が変わるたびに左上から右下への最短。`M_MinPlus` で K = 3。列 j の表は「左の列から a 行目に入り（1 歩）、縦に b 行目まで動く歩数」（途中に壁があれば `INF`）。答えは `seg.all_prod()[0][2] - 1`

## 落とし穴

- 「何と合わせても相手を変えない値」を `e()` に選べないことがある（空でない部分列の最大和など）。そのときは S に「空」の印を持たせ、`op` の最初で、空なら相手をそのまま返す。segtree.h の `M_MaxSubarray` がこの形。
- `composition(f, g)` は「g を先に、f を後に」当てたもの。加算と代入が混ざると順番で結果が変わる（「3 を足してから 5 を代入」は 5、「5 を代入してから 3 を足す」は 8）ので、逆に書くと壊れる。
