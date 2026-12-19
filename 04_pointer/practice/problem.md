# 04_pointer 練習問題

構文を覚えているかの確認です。`main.cpp` の TODO を埋めて `make run 04_pointer/practice/` で確かめます。目安は10分です。

## Q1. アドレスと間接参照
`int gold{500};` を作り、それを指すポインタ `p` を宣言してください。`p` 経由で gold を 300 に書き換え、gold を表示します。

## Q2. nullptr
何も指さないポインタ `int* target` を宣言し、null かどうかを判定して `no target` と表示してください。

## Q3. 構造体と ->
`struct Item { std::string name; int count; };` を使い、`Item potion{"Potion", 3};` を指すポインタ経由で count を 1 増やして表示してください。

## Q4. const とポインタ
次の2つを宣言してください。
- `max_level` (const int, 99) を指し、指す先を変更できないポインタ `read_only`
- `level` (int, 1) を指し、付け替えできないポインタ `fixed`。fixed 経由で level を 2 にする

## Q5. ポインタ引数
`void UseItem(Item* item)` を書いてください。item が null なら `no item` と表示し、そうでなければ count を 1 減らします。`&potion` と `nullptr` の両方で呼びます。

## Q6. 配列とポインタ
`std::array<int, 3> damages{5, 10, 15};` の先頭を指すポインタを `data()` で取り、ポインタ演算で3番目の要素を表示してください。