---
title: 区間を右端の早い順に取る
level: D
area: greedy
words: [重ならないように最大で何個, 区間スケジューリング, 全ての区間に点を置く最小個数, 終わる時刻が早い順]
---

# 区間を右端の早い順に取る

区間がたくさんあって、重ならないようにできるだけ多く選ぶときは、右端（終わり）の早い順に、選べるものを選んでいけば最大になる。

## 兆候

- 「重ならないように、最大でいくつ選べるか」。
- 「全部の区間に、少なくとも1つ点が入るようにする。点は最小でいくつ要るか」（答えは上と同じ数になる）。

## 考える手順

1. 区間を右端の小さい順に並べる。
2. 前から見て、今までに選んだ最後の区間と重ならなければ選ぶ。
3. 端が同じ値のときに「重なる」と数えるかどうかを、問題文で確かめる。

## 雛形

区間 i は `l[i]` 以上 `r[i]` 未満。重ならないように選べる最大の個数。

```cpp
vpll iv;
rep(i, n) iv.pub({r[i], l[i]});
sort(all(iv));
ll cnt = 0, cur = -INF;
for (auto [e, s] : iv)
{
    if (s < cur)
        continue;
    cnt++;
    cur = e;
}
```

- `{r[i], l[i]}` と右端を先に入れているのは、右端で並べ替えるため。
- `cur` は、最後に選んだ区間の右端。
- 端が同じでも重なると数える問題（両端を含む区間）は、`s < cur` を `s <= cur` にする。

## 例題

- [KEYENCE 2020 B Robot Arms](https://atcoder.jp/contests/keyence2020/tasks/keyence2020_b)：ロボット i の腕が届く範囲を区間にして、雛形そのまま
- [ABC103 D Islands War](https://atcoder.jp/contests/abc103/tasks/abc103_d)：要望ごとの区間すべてに、壊す橋を1本以上入れる。答えは雛形の `cnt`
- [ABC230 D Destroyer Takahashi](https://atcoder.jp/contests/abc230/tasks/abc230_d)：1回のパンチが幅 D ぶん届く。両端を含む区間なので `s <= cur` にして、`cur` は選んだ区間の右端 + D − 1 にする
