# 最初に開くファイル

問題文を読んだら、このファイルだけを開く。下の表を上から見て、問題文に当てはまる行を全部ひろい、右の欄のファイルを開く。当てはまる行が2つ以上あるのが普通で、その組み合わせが方針になる。

例：「数列は A_1 = X、A_(n+1) = (A_n の2乗を M で割った余り) で決まる。最初の N 項の和を求めよ。N は 10^10 以下、M は 10^5 以下」という問題なら、3 の「同じ操作を K 回」に当てはまる。その下の表で「状態の種類が少ない」の行を見て、そのファイルを開く。

## 1. 何を答えるか

| 問題文にあること | 開くファイル |
|---|---|
| 「何通りか」「個数を 998244353 で割った余り」 | [数え上げ](guide/counting.md) |
| 期待値、確率 | [期待値 DP](pattern/expect_dp.md) |
| 「最大値を最小に」「最小値を最大に」「〜できる最大の X」「K 番目に小さい値」「平均や中央値を最大に」 | [答えで二分探索](pattern/answer_bsearch.md) |
| 候補が多すぎて全部は作れないが、小さい（大きい）ほうから K 個だけ欲しい。K は 10^5 くらい | [小さい順に K 個だけ取り出す](pattern/kth_enum.md) |
| 辞書順で K 番目のもの（文字列や数そのもの）を求める | [辞書順で K 番目のものを求める](pattern/kth_lex.md) |
| 選び方や並べ方を決めて、合計を最大・最小にする | [DP](guide/dp.md)。品物や順番が大きすぎて DP にならなければ [貪欲](guide/greedy.md) |
| 操作をくり返して「〜にできるか」「最小で何回か」「作れるものは何通りか」 | [ARC の考察](guide/arc.md) |
| 条件を満たすものを1つ出力する | [ARC の考察](guide/arc.md) の「条件を満たすものを1つ作れ」 |
| 最大値などに加えて、そのときの選び方も1つ出力する | [DP の答えを1つ復元する](pattern/dp_restore.md) |
| 先手と後手のどちらが勝つか | [2人ゲームの勝敗](pattern/game.md) |
| ジャッジに質問して、答えを当てる（インタラクティブ） | [質問して当てる](pattern/interactive.md) |
| Q 個の問いに順に答える | 列の区間についてなら [区間クエリ](guide/range_query.md)。グラフに辺を足しながらなら [Union-Find](src/graph/uf.md)。順番を変えて答えてよいなら [クエリ先読み](pattern/offline_query.md) |
| 全部の組 (i, j) や全部の区間についての合計 | [1つずつの寄与に分ける](pattern/contribution.md) |
| 条件を満たす組 (i, j) の個数 | [並べ替えて二分探索で数える](pattern/sorted_count.md)、[値を添字にする](pattern/value_index.md) |
| 全部の k について、「和が k になる組」の個数や合計 | [畳み込み](pattern/convolution.md) |

## 2. 何が与えられるか

| 問題文にあること | 開くファイル |
|---|---|
| 頂点と辺（グラフ）。街と道、人と友達関係 | [グラフ](guide/graph.md) |
| N 頂点 N 辺の連結なグラフ | [頂点と辺が同じ数の連結グラフ（閉路が1つ）](pattern/namori.md) |
| 木（N 頂点で辺が N − 1 本） | [根付き木](src/graph/tree.md)、[木 DP](pattern/tree_dp.md)、[全方位木 DP](src/graph/reroot.md)。部分木ごとの種類数なら [小さいほうを大きいほうに移す](pattern/merge_small.md) の「木の上で使う」 |
| マス目 | 移動なら [グリッドの BFS](pattern/grid_bfs.md)。長方形の中の合計なら [2次元累積和](src/ds/cumsum2d.md)。回転や平行移動で一致するかなら [マス目を回す・ずらして比べる](pattern/grid_rotate.md)。壁にぶつかるまで上下左右に見るなら [各マスから同じ向きに何マス続くか](pattern/grid_run.md) |
| 文字列 | [文字列](guide/string.md) |
| 1 から N の並べ替え（順列） | [順列を輪に分ける](pattern/perm_cycle.md)。大小の入れ替わりを数えるなら [値を添字にする](pattern/value_index.md) |
| 1人につき1つの行き先（i から A_i へ、i は A_i を指名） | [各頂点から辺が1本のグラフ](pattern/functional_graph.md) |
| 数列と、その区間 [L, R] への問いや書き換え | [区間クエリ](guide/range_query.md) |
| 円形に並んだもの。N 番目の次は 1 番目 | [円形に並んだものは2周ぶん並べる](pattern/circular.md) |
| 連続する部分（区間）のうち、条件を満たすものの個数や最長 | [しゃくとり法](pattern/two_pointers.md)、[累積和](pattern/cumsum.md) |
| 連続でなくてよい部分（部分列） | [DP](guide/dp.md)、[最長増加部分列](src/dp/lis.md)、[次にその文字が出る位置の表](pattern/next_char.md)。作れる列の種類数なら [部分列を、同じものは1回だけ数える](pattern/distinct_subseq.md) |
| 区間がたくさん（L_i と R_i の組） | 重なりの数なら [いもす法](pattern/imos.md)。どれかに覆われている部分なら [重なる区間を1つにまとめる](pattern/interval_union.md)。重ならないように選ぶなら [区間を右端の早い順に取る](pattern/interval_greedy.md)。ある時点で有効なものの最大・最小が要るなら [できごとを座標の順に並べて処理する](pattern/event_sort.md) |
| 1つのものに数が2つ付いていて、条件も2つ（幅も高さも〜以上、x も y も〜以下） | [できごとを座標の順に並べて処理する](pattern/event_sort.md) の手順 4 |
| 点の座標、距離 | 距離を比べる・点を回す・円が交わるかなら [点を回す・距離を比べる・円が交わるか](pattern/geometry_basic.md)。一直線に並ぶか・どちら側か・面積・角度の順に並べるなら [外積で向きを調べる](pattern/cross.md)。縦と横の差を足した距離なら [詰まったとき](guide/stuck.md) の 7。値が大きければ [座標圧縮](src/misc/compress.md) |
| 整数が1つか2つだけ（N、または A と B） | [制約から絞る](guide/constraints.md) の N の大きさの表 |

## 3. 問題文に出てくる言葉

### 列や集まりへの操作

| 言葉 | 開くファイル |
|---|---|
| 同じ操作を K 回。K が 10^9 以上 | 下の「同じ操作を K 回」 |
| 列から決まった並びを取り除くと、左右がくっつく。括弧の対応 | [消すと前後がくっつく列はスタックで](pattern/stack_erase.md) |
| 「x の直後に y を入れる」「x を取り除く」 | [列の途中に入れる・途中から消す](pattern/linked_list.md) |
| 箱の中身を全部ほかの箱に移す。2つの集まりを1つにまとめる | [小さいほうを大きいほうに移す](pattern/merge_small.md) |
| 1つだけ取り除いた（書き換えた）ときの、残り全体の gcd・最大・最小 | [1つ除いた残りは、前からと後ろからの累積で](pattern/prefix_suffix.md) |
| 大きいほうから K 個、小さいほうから K 個 | [上位 K 個の和](src/ds/topk.md) |
| 連続する K 個の最小値・最大値を、全部の位置で | [幅 K の窓の最小値を全部の位置で](pattern/slide_min.md) |
| 「区間を全部 x に塗る」「位置 x で切る」「x とつながっている同じ色のマス」 | [区間のまとまりを set で持つ](pattern/interval_set.md) |
| 隣どうしを入れ替えて並べ替える最小回数。自分より前にある大きい数の個数 | [値を添字にする](pattern/value_index.md)（転倒数） |
| 左（右）を見て、最初に自分より大きい（小さい）もの。見える建物 | [左右で最初に自分より小さい要素](pattern/monotone_stack.md) |
| 「使われていたら、空いている所まで右にずらす」「まだ塗られていない所だけ塗る」 | [処理済みを飛ばして次へ](pattern/uf_skip.md) |
| mex、含まれていない最小の 0 以上の整数 | [入っていない最小の数（mex）を保つ](pattern/mex.md) |
| だんだん大きくなるように選ぶ | [最長増加部分列](src/dp/lis.md) |
| 並べ替えると一致するか。出てくる値の種類が同じか | [集まりが等しいかをハッシュで比べる](pattern/set_hash.md) |
| 回文、同じ文字列かどうか | [ローリングハッシュ](src/string/rhash.md) |

### 数の性質

| 言葉 | 開くファイル |
|---|---|
| xor、⊕、排他的論理和 | [xor の性質を使う](pattern/xor.md)。「いくつか選んだ xor で作れる値」なら [基底](pattern/xor_basis.md) |
| AND・OR・xor で作る値を最大にする。「K 以下の X を選ぶ」 | [上のビットから順に決める](pattern/bit_greedy.md) |
| 最大公約数、倍数、約数、互いに素 | [倍数をまとめて回す](pattern/harmonic.md)、[素数まわり](src/math/prime.md) |
| 素数、素因数分解 | [素数まわり](src/math/prime.md) |
| 「m で割った余りが〜になる」「何回目で元の場所に戻る」 | [拡張ユークリッド](src/math/extgcd.md) |
| N ÷ i の切り捨て | [割り算の商が同じ範囲をまとめる](pattern/floor_block.md)。負の数の割り算なら [割り算の切り捨て・切り上げ](src/math/divs.md) |
| 桁、「N 以下の整数のうち〜なもの」 | [桁 DP](pattern/digit_dp.md) |
| b 進法。使える数字が決まっている数の K 番目。「A, B, …, Z, AA, AB, …」 | [b 進法に直す・b 進法として読む](pattern/base_conv.md) |
| 答えが「もっと小さい値の答え」を使った式で決まっている（f(N) = f(N ÷ 2) + …） | [メモ化再帰](pattern/memo.md) |

### つながり・順序・関係

| 言葉 | 開くファイル |
|---|---|
| 最短、最小の移動回数、最小のコストで行く | [グラフ](guide/graph.md) の最短路の表。今いる場所だけで次が決まらないなら [状態を頂点にする](pattern/state_graph.md)。発車の時刻が決まっているなら [辺のコストが着いた時刻で変わる](pattern/dijkstra_custom.md) |
| 「行ける一番遠くまで進む」をくり返して、何回で届くかを何度も聞かれる | [ダブリング](src/graph/doubling.md) の「何回進めば届くか」 |
| 「いずれかの〜から距離 D 以内」「最も近い〜までの距離」 | [始点をまとめる](pattern/multi_source.md) |
| 「頂点 k を必ず通る」「辺を1本足すと最短はどうなるか」 | [両端から距離を出す](pattern/two_ends.md) |
| 最短経路は何通りあるか | [最短経路を数える](pattern/shortest_count.md) |
| 全部をつなぐための最小のコスト | [軽い辺から順につなぐ（最小全域木）](pattern/mst.md) |
| 同じグループ、つながっている、行き来できる | [Union-Find](src/graph/uf.md) |
| 「A_x と A_y の差は d」のような、2つの差の情報がたくさん | [重み付き Union-Find](src/graph/wuf.md) |
| 「A は B より先に」 | [トポロジカルソート](src/graph/topo.md) |
| 2つのグループに分ける、隣どうしは違う | [二部グラフ判定](src/graph/bipartite.md) |
| 消す、切る、壊す（グラフの辺や頂点） | [削除は逆から読んで追加にする](pattern/uf_reverse.md) |
| 取り除くと行き来できなくなる辺・頂点 | [橋と関節点](src/graph/lowlink.md) |
| 2つのグループの間で、できるだけ多くの組を作る。切り離すための最小のコスト | [最大流](src/graph/maxflow.md) |
| 1対1に割り当てて、コストの合計を最小にする（N が数百まで） | [ACL にある道具](guide/acl.md) の最小費用流。N が 20 以下なら [bit DP](pattern/bit_dp.md) |
| 1つ1つが2択で、「どちらか一方は必ず」「同時にはできない」という条件がたくさん | [2-SAT](src/graph/twosat.md) |

### 同じ操作を K 回

K が大きくて1回ずつ追えないとき。操作の形で分ける。

| 操作の形 | 開くファイル |
|---|---|
| 各頂点・各位置の行き先が1つに決まっている | [ダブリング](src/graph/doubling.md) |
| 順列を動かす、順列にしたがって動く | [順列を輪に分ける](pattern/perm_cycle.md) |
| DP の移り方が毎回同じ | [行列累乗](src/math/matrix.md) |
| 状態の種類が少ない（10^6 通り以下）。始まりは1つ | [いつか同じ状態に戻る（周期）](pattern/cycle.md) |
| どれでもない | 小さい K で実験して、K 回後の形を式にする（[ARC の考察](guide/arc.md) の実験の雛形） |

## 4. 制約の数字

| 制約 | 意味 | 開くファイル |
|---|---|---|
| N が 20 以下 | 選び方 2^N 通りを全部見られる | [bit 全探索](pattern/bit_search.md)、[bit DP](pattern/bit_dp.md) |
| N が 10 から 12 以下で、グループに分ける | 分け方を全部作れる | [グループ分けを全部試す](pattern/partition_enum.md) |
| N が 16 前後で、全体をグループに分ける | 「集合の中の部分集合」を全部見られる（3^N） | [bit DP](pattern/bit_dp.md) の3つ目の雛形 |
| N が 20 前後で、「s に含まれる集合全部」についての和や最大が、全部の s について要る | 3^N は間に合わないが、2^N × N でまとめられる | [全部の集合について、その部分集合の和を求める](pattern/subset_sum.md) |
| N が 40 以下 | 半分ずつなら全部見られる | [半分全列挙](pattern/half_enum.md) |
| 種類の数が 10 から 20 以下（文字が 10 種類、色が 16 色） | 「使った種類の集合」を DP の状態にできる | [bit DP](pattern/bit_dp.md)、[DP](guide/dp.md) の「状態に何を足すか」 |
| N が 300 から 500 | N^3 が間に合う | [区間 DP](pattern/interval_dp.md)、[ワーシャル・フロイド法](src/graph/warshall_floyd.md) |
| N が 3000 から 5000 | N^2 が間に合う | 状態が2つの [DP](guide/dp.md) |
| N が 2000 から 3000 なのに N^3 かかる。計算回数が 10^10 前後 | 0/1 の配列どうしの計算なら 64 倍速くできる | [bitset でまとめて計算する](pattern/bitset.md) |
| N や K が 10^18 | 1つずつは追えない | 上の「同じ操作を K 回」、[桁 DP](pattern/digit_dp.md) |

ここに無い大きさは [制約から絞る](guide/constraints.md)。

## 5. 開いても方針が立たないとき

[詰まったとき](guide/stuck.md) を上から順に試す。

## 6. 方針が決まったあと

- 部品の書き方は、[INDEX.md](INDEX.md) の「部品カード」の表から探す。
- `set`、`map`、`priority_queue`、並べ替え、二分探索の書き方は [STL の書き方早見](guide/stl.md)。
- 余りを取る計算を自動にしたいときは、[ACL にある道具](guide/acl.md) の modint。
- 提出する前に [提出前チェック](guide/check.md)。
