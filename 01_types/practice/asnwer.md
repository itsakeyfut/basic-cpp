# 01_types 練習問題 解答

## Q1
```cpp
std::int32_t hp{100};
std::uint8_t item_count{99};
std::int64_t total_gold{5'000'000'000};
```
保存や通信に使う値はサイズが仕様の一部なので、固定幅整数にします。

## Q2
1. 縮小変換なのでコンパイルエラーになります
2. `int hit{static_cast<int>(damage)};` で 12 になります

切り捨てを意図していることを `static_cast` でコードに残します。

## Q3
`int` / `double` / `float` / `long long` / `const char*`

`f` が無い小数は `double` です。文字列リテラルは `std::string` ではありません。

## Q4
```cpp
std::println("{}", std::numeric_limits<std::int32_t>::max()); // 2147483647
std::println("{}", std::numeric_limits<std::uint8_t>::min()); // 0
```

## Q5
```cpp
std::uint8_t ammo{0};
--ammo;
std::println("{}", ammo); // 255
```
符号なしは 0 の下で最大値に戻ります。残弾のように引き算する値で気づかずに起きやすいバグです。

## Q6
```cpp
double pos = 0.1 + 0.2;
std::println("{}", std::abs(pos - 0.3) < 1e-9); // true
```
浮動小数点は `==` で比べず、差の絶対値で比べます。

## Q7
1. `int` 2. `std::int32_t` などの固定幅整数 3. `std::size_t` 4. `float`

座標は UE の `FVector` と同じく `float` (UE5 では `double`) です。

## 参考
- 詳しくは [01_types/README.md](../README.md)
- [固定幅整数型 (cppreference)](https://cpprefjp.github.io/reference/cstdint.html)
- [std::numeric_limits (cpprefjp)](https://cpprefjp.github.io/reference/limits/numeric_limits.html)
