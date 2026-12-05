---
title: b 進法に直す・b 進法として読む
level: C
area: math
words: [b 進法, 2 進法で表す, 使える数字が決まっている数の K 番目, A から Z の次は AA, 桁に分ける, 基数変換, 進数, N 進数, 2 進数, 26 進数]
---

# b 進法に直す・b 進法として読む

数を b 進法の桁に分ける書き方と、「使える数字が b 種類だけの数を小さい順に並べたときの K 番目」が b 進法そのものになること。

## 兆候

- 「b 進法で表したとき」「8 進法で 7 を含まない」。
- 「0, 2, 4, 6, 8 だけでできた数のうち、小さいほうから K 番目」のように、使える数字が b 種類に限られている。
- 「A, B, …, Z, AA, AB, …」のような名前の付け方。

## 考える手順

1. b 進法の桁は、「b で割った余りを取り出して、b で割る」をくり返すと、下の桁から順に出てくる。
2. 使える数字が b 種類（0 を含む）の数を小さい順に並べると、K 番目（1 番目は 0）は、K − 1 を b 進法で書いて、各桁を「使える数字の小さいほうから何番目か」として読み替えたもの。
3. 「A から Z、次は AA」の形は、0 にあたる文字が無い。桁を取り出す前に毎回 1 を引く。

## 雛形

x を b 進法に直す。`d` は下の桁から順に入る（x が 0 なら空）。数として出力するときは、空なら 0 を1つ入れる（`if (d.empty()) d.pub(0);`）。手順 2 の K = 1 がこれに当たる。

```cpp
vll d;
for (ll y = x; y > 0; y /= b) d.pub(y % b);
```

上の桁から順に並んだ桁の列 `e` を、b 進法の数として読む。

```cpp
ll v = 0;
for (ll c : e) v = v * b + c;
```

n 番目（1 番目は "a"、26 番目は "z"、27 番目は "aa"）の名前。

```cpp
string t;
for (ll y = n; y > 0; y = (y - 1) / 26) t += (char)('a' + (y - 1) % 26);
reverse(all(t));
```

## 例題

- [ABC336 C Even Digits](https://atcoder.jp/contests/abc336/tasks/abc336_c)：手順 2 の形。N − 1 を 5 進法に直し、各桁を 2 倍する
- [ABC234 C Happy New Year!](https://atcoder.jp/contests/abc234/tasks/abc234_c)：K を 2 進法に直し、1 を 2 に読み替える
- [ABC171 C One Quadrillion and One Dalmatians](https://atcoder.jp/contests/abc171/tasks/abc171_c)：3つ目の雛形そのまま
- [ABC186 C Unlucky 7](https://atcoder.jp/contests/abc186/tasks/abc186_c)：1 から N の全部について、10 進法と 8 進法の桁に 7 があるかを調べる
