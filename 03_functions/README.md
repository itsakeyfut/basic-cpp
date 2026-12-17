# 03_functions: 関数、オーバーロード、デフォルト引数

## ポイント
- 関数は使う前に宣言が必要。定義が後ろにあるなら宣言だけ先に書く
- 引数は小さな型 (`int`、`double`、`bool`) は値渡し、大きな型 (`std::string` など) は `const` 参照
- 同じ名前で引数違いの関数を作れる (オーバーロード)。ただし意味が同じものだけに使う
- デフォルト引数は末尾から。多くなったら構造体にまとめる
- 戻り値の型は明記が基本。`auto` は短い関数や型名が長いときに使う

## 前提
- 01_types、02_control_flow

## 使うヘッダ
| ヘッダ | 何のために include するか | この章で使うもの |
|---|---|---|
| `<print>` | 書式付きで標準出力に表示する | `std::println` |
| `<string>` | 文字列を使う | `std::string` |
| `<cstddef>` | サイズを表す型を使う | `std::size_t` |

関数の宣言、定義、`return`、`static_cast` は言語の機能なので include は不要です。

## 解説
### 1. 宣言と定義
```cpp
int Add(int a, int b);            // 宣言: 名前と型だけ
int Add(int a, int b) { ... }     // 定義: 中身
```
C++ は上から順に読まれるので、呼び出す時点で関数の宣言が見えている必要があります。宣言だけ先に書けば、定義は後ろや別ファイルに置けます。

**推奨**: 1ファイルの小さなプログラムでは、使う関数を `main` より上に定義すれば宣言は不要。複数ファイルに分けるときは、宣言をヘッダ (`.h`)、定義を `.cpp` に書きます (28_preprocessor で扱う)。

### 2. 戻り値なし
```cpp
void PrintHp(int hp) { ... }
```
値を返さない関数は `void` にします。途中で抜けたいときは `return;` と書けます。

**推奨**: 戻り値のある関数で `return` を書き忘れると未定義動作になる。`-Wall` の警告 (`control reaches end of non-void function`) は必ず直します。

### 3. オーバーロード
```cpp
int Damage(int base);
int Damage(int base, double multiplier);
```
引数の数や型が違えば、同じ名前の関数を複数定義できます。呼び出し時の引数から、コンパイラが合うものを選びます。戻り値の型だけが違うオーバーロードはできません。

**推奨**: 「同じことを別の入力で行う」ときだけ使う。`Log(int)` と `Log(string)` は良い例です。処理の意味が違うなら `DamageNormal` と `DamageCritical` のように名前を分けます。`int` と `double` のように暗黙変換できる型同士のオーバーロードは、どちらが呼ばれるか迷いやすいので避けます。

### 4. デフォルト引数
```cpp
void Spawn(const std::string& name, int level = 1, bool boss = false);
Spawn("Slime");          // level=1, boss=false
Spawn("Goblin", 5);      // boss=false
```
省略された引数に既定値が使われます。既定値を持つ引数は末尾にまとめる必要があります。

**推奨**: デフォルト引数は1〜2個まで。`Spawn("Dragon", 50, true)` の `true` は呼び出し側で意味が読めません。引数が増えたら設定用の構造体にまとめるか、`bool` を `enum class` に置き換えます。宣言と定義を分けるときは、既定値は宣言にだけ書きます。

### 5. 引数の渡し方
```cpp
int Square(int x);                            // 値渡し: コピー
std::size_t NameLength(const std::string& n); // const 参照: コピーしない、変更しない
```
値渡しは引数のコピーを受け取ります。`std::string` のような大きな型をコピーすると、メモリ確保が起きて遅くなります。`const std::string&` で受けると、元の値を変更しない約束で、コピーせずに直接読めます。

**推奨**:
| 引数の型 | 渡し方 |
|---|---|
| `int`、`double`、`bool`、`enum` など小さな型 | 値渡し `int x` |
| `std::string`、`std::vector` など大きな型を読むだけ | `const T&` |
| 呼び出し元の値を書き換えたい | `T&` (05_reference で扱う) |

参照そのものの詳しい仕組みは 05_reference で扱います。

### 6. auto 戻り値と早期 return
```cpp
auto Clamp(int value, int lo, int hi) {
    if (value < lo) return lo;
    ...
}
```
`auto` を戻り値に書くと、`return` の式から型が推論されます。全ての `return` が同じ型でないとエラーになります。条件を満たさない場合に先に `return` する書き方を早期 return と言います。

**推奨**: 戻り値の型は明記を基本にする。関数の型は「使う人への約束」なので、宣言を見ただけでわかる方がよいです。`auto` はラムダや、テンプレートで型名が長いときに使います。早期 return は積極的に使い、ネストを浅くします。

### 7. 再帰
```cpp
int Factorial(int n) {
    if (n <= 1) return 1;
    return n * Factorial(n - 1);
}
```
関数が自分自身を呼ぶことを再帰と言います。必ず終了条件を先に書きます。

**推奨**: 木構造の探索 (シーンツリーや AI のビヘイビアツリー) など、構造自体が再帰的なときに使う。単純な繰り返しはループで書きます。再帰が深すぎるとスタックオーバーフローでクラッシュします。

## ハマりどころ
- 定義より前で呼ぶと `use of undeclared identifier` になる。宣言を先に書く
- `return` 書き忘れは未定義動作。警告を無視しない
- `Damage(10, 1)` は `1` が `int` なので、`double` への変換を経て2つ目が呼ばれる。オーバーロードと暗黙変換の組み合わせは読みにくい
- `void f(std::string s)` と書くと呼ぶたびにコピーされる。読むだけなら `const std::string&`
- デフォルト引数を宣言と定義の両方に書くとコンパイルエラー

## Unreal Engine ではこう使う
- UE の関数名は PascalCase (`TakeDamage`、`GetHealth`)。この教材もそれに合わせている
- 大きな型の引数は `const FString&`、`const TArray<int32>&` のように const 参照で受けるのが UE の規約
- Blueprint から呼べる関数は `UFUNCTION(BlueprintCallable)` を付ける。UFUNCTION はオーバーロードできないので、名前を分ける必要がある
- 戻り値で失敗を表すときは `bool` を返し、結果を参照引数 `int32& OutValue` で返す書き方が UE でよく使われる (Out プレフィックスが慣習)。モダン C++ では 30_optional の方法を使う
- `bool` 引数が増える問題は UE でも同じ。`UENUM` や設定用の `USTRUCT` にまとめる

## 参考
- https://en.cppreference.com/w/cpp/language/functions
- https://en.cppreference.com/w/cpp/language/overload_resolution
- https://en.cppreference.com/w/cpp/language/default_arguments
- https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#f16-for-in-parameters-pass-cheaply-copied-types-by-value-and-others-by-reference-to-const
- https://dev.epicgames.com/documentation/en-us/unreal-engine/epic-cplusplus-coding-standard-for-unreal-engine