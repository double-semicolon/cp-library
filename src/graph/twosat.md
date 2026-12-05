---
title: 2-SAT
status: 検証済み
level: G
words: [2択を全部決める, どちらか一方は必ず, 同時には選べない, 少なくとも一方, 充足可能, 旗をどちらかの位置に立てる, 2SAT, twosat, 2択の条件]
---

# 2-SAT

N 個のものそれぞれを true か false のどちらかに決める。条件が全部「この2つのうち、少なくとも一方は成り立つ」の形なら、全部の条件を満たす決め方があるかどうかと、その決め方を O(N + M) で求める。

コード: [twosat.h](twosat.h)

## 使う兆候

- 1つ1つが2択（置く場所が2か所のどちらか、表か裏か）。
- 条件が、2つの間の関係だけでできている。「i を A にするなら、j は B にできない」「どちらかは必ず〜にする」。
- 全部の選び方を試すと 2^N で間に合わない。

## 使い方

```cpp
#include "graph/twosat.h"

TwoSat ts(n);
ts.add(i, f, j, h);
bool ok = ts.solve();
```

| 書き方 | 意味 | 計算量 |
|---|---|---|
| `TwoSat ts(n);` | 0 から n − 1 の n 個を決める | O(N) |
| `ts.add(i, f, j, h)` | 条件「i が f である」と「j が h である」の、少なくとも一方が成り立つ、を足す。f と h は `true` か `false` | O(1) |
| `ts.solve()` | 全部の条件を満たす決め方があれば true | O(N + M) |
| `ts.ans[i]` | `solve` が true のとき、i の決め方（1 が true、0 が false） | O(1) |

条件の直し方。どれも「少なくとも一方」の形にしてから `add` する。

| 言いたいこと | 書き方 |
|---|---|
| 「i を true、かつ j を true」にはできない | `ts.add(i, false, j, false);` |
| i が true なら、j も true | `ts.add(i, false, j, true);` |
| i は必ず true | `ts.add(i, true, i, true);` |
| i と j は同じ | `ts.add(i, true, j, false); ts.add(i, false, j, true);` |
| i と j は違う | `ts.add(i, true, j, true); ts.add(i, false, j, false);` |

## 例題

- [ACL Practice H Two SAT](https://atcoder.jp/contests/practice2/tasks/practice2_h)：旗 i を X_i に立てることを true、Y_i に立てることを false にする。距離が D 未満になる置き方の組を「同時にはできない」として全部足す

検証: [test/graph/twosat_test.cpp](../../test/graph/twosat_test.cpp)（全部の決め方を試す愚直と突き合わせ）
