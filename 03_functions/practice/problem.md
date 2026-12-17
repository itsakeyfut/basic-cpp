# 03_functions 練習問題

構文を覚えているかの確認です。`main.cpp` の TODO を埋めて `make run 03_functions/practice/` で確かめます。目安は10分です。

## Q1. 宣言と定義
`int Heal(int hp, int amount);` を `main` の前で宣言し、定義は `main` の後に書いてください。`Heal(40, 25)` の結果を表示します。

## Q2. 戻り値なし
プレイヤー名を受け取り `Welcome, Knight` と表示する関数 `Greet` を書いてください。

## Q3. オーバーロード
`Attack` を2つ書いてください。
- `Attack(int power)` は power をそのまま返す
- `Attack(int power, double critical)` は power * critical を int に切り捨てて返す

## Q4. デフォルト引数
`SpawnEnemy(name, level, elite)` を書き、level の既定値を 1、elite の既定値を false にしてください。`SpawnEnemy("Slime")` と `SpawnEnemy("Dragon", 50, true)` を呼びます。

## Q5. 引数の渡し方
次の2つの関数の引数を適切な渡し方で書いてください。
- `int Double(??? x)` : x * 2 を返す
- `std::size_t CountChars(??? text)` : 文字列の長さを返す

## Q6. auto 戻り値と早期 return
`ClampSpeed(value, max)` を `auto` 戻り値で書いてください。value が max を超えたら max、0 未満なら 0、それ以外は value を返します。

## Q7. 再帰
レベル n までに必要な累計経験値 `TotalExp(n)` を再帰で書いてください。レベル n に上がるには n * 100 必要で、`TotalExp(1)` は 0 です。`TotalExp(4)` を表示します。
