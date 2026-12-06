---
title: いつか同じ状態に戻る（周期）
level: D
area: idea
words: [K 回くり返したあと, K が 10^18, 最初の N 項の和, 状態は N 通りしかない, 周期, ループ, 余りの列, 循環, 周期性]
---

# いつか同じ状態に戻る（周期）

状態の種類が M 通りしかなく、次の状態が今の状態だけで決まるなら、M 回進むまでに必ず同じ状態がもう一度出る。そこから先は、同じ並びのくり返しになる。

## 兆候

- 「K 回くり返したあとの状態」「最初の K 個の合計」で、K が 10^9 以上。
- 次の状態が、今の状態だけから決まる。
- 状態の種類が 10^6 以下（M で割った余り、頂点の番号）。

始点がたくさんある、または K を変えて何度も聞かれるなら [ダブリング](../src/graph/doubling.md)。

## 考える手順

1. 状態を1つずつ進めながら、「その状態が初めて出たのは何回目か」を記録する。
2. 同じ状態がもう一度出たら止める。初めて出たのが `mu` 回目なら、`mu` 回目より前が「前置き」、そこから今までが「周期」（長さ `lam`）。
3. k 回後の状態は、k が `mu` 未満ならそのまま、`mu` 以上なら (k − `mu`) を `lam` で割った余りで決まる。
4. 合計が欲しいときは、「前置き」「周期まるごと × 回数」「端数」の3つに分ける。

## 雛形

状態は 0 以上 m 未満の整数。`s` が最初の状態、`nxt(x)` が x の次の状態。

```cpp
vll seen(m, -1), hist;
ll x = s;
while (seen[x] == -1)
{
    seen[x] = hist.size();
    hist.pub(x);
    x = nxt(x);
}
ll mu = seen[x], lam = (ll)hist.size() - mu;
auto at = [&](ll k) -> ll
{
    return k < mu ? hist[k] : hist[mu + (k - mu) % lam];
};
```

- `at(k)`：k 回進んだあとの状態。`at(0)` が最初の状態。
- `hist`：出てきた状態を順に並べたもの。
- 状態が整数1つでないとき（組や列）は、`seen` を `map` にして、`seen.count(x)` で初めてかどうかを見る。

続けて、最初の k 個（`at(0)` から `at(k - 1)` まで）の合計。

```cpp
ll len = hist.size();
vll ps(len + 1, 0);
rep(i, len) ps[i + 1] = ps[i] + hist[i];
auto total = [&](ll k) -> ll
{
    if (k <= len)
        return ps[k];
    ll c = (k - mu) / lam, r = (k - mu) % lam;
    return ps[mu] + (ps[len] - ps[mu]) * c + ps[mu + r] - ps[mu];
};
```

- 足すものが状態そのものでないとき（状態 x のときに `a[x]` を足す、など）は、`+ hist[i]` を `+ a[hist[i]]` に変える。

## 例題

- [ABC167 D Teleporter](https://atcoder.jp/contests/abc167/tasks/abc167_d)：状態は今いる町。`at(k)`
- [ABC179 E Sequence Sum](https://atcoder.jp/contests/abc179/tasks/abc179_e)：`nxt(x)` は `x * x % m`。`total(n)`
- [ABC241 E Putting Candies](https://atcoder.jp/contests/abc241/tasks/abc241_e)：状態は「アメの個数を N で割った余り」。足すものは `a[hist[i]]`
