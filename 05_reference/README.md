# 05_reference: 参照、const 参照

## ポイント
- 参照は「既存の変数の別名」。`T&` で宣言し、初期化が必須
- 一度束縛したら付け替えできない。null も無い
- 必ずある対象を関数に渡すなら参照、無いこともあるならポインタ (04_pointer)
- 読むだけの大きな型は `const T&` で受け、コピーを避ける
- 参照も指す先の寿命を延ばさない (例外は 8 の const 参照のみ)

## 前提
- 03_functions、04_pointer

## 使うヘッダ
| ヘッダ | 何のために include するか | この章で使うもの |
|---|---|---|
| `<print>` | 書式付きで標準出力に表示する | `std::println` |
| `<string>` | 文字列を扱う | `std::string` |
| `<vector>` | 可変長配列を扱う | `std::vector`、`front()` |

参照、`&` は言語の機能なので include は不要です。

## 解説
### 1. 参照は別名
```cpp
int hp{100};
int& ref{hp};
ref = 80;   // hp が 80 になる
```
`ref` は hp を指す別の変数ではなく、hp そのものの別名です。`*` も `->` も要らず、普通の変数と同じように書けます。

**推奨**: `&` は型側に寄せて `int& ref` と書く (ポインタと同じ)。

### 2. 付け替えできない、初期化必須
```cpp
ref = mp;   // hp に mp の値を代入する
```
**推奨**: 「後で別の対象を指したい」「最初は無い」ならポインタを使う。参照で無理に表現しない。

### 3. 変更する引数は `T&`
```cpp
void ApplyDamage(Enemy& target, int damage);
ApplyDamage(slime, 10);   // 呼び出し側に & は不要
```
null チェックが不要になり、「必ずある」ことが型で表せます。

**推奨**: 出力のためだけの参照引数 (結果を書き込ませる) は避け、戻り値で返す。変更が本当に目的のときだけ `T&`。

### 4. 読むだけなら `const T&`
```cpp
void PrintEnemy(const Enemy& enemy);
```
**推奨**: 使い分けは次の通りです。
| 型 | 読むだけの引数 |
|---|---|
| `int`、`float`、`bool`、ポインタなど小さい型 | 値渡し |
| `std::string`、`std::vector`、構造体 | `const T&` |
| 文字列を読むだけ | `std::string_view` も候補 (09_string_view) |

### 5. 範囲 for と参照
```cpp
for (auto& e : enemies)       { e.hp -= 5; }
for (const auto& e : enemies) { PrintEnemy(e); }
```
`for (auto e : enemies)` は要素ごとにコピーされ、変更しても元に反映されません。

**推奨**: 基本は `const auto&`、変更するときだけ `auto&`。`int` などの小さい要素なら `auto` でも可。

### 6. 参照を返す
```cpp
int& FirstHp(std::vector<Enemy>& enemies);
FirstHp(enemies) = 999;
```
**推奨**: 参照を返すのは「呼び出し側より長生きするもの」(引数の中身、メンバ変数) に限る。迷ったら値で返す。

### 7. ダングリング参照
ローカル変数の参照を返すと、関数を抜けた時点で破棄済みのものを指します。ポインタと同じ未定義動作です。

**推奨**: ローカル変数は値で返す (コピーはムーブや RVO で消えるので気にしない。13_move で扱います)。

### 8. const 参照と一時オブジェクト
```cpp
const std::string& title{std::string{"Boss"} + " Battle"};
```
const 参照 (と右辺値参照) は一時オブジェクトを束縛し、その寿命を参照と同じだけ延ばします。`int&` (非 const) は一時オブジェクトを束縛できません。

**推奨**: この寿命延長には頼らず、ローカル変数なら `std::string title{...};` と値で持つ。この仕組みは「`const T&` 引数に一時オブジェクトを渡せる理由」として理解しておけば十分です。

## ハマりどころ
- `int& a = b, c;` の c は参照ではない
- `ref = other;` は付け替えではなく代入
- `auto x = ref;` は参照ではなくコピーになる (`auto&` が必要)
- `std::vector` の要素への参照は、`push_back` で再確保が起きるとダングリングになる
- 寿命延長は関数の戻り値経由では効かない (`const T& r = Get().member;` などは要注意)

## Unreal Engine ではこう使う
- 構造体や文字列は `const FString& Name`、`const FVector& Location` のように const 参照で受けるのが UE の標準スタイルです
- 変更・出力用の参照引数には `UPARAM(ref)` を付けるとブループリントで入力ピンになります。付けない `T&` 引数はブループリントでは出力ピン扱いです
- `TArray` のループも `for (const AActor* Actor : Actors)`、構造体なら `for (FItem& Item : Items)` と書きます
- `TArray` の `Add` で再確保が起きると、要素への参照やポインタが無効になる点は `std::vector` と同じです

## 参考
- [Reference declaration (cppreference)](https://en.cppreference.com/w/cpp/language/reference)
- [C++ Core Guidelines F.16: 入力引数の渡し方](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#Rf-in)
- [C++ Core Guidelines F.43: ローカルの参照を返さない](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#Rf-dangle)