# 04_pointer: ポインタ、nullptr

## ポイント
- ポインタは「アドレスを持つ変数」。`&` でアドレスを取り、`*` で指す先を読む
- null は `nullptr`。`NULL` や `0` は使わない
- ポインタは「無いかもしれない」対象に使う。必ずあるなら参照 (05_reference)
- 所有するポインタ (`new` したもの) は生ポインタで持たない。スマートポインタを使う (16_unique_ptr)
- 寿命が終わったものを指すポインタ (ダングリング) は使わない

## 前提
- 01_types、03_functions

## 使うヘッダ
| ヘッダ | 何のために include するか | この章で使うもの |
|---|---|---|
| `<print>` | 書式付きで標準出力に表示する | `std::println` |
| `<string>` | 文字列を扱う | `std::string` |
| `<array>` | 固定長配列を扱う | `std::array`、`data()` |

ポインタ、`nullptr`、`&`、`*`、`->` は言語の機能なので include は不要です。

## 解説
### 1. アドレスと間接参照
```cpp
int hp{100};
int* p{&hp};
*p = 80;     // hp が 80 になる
```
`&hp` は hp のアドレス、`int*` は「int のアドレスを持つ型」です。`*p` で指す先にアクセスします。宣言の `*` (型の一部) と式の `*` (間接参照) は別の意味です。

**推奨**: `*` は型側に寄せて `int* p` と書く。1行に複数のポインタを宣言しない (`int* a, b;` の b はポインタになりません)。

### 2. nullptr
```cpp
int* none{nullptr};
if (none == nullptr) { ... }
```
何も指していないことを表します。null を間接参照すると未定義動作です。

**推奨**: `NULL` や `0` ではなく常に `nullptr`。初期値が無いポインタも `{nullptr}` で初期化し、未初期化のまま置かない。比較は `if (p)` でも書けますが、学習中は `!= nullptr` と明示する方が読みやすいです。

### 3. 構造体へのポインタと `->`
```cpp
target->hp -= 10;   // (*target).hp と同じ
```
**推奨**: 常に `->` を使う。`(*p).x` は書かない。

### 4. const とポインタ
```cpp
const int* read_only{&max_hp};  // 指す先が const
int* const fixed{&mp};          // ポインタ自体が const
```
`*` の左の const は指す先、右の const はポインタ自体にかかります。

| 書き方 | 指す先を変更 | 付け替え |
|---|---|---|
| `int*` | できる | できる |
| `const int*` | できない | できる |
| `int* const` | できる | できない |
| `const int* const` | できない | できない |

**推奨**: 読むだけなら `const T*` を基本にする。`T* const` はめったに使いません。

### 5. 関数にポインタを渡す
```cpp
void ApplyDamage(Enemy* target, int damage) {
    if (target == nullptr) return;
    target->hp -= damage;
}
```
**推奨**: 引数の使い分けは次の通りです。
| 状況 | 引数の型 |
|---|---|
| 必ずある、変更する | `T&` (05_reference) |
| 必ずある、読むだけ | `const T&` |
| 無いこともある | `T*` (null チェック必須) |
| 所有権を渡す | `std::unique_ptr<T>` (16_unique_ptr) |

生ポインタの引数は「借りているだけ、所有しない」という意味で使います。

### 6. 配列とポインタ演算
```cpp
int* first{scores.data()};
*(first + 1);   // 20
```
`p + 1` は 1 byte ではなく「要素1つ分」先を指します。範囲外を指すと未定義動作です。

**推奨**: ポインタ演算は自分で書かない。範囲 for、`std::array` の `[]`、`std::span` (32_span) を使う。読めれば十分です。

### 7. ダングリングポインタ
```cpp
int* dangling{nullptr};
{
    int temp{42};
    dangling = &temp;
}   // temp は破棄済み
```
ポインタは指す先の寿命を延ばしません。ローカル変数のアドレスを関数から返すのも同じ問題です。

**推奨**: ポインタを持ち続けるなら、指す先の寿命が自分より長いことを確認する。分からないなら持ち続けない。

## ハマりどころ
- `int* a, b;` で b が int になる
- 初期化していないポインタは不定値で、null ではない
- `delete` したポインタはダングリングになる (raw `delete` 自体を使わないのが一番)
- `sizeof(p)` は指す先ではなくポインタ自体のサイズ (64bit 環境で 8 byte)

## Unreal Engine ではこう使う
- `UObject` 派生 (Actor、Component) は `AActor* Target` のようにポインタで扱うのが基本です。`new` ではなく `SpawnActor` や `NewObject` で作り、寿命は GC が管理します
- メンバに持つ `UObject` ポインタは UE5 では `TObjectPtr<AActor>` に `UPROPERTY()` を付けます。付けないと GC に回収されてダングリングになります
- 回収されたかもしれない対象は `IsValid(Target)` で確認します。`nullptr` チェックだけでは破棄待ちのオブジェクトを見逃します
- 所有しない弱い参照は `TWeakObjectPtr` を使います (17_shared_ptr の weak_ptr に相当)

## 参考
- [nullptr (cpprefjp)](https://cpprefjp.github.io/lang/cpp11/nullptr.html)
- [Pointer declaration (cppreference)](https://en.cppreference.com/w/cpp/language/pointer)
- [C++ Core Guidelines F.60 / R.3: 生ポインタは所有しない](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#Rr-ptr)