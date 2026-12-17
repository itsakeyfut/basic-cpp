# 02_control_flow 練習問題

構文を覚えているかの確認です。`main.cpp` の TODO を埋めて `make run 02_control_flow/practice/` で確かめます。目安は10分です。

## Q1. if / else if / else
`int hp{30};` について、0 以下なら `dead`、50 未満なら `low hp: 30`、それ以外は `healthy` と表示してください。

## Q2. 初期化付き if
`std::array<int, 3> hits{8, 4, 15};` の先頭2つの合計を `total` として if の中で宣言し、10 より大きければ `combo: 12` と表示してください。`total` が if の外で使えないことも確かめます。

## Q3. switch と enum class
`enum class Weapon { Sword, Bow, Staff };` を使い、`Weapon::Bow` のとき `range attack` と表示する switch を書いてください。全ての列挙子に case を書きます。

## Q4. 範囲 for
`std::array<std::string, 3> items{"Potion", "Ether", "Elixir"};` を、コピーせずに1行ずつ表示してください。

## Q5. インデックス付き for
`hits` を `hits[0] = 8` の形式で表示してください。ループ変数の型は `std::size_t`、初期化は `{}`、増分は前置にします。

## Q6. 前置と後置
次の実行後の `frame`、`a`、`b` を予想してから表示して確かめてください。
```cpp
int frame{10};
int a = frame++;
int b = ++frame;
```

## Q7. サイズの取り方
次のサイズを表示してください。
- `int raw[4]{1, 2, 3, 4};` の要素数
- `hits` の要素数
- `std::string name{"Knight"};` の文字数

## Q8. 逆順ループ
`hits` を最後の要素から先頭まで表示してください。`std::size_t` の 0 - 1 の落とし穴を避けた書き方にします。
