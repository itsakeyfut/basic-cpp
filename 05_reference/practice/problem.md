# 05_reference 練習問題

構文を覚えているかの確認です。`main.cpp` の TODO を埋めて `make run 05_reference/practice/` で確かめます。目安は10分です。

## Q1. 参照の宣言
`int score{0};` の参照 `ref` を宣言し、ref 経由で score を 100 にして表示してください。

## Q2. 代入と付け替え
Q1 の後に `int bonus{50};` を作り、`ref = bonus;` を実行してください。score と bonus を表示し、何が起きたかコメントで書きます。

## Q3. 変更する引数
`struct Player { std::string name; int hp; };` を使い、hp を回復する `void Heal(??? player, int amount)` を書いてください。

## Q4. 読むだけの引数
Player を `Knight hp=80` の形式で表示する `void PrintPlayer(??? player)` を書いてください。

## Q5. 範囲 for
`std::vector<Player> party{{"Knight", 80}, {"Mage", 50}};` の全員の hp を 10 増やし、その後に全員を表示してください。ループ変数の型を使い分けます。

## Q6. 参照を返す
`int& LeaderHp(std::vector<Player>& party)` を書き、先頭の hp の参照を返してください。戻り値に 1 を代入して表示します。