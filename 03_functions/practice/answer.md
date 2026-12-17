# 03_functions 練習問題 解答

## Q1
```cpp
int Heal(int hp, int amount);          // main の前

int Heal(int hp, int amount) {         // main の後
    return hp + amount;
}
// Heal(40, 25) == 65
```
宣言が無いと、`main` の時点で `Heal` が見えずコンパイルエラーになります。

## Q2
```cpp
void Greet(const std::string& name) {
    std::println("Welcome, {}", name);
}
```

## Q3
```cpp
int Attack(int power) {
    return power;
}
int Attack(int power, double critical) {
    return static_cast<int>(power * critical);
}
```
戻り値の型だけが違うオーバーロードは書けません。引数の数か型を変えます。

## Q4
```cpp
void SpawnEnemy(const std::string& name, int level = 1, bool elite = false) {
    std::println("{} lv{} elite={}", name, level, elite);
}
```
デフォルト引数は右側から順に付けます。宣言と定義を分けるときは宣言側にだけ書きます。

## Q5
```cpp
int Double(int x) { return x * 2; }
std::size_t CountChars(const std::string& text) { return text.size(); }
```
`int` のような小さな型は値渡し、`std::string` のような大きな型は `const` 参照にします。

## Q6
```cpp
auto ClampSpeed(int value, int max) {
    if (value > max) return max;
    if (value < 0) return 0;
    return value;
}
```
`auto` 戻り値は、全ての `return` が同じ型である必要があります。

## Q7
```cpp
int TotalExp(int n) {
    if (n <= 1) return 0;
    return n * 100 + TotalExp(n - 1);
}
// TotalExp(4) == 400 + 300 + 200 == 900
```
終了条件を先に書きます。忘れるとスタックオーバーフローします。

## 参考
- 詳しくは [03_functions/README.md](../README.md)
- [関数のオーバーロード (cpprefjp)](https://cpprefjp.github.io/lang/cpp11.html)
- [戻り値の型推論 (cpprefjp)](https://cpprefjp.github.io/lang/cpp14/return_type_deduction_for_normal_functions.html)
