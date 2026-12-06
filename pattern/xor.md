---
title: xor の性質を使う
level: E
area: math
words: [xor, 排他的論理和, ⊕, 区間の xor, パス上の xor, 2回やると元に戻る, ビットごとの排他的論理和, XOR, 累積 xor, 0 から N までの xor, AND, OR, ビットごとに独立, ビット演算をまとめてかける, A_x xor A_y = w, 論理積, ビット単位]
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

## 落とし穴

- `==` や `<` は `^` より先に計算される。`a ^ b == c` は `a ^ (b == c)` になるので、`(a ^ b) == c` とかっこを付ける。

## 例題

- [ABC121 D XOR World](https://atcoder.jp/contests/abc121/tasks/abc121_d)：0 から n までの xor の式
- [ABC171 E Red Scarf](https://atcoder.jp/contests/abc171/tasks/abc171_e)：自分以外の全部の xor から、元の数を求める
- [ABC201 E Xor Distances](https://atcoder.jp/contests/abc201/tasks/abc201_e)：手順 1 の木の形と、手順 3。根からの xor を全頂点で求め、ビットごとに「0 の頂点数 × 1 の頂点数」を足す
- [ABC147 D Xor Sum 4](https://atcoder.jp/contests/abc147/tasks/abc147_d)：手順 3
- [ABC098 D Xor Sum 2](https://atcoder.jp/contests/abc098/tasks/arc098_b)：手順 4。区間の中で共通のビットが無い間だけ右へ伸ばす（[しゃくとり法](two_pointers.md)）
