#include <cstddef>
#include <print>
#include <string>

// 1. 宣言（プロトタイプ）
int Add(int a, int b);

// 2. 戻り値なし
void PrintHp(int hp) {
    std::println("hp: {}", hp);
}

// 3. オーバーロード
int Damage(int base) {
    return base;
}
int Damage(int base, double multiplier) {
    return static_cast<int>(base * multiplier);
}
void Log(int value) {
    std::println("int: {}", value);
}
void Log(const std::string& value) {
    std::println("string: {}", value);
}

// 4. デフォルト引数
void Spawn(const std::string& name, int level = 1, bool boss = false) {
    std::println("spawn {} lv{} boss={}", name, level, boss);
}

// 5. 引数の渡し方 (値 と const 参照)
int Square(int x) {                                 // 小さな型は値渡し
    return x * x;
}
std::size_t NameLength(const std::string& name) {   // 大きな型は const 参照
    return name.size();
}

// 6. auto 戻り値と早期 return
auto Clamp(int value, int lo, int hi) {
    if (value < lo) return lo;
    if (value > hi) return hi;
    return value;
}

// 7. 再帰
int Factorial(int n) {
    if (n <= 1) return 1;
    return n * Factorial(n - 1);
}

int main() {
    std::println("Add: {}", Add(2, 3));
    PrintHp(80);

    std::println("Damage(10) = {}", Damage(10));
    std::println("Damage(10, 1.5) = {}", Damage(10, 1.5));
    Log(42);
    Log(std::string{"hello"});

    Spawn("Slime");
    Spawn("Goblin", 5);
    Spawn("Dragon", 50, true);

    std::println("Square(7) = {}", Square(7));
    std::println("NameLength = {}", NameLength("Knight"));

    std::println("Clamp(150, 0, 100) = {}", Clamp(150, 0, 100));
    std::println("Factorial(5) = {}", Factorial(5));
}

// 1. 定義
int Add(int a, int b) {
    return a + b;
}
