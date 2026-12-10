---
title: xor の性質を使う
level: E
area: math
words: [xor, 排他的論理和, ⊕, 区間の xor, パス上の xor, 2回やると元に戻る, ビットごとの排他的論理和, XOR, 累積 xor, 0 から N までの xor, AND, OR, ビットごとに独立, ビット演算をまとめてかける, A_x xor A_y = w, 論理積, ビット単位, x xor A_i の最小, xor の最小値, xor の最大値, xor した最小値の総和]
---

# xor の性質を使う

問題文に xor（⊕）が出てきたら、次の性質のどれが使えるかを順に確かめる。

## 兆候

- 問題文に「ビットごとの排他的論理和」「xor」「⊕」がある。

## 考える手順

1. **同じものを2回 xor すると消える**（x ⊕ x = 0）。
   - 区間の xor は、累積 xor の2か所の xor になる。
   - i 番目以外の全部の xor は、全体の xor に a[i] をもう1回 xor したもの。
   - 木の上で u から v までの道の xor は、「根から u までの xor」と「根から v までの xor」の xor になる。共通の部分が消える。
   - 「選んで xor する」操作は、同じ操作を2回すると元に戻る。各操作は 0 回か 1 回だけ考えればよい。
2. **移項できる**。a ⊕ b = c は、a ⊕ c = b と同じ。「xor が K になる相手」は、a ⊕ K ただ1つに決まる。
3. **ビットごとに独立**。各ビットを「0 か 1 かだけの問題」として別々に解き、最後に 2 のべき乗を掛けて足す（[1つずつの寄与に分ける](contribution.md)）。 AND と OR も同じ。AND・OR・xor を決まった順にかける操作の列は、0 と「全部のビットが 1 の数」の2つにだけかけておけば、どのビットが 0 から始まったとき・1 から始まったときにどうなるかが全部分かる（[ABC261 E Many Operations](https://atcoder.jp/contests/abc261/tasks/abc261_e)）。
4. **足し算との関係**。a + b = (a ⊕ b) + 2 × (a & b)。だから a ⊕ b は a + b 以下で、等しくなるのは a と b に共通の 1 のビットが無いときだけ。
5. **いくつか選んだ xor で作れる値**（種類数、最大、作れるかどうか）を聞かれたら、[基底](xor_basis.md)。
6. **値を最大にする**ときは、[上のビットから順に決める](bit_greedy.md)。
7. **「A_x ⊕ A_y = w」という条件がたくさん**与えられ、矛盾しないか、条件を満たす値を聞かれたら、[重み付き Union-Find](../src/graph/wuf.md) の `XUF`。
8. **x を与えられて、x ⊕ A_i の最小（最大）**を聞かれたら、A を並べ替えて上のビットから「x と同じ側」へ絞っていく（下の「x xor A_i の最小」。2進法のトライ木を下りるのと同じ）。全部の x についての合計も、同じ分け方の再帰。

## 雛形

累積 xor。`px[r] ^ px[l]` が、a の `[l, r)` の xor。

```cpp
vll px(n + 1, 0);
rep(i, n) px[i + 1] = px[i] ^ a[i];
```

続けて、xor がちょうど k になる区間の個数。手順 2 の形。

```cpp
map<ll, ll> cnt;
ll ans = 0;
rep(i, n + 1)
{
    ans += cnt[px[i] ^ k];
    cnt[px[i]]++;
}
```

0 から n までの整数全部の xor は、n を 4 で割った余りが 0, 1, 2, 3 のとき、順に n, 1, n + 1, 0。a から b までなら、「0 から b まで」と「0 から a − 1 まで」の xor。

## よくある変形

### x xor A_i の最小

x ⊕ a[i] の最小。`B` は、a[i] も x も 2^B 未満になるビット数（10^9 以下なら 30）。1回 O(B log N)。

```cpp
sort(all(a));
auto sp = [&](ll k, ll l, ll r)
{
    return partition_point(a.begin() + l, a.begin() + r, [&](ll v) { return !(v >> k & 1); }) - a.begin();
};
auto mn = [&](ll x)
{
    ll l = 0, r = n, res = 0;
    for (ll k = B - 1; k >= 0; k--)
    {
        ll m = sp(k, l, r);
        bool one = x >> k & 1;
        if (one ? m < r : l < m)
            (one ? l : r) = m;
        else
            res |= 1LL << k;
    }
    return res;
};
```

- 並べ替えた a の `[l, r)` は、今より上のビットが全部同じもの。ビット k が 0 のものが `[l, m)`、1 のものが `[m, r)`。x と同じ側に要素があればそちらへ絞り、無ければ答えにビット k が立つ。
- 最大は、W を `(1LL << B) - 1` として `W - mn(x ^ W)`。
- 要素を足したり消したりしながら聞かれるなら、並べ替えの代わりに [Trie](../src/string/trie.md) に2進法の文字列として入れる。

0 以上 M 未満の全部の x についての、(x ⊕ a[i] の最小) の合計。上に続けて書く。M は 2^B 以下。

```cpp
auto f = [&](auto &&f, ll k, ll l, ll r, ll m) -> ll
{
    if (k == 0 || m == 0)
        return 0;
    ll hf = 1LL << (k - 1), md = sp(k - 1, l, r), c0 = min(m, hf), c1 = m - c0;
    if (l < md && md < r)
        return f(f, k - 1, l, md, c0) + f(f, k - 1, md, r, c1);
    ll t = f(f, k - 1, l, r, c1);
    return (md == r ? c1 : c0) * hf + t + (c0 == c1 ? t : f(f, k - 1, l, r, c0));
};
ll ans = f(f, B, 0, n, M);
```

- `f(f, k, l, r, m)`：下の k ビットだけを見たときの、x が 0 以上 m 未満についての合計。x のうち、ビット k − 1 が 0 のものが `c0` 個、1 のものが `c1` 個。
- 両側に要素があれば、それぞれ同じ側へ。片側にしか無ければ、反対側の x の個数 × 2^(k − 1) を足して、同じ範囲をもう1段下りる。
- `c0 == c1` のときに1回だけ計算して2倍するのを省くと、呼び出しが 2^B 回になる。
- 合計が ll に収まらないなら、足す所で余りを取る。

## 落とし穴

- `==` や `<` は `^` より先に計算される。`a ^ b == c` は `a ^ (b == c)` になるので、`(a ^ b) == c` とかっこを付ける。

## 例題

- [ABC121 D XOR World](https://atcoder.jp/contests/abc121/tasks/abc121_d)：0 から n までの xor の式
- [ABC171 E Red Scarf](https://atcoder.jp/contests/abc171/tasks/abc171_e)：自分以外の全部の xor から、元の数を求める
- [ABC201 E Xor Distances](https://atcoder.jp/contests/abc201/tasks/abc201_e)：手順 1 の木の形と、手順 3。根からの xor を全頂点で求め、ビットごとに「0 の頂点数 × 1 の頂点数」を足す
- [ABC147 D Xor Sum 4](https://atcoder.jp/contests/abc147/tasks/abc147_d)：手順 3
- [ABC098 D Xor Sum 2](https://atcoder.jp/contests/abc098/tasks/arc098_b)：手順 4。区間の中で共通のビットが無い間だけ右へ伸ばす（[しゃくとり法](two_pointers.md)）
- [ABC425 G Sum of Min of XOR](https://atcoder.jp/contests/abc425/tasks/abc425_g)：「x xor A_i の最小」の2つ目の雛形そのまま
