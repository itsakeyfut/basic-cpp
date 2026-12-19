#include <print>
#include <string>
#include <vector>

struct Enemy {
    std::string name;
    int hp;
};

// 3. 変更する引数は参照で受ける（null にならない）
void ApplyDamage(Enemy& target, int damage) {
    target.hp -= damage;
}

// 4. 読むだけなら const 参照（コピーしない）
void PrintEnemy(const Enemy& enemy) {
    std::println("{} hp={}", enemy.name, enemy.hp);
}

// 6. 参照を返す（寿命が呼び出し側より長いものだけ）
int& FirstHp(std::vector<Enemy>& enemies) {
    return enemies.front().hp;
}

// 7. ダングリング参照 (やってはいけない)
// const std::string& BadName() {
//     std::string temp{"Ghost"};
//     return temp;   // temp は関数を抜けると破棄される
// }

int main() {
    // 1. 参照は別名
    int hp{100};
    int& ref{hp}; // ref は hp そのもの
    ref = 80;
    std::println("hp={} ref={}", hp, ref);

    // 2. 付け替えはできない
    int mp{50};
    ref = mp;     // ref を mp に付け替えるのではなく、hp に 50 を代入
    std::println("hp={} mp={}", hp, mp);
    // int& empty; // コンパイルエラー: 初期化必須

    // 3, 4. 関数引数
    Enemy slime{"Slime", 30};
    ApplyDamage(slime, 10);
    PrintEnemy(slime);

    // 5. 範囲 for と参照
    std::vector<Enemy> enemies{{"Goblin", 40}, {"Orc", 80}};
    for (auto& e : enemies) { // 変更する
        e.hp -= 5;
    }
    for (const auto& e : enemies) { // 読むだけ
        PrintEnemy(e);
    }

    // 6. 参照を返す
    FirstHp(enemies) = 999;
    PrintEnemy(enemies.front());

    // 8. const 参照は一時オブジェクトを束縛できる
    const std::string& title{std::string{"Boss"} + " Battle"};
    std::println("{}", title);
}