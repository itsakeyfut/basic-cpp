#include <array>
#include <cstddef>
#include <iterator>
#include <print>
#include <string>

enum class State { Idle, Walk, Run, Dead };

int main() {
    // 1. if / else if / else
    int hp = 30;
    if (hp <= 0) {
        std::println("dead");
    } else if (hp < 50) {
        std::println("low hp: {}", hp);
    } else {
        std::println("healthy");
    }

    // 2. 初期化付き if (C++17)
    std::array<int, 4> damages{5, 12, 0, 30};
    if (auto total = damages[0] + damages[1]; total > 10) {
        std::println("combo damage: {}", total);
    }
    // total はここでは使えない

    // 3. switch
    State state = State::Run;
    switch (state) {
        case State::Idle: std::println("idle"); break;
        case State::Walk: std::println("walk"); break;
        case State::Run:  std::println("run"); break;
        case State::Dead: std::println("dead"); break;
    }

    // 4. 範囲 for
    for (int d : damages) {
        std::println("damage {}", d);
    }
    std::array<std::string, 2> names{"Slime", "Goblin"};
    for (const auto& name : names) { // コピーを避ける
        std::println("enemy {}", name);
    }

    // 5. インデックス付き for と std::size_t
    for (std::size_t i = 0; i < damages.size(); ++i) {
        std::println("damages[{}] = {}", i, damages[i]);
    }

    // 5-2. 前置と後置
    int a = 5;
    int b = a++; // b = 5, a = 6 (使ってから増やす)
    int c = ++a; // c = 7, a = 7 (増やしてから使う)
    std::println("a={}  b={} c={}", a, b, c);

    // 5-3. サイズの取り方
    int raw[3]{1, 2, 3};
    std::string word{"Hero"};
    std::println("std::size(raw)={} damages.size()={} word.size()={} word.length()={}", std::size(raw), damages.size(), word.size(), word.length());

    // 6. 符号なしの落とし穴と std::ssize
    std::size_t zero = 0;
    std::println("0 - 1 (size_t) = {}", zero - 1);
    for (auto i = std::ssize(damages) - 1; i >= 0; --i) {
        std::println("reverse damages[{}] = {}", i, damages[i]);
    }

    // 7. break と continue
    for (int d : damages) {
        if (d == 0) continue; // ミスは飛ばす
        if (d >= 30) {
            std::println("critical! stop");
            break;
        }
        std::println("hit {}", d);
    }

    // 8. while と do-while
    int enemies = 3;
    while (enemies > 0) {
        std::println("enemies left: {}", enemies);
        --enemies;
    }
    int retry = 0;
    do {
        std::println("try #{}", retry);
        ++retry;
    } while (retry < 2);
}