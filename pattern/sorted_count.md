---
title: 並べ替えて二分探索で数える
level: C
area: seq
words: [x以下の個数, x以上の個数, l以上r以下の個数, x以上で最小, lower_bound, upper_bound, 二分探索, ソート, 組の個数, 一番近い値]
---

# 並べ替えて二分探索で数える

列を小さい順に並べておくと、「x 以下は何個か」「x 以上で一番小さい値はどれか」が1回 O(log N) で引ける。

## 兆候

- 「x 以下のものは何個か」「l 以上 r 以下は何個か」を、x を変えながら何度も聞かれる。
- 「条件を満たす2つの組は何組か」で、片方を決めると、相手が「x 以下」のような範囲になる。
- 列は途中で変わらない（変わるなら [区間クエリ](../guide/range_query.md) の [値を添字にする](value_index.md)）。

## 考える手順

1. 列を並べ替えてよいか確かめる（元の位置が関係する問いなら使えない）。
2. 下の表から、欲しいものに合う行を選ぶ。「以下」と「未満」を取り違えやすいので、必ず表を見る。

## 雛形

最初に1回書く。

```cpp
sort(all(a));
```

クエリごとに、必要なものを書く。

```cpp
ll c1 = lower_bound(all(a), x) - a.begin();
ll c2 = upper_bound(all(a), x) - a.begin();
ll c3 = a.end() - lower_bound(all(a), x);
ll c4 = a.end() - upper_bound(all(a), x);
ll c5 = upper_bound(all(a), r) - lower_bound(all(a), l);
```

| 変数 | 意味 |
|---|---|
| `c1` | x 未満の個数 |
| `c2` | x 以下の個数 |
| `c3` | x 以上の個数 |
| `c4` | x より大きいものの個数 |
| `c5` | l 以上 r 以下の個数 |

- x 以上で一番小さい値は `a[c1]`。ただし `c1 == n`（x 以上が無い）のときは読まない。
- x 以下で一番大きい値は `a[c2 - 1]`。ただし `c2 == 0`（x 以下が無い）のときは読まない。
- x に一番近い値は、`a[c1]` と `a[c1 - 1]` のうち近いほう（無いほうは読まない）。

## 2つの組を数える

並べ替えたあとで、i < j かつ `a[i] + a[j]` が x 以下になる組の個数。i を決めると、相手は「i より後ろで、`x - a[i]` 以下」の範囲になる。

```cpp
ll res = 0;
rep(i, n) res += upper_bound(a.begin() + i + 1, a.end(), x - a[i]) - (a.begin() + i + 1);
```

- 探す範囲を `a.begin() + i + 1` から始めることで、同じ組を2回数えず、自分自身とも組まない。
- 「x 以上」の組は、全部の組 n × (n − 1) ÷ 2 から「x − 1 以下」の組を引く。

## 例題

- [ABC231 C Counting 2](https://atcoder.jp/contests/abc231/tasks/abc231_c)：`c3`
- [ABC077 C Snuke Festival](https://atcoder.jp/contests/abc077/tasks/arc084_a)：真ん中を決めて、上の列の `c1` と下の列の `c4` を掛ける
- [ABC353 C Sigma Problem](https://atcoder.jp/contests/abc353/tasks/abc353_c)：和が 10^8 以上になる組の個数を数える
- [ABC143 D Triangles](https://atcoder.jp/contests/abc143/tasks/abc143_d)：短い2本を決めて、3本目は「2本の和より小さい」範囲の個数
