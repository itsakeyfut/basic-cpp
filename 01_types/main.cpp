#include <cstdint>
#include <cstddef>
#include <array>
#include <iterator>
#include <limits>
#include <print>

int main() {
    // 1. 基本型とサイズ
    std::println("bool   : {} byte", sizeof(bool));
    std::println("char   : {} byte", sizeof(char));
    std::println("int    : {} byte", sizeof(int));
    std::println("long   : {} byte", sizeof(long));
    std::println("float  : {} byte", sizeof(float));
    std::println("double : {} byte", sizeof(double));

    // 2. 固定幅整数
    std::int32_t hp    = 100;
    std::uint8_t level = 5;
    std::int64_t exp   = 1'000'000'000'000;
    std::println("hp={} level={} exp={}", hp, level, exp);

    // 3. 波括弧初期化と縮小変換
    int    a{42};
    double b{3.14};
    // int c{3.14};  // コンパイルエラー: 縮小変換
    int    d = 3.14; // 通ってしまう（3 になる）
    std::println("a={} b={} d={}", a, b, d);

    // 4. auto
    auto speed = 600.0f;       // float
    auto count = 10;             // int
    auto big = 10LL;       // long long
    auto name = "Hero"; // const char*
    std::println("speed={} count={} big={} name={}", speed, count, big, name);

    // 5. 範囲とオーバーフロー
    std::println("int32 max = {}", std::numeric_limits<std::int32_t>::max());
    std::uint8_t u = 255;
    ++u;
    std::println("uint8 255 + 1 = {}", u);
    // 符号付き整数のオーバーフローは未定義動作

    // 6. 浮動小数点の誤差
    double sum = 0.1 + 0.2;
    std::println("0.1 + 0.2 = {:.17f}", sum);
    std::println("sum == 0.3 ? {}", sum == 0.3);
}
