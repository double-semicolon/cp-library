---
title: STL の書き方早見
words: [STL, set, multiset, map, priority_queue, lower_bound, upper_bound, sort, deque, 小数の出力, __int128, lcm, 平方根]
---

# STL の書き方早見

方針は決まったのに、書き方で手が止まるときに見る。N は入っている個数。

## set・multiset

中身がいつも小さい順に並んでいる集まり。`multiset` は同じ値を何個でも持てる。

| やりたいこと | 書き方 | 計算量 |
|---|---|---|
| 入れる | `st.insert(x);` | O(log N) |
| 消す（`set`） | `st.erase(x);` | O(log N) |
| 1個だけ消す（`multiset`） | `ms.erase(ms.find(x));` | O(log N) |
| 入っているか | `st.contains(x)` | O(log N) |
| 最小 | `*st.begin()` | O(1) |
| 最大 | `*st.rbegin()` | O(1) |
| x 以上で最小 | `auto it = st.lower_bound(x);` のあと `*it` | O(log N) |
| x より大きくて最小 | `auto it = st.upper_bound(x);` のあと `*it` | O(log N) |
| x 以下で最大 | `auto it = st.upper_bound(x);` のあと `*prev(it)` | O(log N) |
| x 未満で最大 | `auto it = st.lower_bound(x);` のあと `*prev(it)` | O(log N) |
| 個数 | `st.size()` | O(1) |

- 「以上・より大きい」は、`it == st.end()` なら無い。「以下・未満」は、`it == st.begin()` なら無い。確かめずに `*it` や `prev(it)` を使うと実行時エラーになる。
- `ms.erase(x);` は、x を全部消す。1個だけ消すなら上の書き方。x が入っていないときに `ms.erase(ms.find(x))` を呼ぶと実行時エラー。
- `lower_bound(all(st), x)` と書くと O(N) かかる。必ず `st.lower_bound(x)` と書く。
- `ms.count(x)` は、x の個数に比例する時間がかかる。
- 空のときに `*st.begin()` や `*st.rbegin()` を使うと実行時エラー。
- 回しながら消すときは、`it = st.erase(it);` で次の位置を受け取る。
- 「小さいほうから k 番目」は取り出せない。[値を添字にする](../pattern/value_index.md) の BIT を使う。大きいほうから K 個の和なら [上位 K 個の和](../src/ds/topk.md)。

## map

| やりたいこと | 書き方 | 計算量 |
|---|---|---|
| 値を足す | `m[x] += v;` | O(log N) |
| キーがあるか | `m.contains(x)` | O(log N) |
| 消す | `m.erase(x);` | O(log N) |
| キーの小さい順に回す | `for (auto [k, v] : m)` | 全部で O(N) |
| 回しながら値を書き換える | `for (auto &[k, v] : m)` | 全部で O(N) |
| キーが x 以上で最小の要素 | `auto it = m.lower_bound(x);` のあと `it->first`、`it->second` | O(log N) |

- `m[x]` は、読むだけのつもりでも、キー x が無ければ値 0 の要素を作ってしまう。`m.size()` が増え、回すときにも出てくる。あるかどうかを調べるだけなら `m.contains(x)`。
- 個数を数えていて 0 になったキーは、`m.erase(x);` で消しておかないと、「種類数 = `m.size()`」がずれる。

## priority_queue

| やりたいこと | 書き方 | 計算量 |
|---|---|---|
| 大きい順に取り出す | `priority_queue<ll> pq;` | |
| 小さい順に取り出す | `priority_queue<ll, vll, greater<ll>> pq;` | |
| 組を小さい順に取り出す | `priority_queue<pll, vpll, greater<pll>> pq;` | |
| 入れる | `pq.push(x);` | O(log N) |
| 一番上を見る | `pq.top()` | O(1) |
| 一番上を捨てる | `pq.pop();` | O(log N) |

- 途中の要素は消せない。消したいなら `multiset` を使う。
- 空のときの `pq.top()` と `pq.pop()` は実行時エラー。

## vector の並べ替えと二分探索

| やりたいこと | 書き方 | 計算量 |
|---|---|---|
| 小さい順 | `sort(all(v));` | O(N log N) |
| 大きい順 | `sort(rall(v));` | O(N log N) |
| 比べ方を決めて並べる | `sort(all(v), [&](const pll &x, const pll &y) { return x.second < y.second; });` | O(N log N) |
| 値ではなく番号を並べる | `vll id(n); iota(all(id), 0); sort(all(id), [&](ll i, ll j) { return a[i] < a[j]; });` | O(N log N) |
| 同じ値を1つずつにする | `sort(all(v)); v.erase(unique(all(v)), v.end());` | O(N log N) |
| x 未満の個数（x 以上の最初の位置） | `lower_bound(all(v), x) - v.begin()` | O(log N) |
| x 以下の個数（x より大きい最初の位置） | `upper_bound(all(v), x) - v.begin()` | O(log N) |
| lo 以上 hi 以下の個数 | `upper_bound(all(v), hi) - lower_bound(all(v), lo)` | O(log N) |
| 逆順にする | `reverse(all(v));` | O(N) |

- 二分探索は、小さい順に並んでいる `vector` にだけ使える。
- 比べ方の中身は、同じものどうしを比べたときに false を返さないといけない。`<` の代わりに `<=` と書くと実行時エラーになることがある。
- `pll` や `array<ll, 3>` は、何も指定しなければ、1つ目、2つ目、… の順で比べられる。

## deque

| やりたいこと | 書き方 | 計算量 |
|---|---|---|
| 前に入れる・後ろに入れる | `dq.push_front(x);`、`dq.push_back(x);` | O(1) |
| 前から捨てる・後ろから捨てる | `dq.pop_front();`、`dq.pop_back();` | O(1) |
| i 番目を見る | `dq[i]` | O(1) |

## 文字と数

| やりたいこと | 書き方 |
|---|---|
| 数字の文字を数にする | `c - '0'` |
| 数を数字の文字にする | `(char)('0' + d)` |
| 英小文字を 0 から 25 の番号にする | `c - 'a'` |
| 番号を英小文字にする | `(char)('a' + i)` |
| 文字列を数にする（18 桁まで） | `stoll(s)` |
| 数を文字列にする | `to_string(x)` |
| 大文字か・小文字か | `isupper(c)`、`islower(c)` |
| 大文字にする・小文字にする | `(char)toupper(c)`、`(char)tolower(c)` |

## 出力

| やりたいこと | 書き方 |
|---|---|
| 小数を出力する | `cout << fixed << setprecision(15) << x << lf;` |
| 空白で区切って1行に出力する | `rep(i, n) cout << a[i] << " \n"[i == n - 1];` |

## 大きい数

| やりたいこと | 書き方 |
|---|---|
| 掛け算の途中だけ `ll` を超える | `(ll)((__int128)a * b % m)` |
| a × b が lim を超えるかだけ知りたい（どれも正） | `a > lim / b` |
| 分数 a/b と c/d の大小（b と d は正）を、小数にせずに比べる | `(__int128)a * d < (__int128)c * b` |
| 最大公約数・最小公倍数 | `gcd(a, b)`、`lcm(a, b)`。`lcm` はあふれやすいので、`a / gcd(a, b) > lim / b` なら lim を超える、と先に調べる |
| 平方根の切り捨て | `ll r = sqrtl(x); while (r * r > x) r--; while ((r + 1) * (r + 1) <= x) r++;` |
| 累乗 | `pow` は小数で計算されてずれるので使わない。ループで掛けるか、[累乗](../src/math/mpow.md) |

- `__int128` は、そのままでは入力も出力もできない。計算の途中にだけ使う。
