# 02_control_flow 練習問題 解答

## Q1
```cpp
if (hp <= 0) {
    std::println("dead");
} else if (hp < 50) {
    std::println("low hp: {}", hp);
} else {
    std::println("healthy");
}
```
条件は上から順に評価されるので、厳しい条件を先に書きます。

## Q2
```cpp
if (auto total = hits[0] + hits[1]; total > 10) {
    std::println("combo: {}", total);
}
```
`total` の寿命が if の中に閉じるので、名前が外に漏れません。

## Q3
```cpp
switch (weapon) {
    case Weapon::Sword: std::println("melee attack"); break;
    case Weapon::Bow:   std::println("range attack"); break;
    case Weapon::Staff: std::println("magic attack"); break;
}
```
`default` を書かずに全列挙子を並べると、列挙子を追加したときに `-Wswitch` 警告で漏れに気づけます。`break` を忘れると次の case に落ちます。

## Q4
```cpp
for (const auto& item : items) {
    std::println("{}", item);
}
```
`std::string` のような大きな型は `const auto&` でコピーを避けます。`int` なら値で受けて構いません。

## Q5
```cpp
for (std::size_t i{0}; i < hits.size(); ++i) {
    std::println("hits[{}] = {}", i, hits[i]);
}
```
`size()` は `std::size_t` を返すので、型を揃えると符号の比較警告が出ません。

## Q6
`frame = 12`、`a = 10`、`b = 12`

後置は古い値を返してから増やし、前置は増やしてから返します。値を使わない場面では `++i` に統一します。

## Q7
```cpp
int raw[4]{1, 2, 3, 4};
std::string name{"Knight"};
std::println("{} {} {}", std::size(raw), hits.size(), name.size()); // 4 3 6
```
生配列は `.size()` を持たないので `std::size()` を使います。`length()` は `std::string` だけにある `size()` の別名です。

## Q8
```cpp
for (auto i = std::ssize(hits) - 1; i >= 0; --i) {
    std::println("hits[{}] = {}", i, hits[i]);
}
```
`std::size_t` で `i >= 0` と書くと常に真になり、0 から引いて巨大な値になって無限ループします。`std::ssize()` は符号付きのサイズを返します。

## 参考
- 詳しくは [02_control_flow/README.md](../README.md)
- [if 文 (cpprefjp)](https://cpprefjp.github.io/lang/cpp17/selection_statements_with_initializer.html)
- [std::ssize (cpprefjp)](https://cpprefjp.github.io/reference/iterator/ssize.html)
