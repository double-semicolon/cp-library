---
title: ダブリング
status: 検証済み
level: E
words: [K回移動, Kが10^18, 次の行き先が決まっている, テレポーター, 操作をK回くり返す, 周期, doubling, K 回後, 何回で届く, binary lifting]
---

# ダブリング

どの頂点も「次の行き先」が1つに決まっているとき、K 回進んだ先を O(log K) で求める。K が 10^18 でもよい。

コード: [doubling.h](doubling.h)

## 使う兆候

- 「町 i のテレポーターは町 A_i に飛ぶ。K 回使うとどこにいるか」。
- 同じ操作を K 回くり返した結果。K が大きくて1回ずつは追えない。

## 使い方

最初に1回書く。

```cpp
#include "graph/doubling.h"

Doubling db(to);
```

- `to[v]`：v の次の行き先（0始まり）。行き先が無い頂点は -1 にする。1始まりで与えられるなら `rep(i, n) { cin >> to[i]; to[i]--; }`。
- 作るのは O(N log K)。K の上限を言わなければ 10^18 として作り、ll を N × 60 個使う（N = 2 × 10^5 で約 100MB）。N が 10^6 近いときは、`Doubling db(to, k);` のように K の上限を渡して小さく作る。渡した上限より大きい k を `jump` に渡してはいけない（エラーにならず、違う答えが返る）。

クエリごとに呼ぶ。

```cpp
ll v = db.jump(s, k);
```

- s から k 回進んだ頂点。途中で行き先が無くなったら -1。

## 何回進めば届くか

進むたびに番号が必ず大きくなる（戻らない）とき、「v から始めて、番号が t 以上になるまでの最小の回数」を、大きい歩幅から順に試して求める。「t の手前にとどまるなら進む」をくり返すと、t の1歩手前に着く。

```cpp
Doubling db(to, n);
auto steps = [&](ll v, ll t) -> ll
{
    ll c = 0;
    for (ll i = db.lg - 1; i >= 0; i--)
    {
        ll u = db.nx[i][v];
        if (u != -1 && u < t)
        {
            v = u;
            c += 1LL << i;
        }
    }
    return db.nx[0][v] == -1 ? -1 : c + 1;
};
```

- v は t より小さいこと。t 以上に届かないときは -1 が返る。進めない頂点は `to[v] = -1` にしておく（`to[v] = v` にすると -1 が返らない）。
- 回数は n 以下なので、`Doubling db(to, n)` と作って表を小さくする。
- `db.nx[i][v]` は v から 2^i 回進んだ先（無ければ -1）、`db.lg` は段の数。
- 1回あたり O(log N)。

## 例題

- [ABC167 D Teleporter](https://atcoder.jp/contests/abc167/tasks/abc167_d)：`db.jump(0, k)`
- [ABC367 E Permute K times](https://atcoder.jp/contests/abc367/tasks/abc367_e)：X を `to` にして、全部の i について `jump(i, k)` を引く
- [ARC060 E Tak and Hotels](https://atcoder.jp/contests/arc060/tasks/arc060_c)：`to[i]` を「i から1日で行ける一番遠いホテル」にして、「何回進めば届くか」の雛形

検証: [test/graph/tree_test.cpp](../../test/graph/tree_test.cpp)（1回ずつ進める愚直と突き合わせ）
