# 04_pointer 練習問題 解答

## Q1
```cpp
int gold{500};
int* p{&gold};
*p = 300;
std::println("gold={}", gold);   // 300
```

## Q2
```cpp
int* target{nullptr};
if (target == nullptr) {
    std::println("no target");
}
```
`NULL` や `0` ではなく `nullptr` を使います。

## Q3
```cpp
Item potion{"Potion", 3};
Item* ptr{&potion};
ptr->count += 1;
std::println("{} x{}", ptr->name, ptr->count);   // Potion x4
```

## Q4
```cpp
const int max_level{99};
const int* read_only{&max_level};   // *read_only = 1; はエラー

int level{1};
int* const fixed{&level};           // fixed = &other; はエラー
*fixed = 2;
```
`*` の左の const は指す先、右の const はポインタ自体にかかります。

## Q5
```cpp
void UseItem(Item* item) {
    if (item == nullptr) {
        std::println("no item");
        return;
    }
    item->count -= 1;
}
UseItem(&potion);
UseItem(nullptr);
```
必ずある対象なら参照 (05_reference) にします。ポインタ引数は「無いこともある」ときだけ。

## Q6
```cpp
std::array<int, 3> damages{5, 10, 15};
int* first{damages.data()};
std::println("{}", *(first + 2));   // 15
```
実際のコードでは `damages[2]` と書きます。ポインタ演算は読めれば十分です。

## 参考
- 詳しくは [04_pointer/README.md](../README.md)
- [nullptr (cpprefjp)](https://cpprefjp.github.io/lang/cpp11/nullptr.html)