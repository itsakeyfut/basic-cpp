# 05_reference 練習問題 解答

## Q1
```cpp
int score{0};
int& ref{score};
ref = 100;
std::println("score={}", score);   // 100
```
参照は初期化必須です。

## Q2
```cpp
int bonus{50};
ref = bonus;   // 付け替えではなく score に 50 を代入
std::println("score={} bonus={}", score, bonus);   // 50 50
```

## Q3
```cpp
void Heal(Player& player, int amount) {
    player.hp += amount;
}
```

## Q4
```cpp
void PrintPlayer(const Player& player) {
    std::println("{} hp={}", player.name, player.hp);
}
```
読むだけの構造体は `const T&` でコピーを避けます。

## Q5
```cpp
for (auto& p : party) {
    p.hp += 10;
}
for (const auto& p : party) {
    PrintPlayer(p);
}
```
`for (auto p : party)` だとコピーを変更するだけで、元は変わりません。

## Q6
```cpp
int& LeaderHp(std::vector<Player>& party) {
    return party.front().hp;
}
LeaderHp(party) = 1;
PrintPlayer(party.front());   // Knight hp=1
```
返してよいのは呼び出し側より長生きするものの参照だけです。ローカル変数の参照は返しません。

## 参考
- 詳しくは [05_reference/README.md](../README.md)
- [Reference declaration (cppreference)](https://en.cppreference.com/w/cpp/language/reference)