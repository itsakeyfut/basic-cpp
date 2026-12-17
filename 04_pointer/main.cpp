#include <array>
#include <print>
#include <string>

struct Enemy {
    std::string name;
    int hp;
};

// 5. ポインタ引数 (null を許す「任意の対象」)
void ApplyDamage(Enemy* target, int damage) {
    if (target == nullptr) {
        std::println("no target");
        return;
    }
    target->hp -= damage;
}

int main() {
    // 1. アドレスと間接参照
    int hp{100};
    int* p{&hp};                         // hp のアドレスを持つ
    std::println("hp={} *p={}", hp, *p);
    *p = 80;                             // p の指す先 (hp) を書き換える
    std::println("hp={}", hp);

    // 2. nullptr
    int* none{nullptr};
    if (none == nullptr) {
        std::println("none is null");
    }
    // *none = 1;  // 未定義動作 (クラッシュ)

    // 3. 構造体へのポインタと ->
    Enemy slime{"Slime", 30};
    Enemy* target{&slime};
    target->hp -= 10;             // (*target).hp と同じ
    std::println("{} hp={}", target->name, target->hp);

    // 4. const とポインタ
    const int max_hp{200};
    const int* read_only{&max_hp};  // 指す先を変更できない
    // *read_only = 1;              // コンパイルエラー
    int mp{50};
    int* const fixed{&mp};         // ポインタ自体を付け替えできない
    *fixed = 60;
    // fixed = &hp;                 // コンパイルエラー
    std::println("max_hp={} mp={}", *read_only, mp);

    // 5. 関数にポインタを渡す
    ApplyDamage(&slime, 5);
    ApplyDamage(nullptr, 5);
    std::println("slime hp={}", slime.hp);

    // 6. 配列とポインタ演算
    std::array<int, 3> scores{10, 20, 30};
    int* first{scores.data()};
    std::println("first={} second={}", *first, *(first + 1));

    // 7. ダングリングポインタ
    int* dangling{nullptr};
    {
        int temp{42};
        dangling = &temp;
    }  // temp の寿命はここで終わる
    // std::println("{}", *dangling); // 未定義動作
    std::println("sizeof(int*)={}", sizeof(int*));
}