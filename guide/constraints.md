---
title: 制約から絞る
words: [制約, 計算量, N が小さい, 間に合うか, 10^5, 10^18, O(N^2), 総和が以下, 値が小さい, K が小さい, 答えに上限, 何回計算できるか]
---

# 制約から絞る

制約の大きさから、許される計算量と、解法の候補を絞る。方針が立たないとき、最初に見る。

## N の大きさから

1秒あたり 10^8 回程度の計算ができる、として逆算する。

| N の上限 | 許される計算量 | 候補 |
|---|---|---|
| 8 から 10 | N! | 順列を全部試す（`do { } while (nexper(v));`）、[グループ分けを全部試す](../pattern/partition_enum.md) |
| 16 から 20 | 2^N × N、2^N × N^2 | [bit 全探索](../pattern/bit_search.md)、[bit DP](../pattern/bit_dp.md) |
| 30 から 40 | 2^(N/2) × N | [半分全列挙](../pattern/half_enum.md) |
| 100 | N^4 | 4重ループ、状態が3つの DP |
| 300 から 500 | N^3 | [ワーシャル・フロイド法](../src/graph/warshall_floyd.md)、[区間 DP](../pattern/interval_dp.md)、3重ループ |
| 3000 から 5000 | N^2 | 2重ループの DP、全部の組を見る、始点を変えて N 回の BFS |
| 2 × 10^5 | N log N | 並べ替え、[貪欲](greedy.md)、[二分探索](../pattern/answer_bsearch.md)、[区間クエリ](range_query.md) の道具、[Union-Find](../src/graph/uf.md)、[ダイクストラ法](../src/graph/dijkstra.md) |
| 10^6 から 10^7 | N | [累積和](../pattern/cumsum.md)、[しゃくとり法](../pattern/two_pointers.md)、1重ループの DP、[素数の一覧](../src/math/prime.md) |
| 10^9 から 10^12 | √N | [約数・素因数分解](../src/math/prime.md)、[割り算の商が同じ範囲をまとめる](../pattern/floor_block.md) |
| 10^18 | log N | [答えで二分探索](../pattern/answer_bsearch.md)、[ダブリング](../src/graph/doubling.md)、[桁 DP](../pattern/digit_dp.md)、[累乗](../src/math/mpow.md)、[メモ化再帰](../pattern/memo.md)、[周期](../pattern/cycle.md)、式で直接求める |

## N 以外の制約から

| 制約 | 読み取れること |
|---|---|
| N は大きいが、値 A_i が小さい（10 以下、26 以下、100 以下） | 値ごとに分けて持つ。値を配列の添字や DP の状態にする。種類が 20 以下なら、「使った種類の集合」も状態にできる（[bit DP](../pattern/bit_dp.md)） |
| N は大きいが、K が小さい（10 以下、100 以下） | K を DP の状態に入れる。K 個を全部試す |
| N は小さいが、値が大きい（10^9、10^18） | 値を添字にできない。全探索や半分全列挙、または [座標圧縮](../src/misc/compress.md) |
| 「N の総和は 2 × 10^5 以下」「長さの合計は〜以下」 | 1つずつ、その大きさに比例する時間をかけてよい |
| 「H × W は 2 × 10^5 以下」 | 細長い場合がある。H や W の片方だけを見て N^2 にしない |
| 「M は N − 1」「連結で辺は N − 1 本」 | 木。[根付き木](../src/graph/tree.md) |
| 「連結で、M は N」 | 閉路がちょうど1つ。[頂点と辺が同じ数の連結グラフ](../pattern/namori.md)。連結と書かれていなければ、閉路が1つとは限らない |
| 「各頂点から出る辺はちょうど1本」（i → A_i） | どの頂点から進んでも、いつか閉路に入る。[各頂点から辺が1本のグラフ](../pattern/functional_graph.md)、[ダブリング](../src/graph/doubling.md)、[強連結成分分解](../src/graph/scc.md) |
| 「998244353 で割った余り」 | 数え上げ。[DP](dp.md) か、[二項係数](../src/math/comb.md) を使う式 |
| 「誤差は 10^-6 まで」 | 実数の答え。期待値、または実数での二分探索 |
| クエリが Q 個（2 × 10^5） | 1回の答えを O(log N) 以下にする。前もって計算しておくか、[区間クエリ](range_query.md) の道具 |
| 「答えが 10^6 を超えるなら 10^6 と出力」「条件を満たすものは 10^6 個以下」 | 1つずつ実際に作って数えてよい。再帰で全部たどり、上限に達したらやめる（[ABC284 E Count Simple Paths](https://atcoder.jp/contests/abc284/tasks/abc284_e)） |
| 周期や割る数 P_i がどれも小さい（8 以下など） | 全部の最小公倍数も小さい（1 から 8 なら 840）。時刻をそれで割った余りごとに、前もって答えを計算しておく（[ABC319 E Bus Stops](https://atcoder.jp/contests/abc319/tasks/abc319_e)） |
| 値の上限が 2^30 や 2^60 未満 | ビットごとに分けて考える（[1つずつの寄与に分ける](../pattern/contribution.md)） |
| 値 A_i が 10^6 以下で、倍数・約数・gcd の話 | 値ごとに、その倍数を全部回す（[倍数をまとめて回す](../pattern/harmonic.md)） |
| 入力が「1 から N の並べ替え」 | [順列を輪に分ける](../pattern/perm_cycle.md)。位置と値を入れ替えた表（`pos[値] = 位置`）も作っておく |

## 計算量が合う解法が思いつかないとき

- 全部の組を見ると N^2 で間に合わない  
  → 片方を固定して、もう片方を速く数える（並べ替えて二分探索、[累積和](../pattern/cumsum.md)、`map` で個数を持つ）。または [1つずつの寄与に分ける](../pattern/contribution.md)
- 「最大値の最小」「最小値の最大」「K 番目」  
  → [答えで二分探索](../pattern/answer_bsearch.md)
- 操作の回数 K が大きすぎて追えない  
  → [ダブリング](../src/graph/doubling.md)、周期、または操作の順番を入れ替えてまとめる
- 2重ループに見えるが、i ごとの回数が N ÷ i 回  
  → 全部足しても N log N 程度で、間に合う（[倍数をまとめて回す](../pattern/harmonic.md)）
- あと数十倍速ければ間に合う（N が 2000 から 3000 で N^3 など）  
  → いちばん内側が 0/1 の配列どうしの計算なら [bitset でまとめて計算する](../pattern/bitset.md)
- 消す操作が扱いにくい  
  → [削除は逆から読んで追加にする](../pattern/uf_reverse.md)
