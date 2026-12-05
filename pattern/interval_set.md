---
title: 区間のまとまりを set で持つ
level: E
area: query
words: [区間を全部 x に塗る, 同じ色が続く範囲, 切る位置, x を含む区間, 区間を set で管理, 境目, 塗り替え, 同じ色のかたまり, 覆われている長さを足しながら答える]
---

# 区間のまとまりを set で持つ

列が「同じ値が続く区間」のまとまりに分かれているとき、1マスずつではなく、区間の左端を `set` や `map` に入れて持つ。「x を含む区間」が二分探索で引け、区間の塗り替えは、1回あたりならして O(log N) で済む。

## 兆候

- 「位置 x で切る」「x を含むかたまりの長さ」。
- 「区間 [l, r) を全部 v にする」をくり返し、値ごとの個数などを答える。
- 「x とつながっている同じ色のマスを全部塗り替える」。

区間が最初に全部与えられていて、あとから変わらないなら [重なる区間を1つにまとめる](interval_union.md)。一度塗った所が二度と変わらないなら [処理済みを飛ばして次へ](uf_skip.md)。

## 考える手順

1. 境目だけが要るなら、切った位置を `set<ll>` に入れる。両端（0 と N）も最初から入れておく。
2. 区間ごとに値があるなら、`map` に「左端 → {右端, 値}」を入れる。
3. [l, r) を塗り替えるときは、まず l と r の所で区間を切る。すると [l, r) は「いくつかの区間ちょうど」になるので、それらを消して、1つの区間を入れる。
4. 消すときと入れるときに、答えに使う集計（値ごとの個数など）を直す。

## 雛形

境目だけ。位置 x で切る。x を含むかたまりは [l, r)。

```cpp
set<ll> cutp = {0, n};
auto piece = [&](ll x) -> pll
{
    auto it = cutp.upper_bound(x);
    return {*prev(it), *it};
};
```

- 切るのは `cutp.insert(x);`
- `piece(x)` は、マス x（0 以上 n 未満）を含むかたまりの {左端, 右端}。右端は含まない。

値つき。最初は全体が値 0。`cnt[v]` が、値 v のマスの個数。`cnt` は `vll` か `map<ll, ll>` で、この雛形より前に用意しておく。

```cpp
map<ll, pll> seg;
seg[0] = {n, 0};
cnt[0] = n;
auto cut = [&](ll x)
{
    if (x <= 0 || x >= n)
        return;
    auto it = prev(seg.upper_bound(x));
    if (it->first == x)
        return;
    auto [r, v] = it->second;
    it->second = {x, v};
    seg[x] = {r, v};
};
auto join = [&](ll x)
{
    auto it = seg.find(x);
    if (it == seg.end() || it == seg.begin())
        return;
    auto pv = prev(it);
    if (pv->second.second != it->second.second)
        return;
    pv->second.first = it->second.first;
    seg.erase(it);
};
auto paint = [&](ll l, ll r, ll v)
{
    cut(l);
    cut(r);
    auto it = seg.find(l);
    while (it != seg.end() && it->first < r)
    {
        cnt[it->second.second] -= it->second.first - it->first;
        it = seg.erase(it);
    }
    seg[l] = {r, v};
    cnt[v] += r - l;
    join(l);
    join(r);
};
```

- `paint(l, r, v)`：[l, r) を全部 v にする（l < r）。隣が同じ値なら1つの区間にまとめるので、`seg` の区間はいつも「同じ値が続く、これ以上のばせない範囲」になっている。
- マス x を含む区間は、`auto it = prev(seg.upper_bound(x));` で、左端 `it->first`、右端 `it->second.first`、値 `it->second.second`。
- 最初の値がマスごとに決まっているなら、上のとおり全体を 0 で作ってから、全部のマスに `paint(i, i + 1, 値)` を呼ぶ。
- 別の集計が要るなら、`cnt` を直している行を書き換える。
- 「区間を足しながら、どれかに覆われている長さを答える」は、`paint(l, r, 1)` を呼んで `cnt[1]` を見る。`seg` は `map` なので、n が 10^9 でもそのまま使える（`cnt` は `map<ll, ll>` にする）。
- 1回の `paint` で増える区間は 3 個以下で、消した区間は二度と消さないので、全体で O((N + Q) log N)。

## 例題

- [ABC217 D Cutting Woods](https://atcoder.jp/contests/abc217/tasks/abc217_d)：1つ目の雛形。`piece(x)` の右端 − 左端が答え
- [ABC380 E 1D Bucket Tool](https://atcoder.jp/contests/abc380/tasks/abc380_e)：x を含む区間を引き、その区間をまるごと `paint` する。色の個数は `cnt`
