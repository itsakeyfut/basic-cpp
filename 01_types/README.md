# 01_types: 基本型、変数、auto

## ポイント
- 普通の整数は `int`。ビット幅が意味を持つときだけ `std::int32_t` などの固定幅整数
- 初期化は `{}` を基本にする
- `auto` は型が右辺から明らかなときに使う
- 個数やインデックスは `std::size_t`、ただし引き算するなら符号付きを使う
- 浮動小数点は `double` が基本。`==` で比較しない

## 前提
- なし

## 使うヘッダ
| ヘッダ | 何のために include するか | この章で使うもの |
|---|---|---|
| `<print>` | 書式付きで標準出力に表示する (C++23) | `std::print`、`std::println` |
| `<cstdint>` | ビット幅が決まった整数型を使う | `std::int32_t`、`std::uint8_t`、`std::int64_t` |
| `<limits>` | 型の最大値・最小値などの性質を調べる | `std::numeric_limits` |

## 解説
### 1. 基本型とサイズ
```cpp
std::println("int    : {} byte", sizeof(int));
```
C++ が保証するのは最小サイズだけです。`int` は 2 byte 以上、`long` は 4 byte 以上で、実際のサイズは環境で変わります。主要な PC 環境では `int` は 4 byte です。

**推奨**: `long` は Windows と Linux でサイズが違うので使わない。64bit が欲しいなら `std::int64_t` を使う。

### 2. int と固定幅整数の使い分け
```cpp
int count = 10;          // 普通の計算
std::int32_t hp = 100;   // サイズが仕様の一部
std::uint8_t level = 5;
```
| 用途 | 使う型 |
|---|---|
| ループ変数、普通の計算 | `int` |
| ファイル形式、通信、構造体のメモリ配置など、ビット幅が決まっている | `std::int32_t`、`std::uint8_t` など |
| 64bit が必要な大きな値 | `std::int64_t` |
| 個数、配列のサイズ、`sizeof` の結果 | `std::size_t` |
| ビット演算、フラグ | 符号なし固定幅 (`std::uint32_t` など) |

**推奨**: 迷ったら `int`。CPU が最も扱いやすい型で、標準ライブラリとも組み合わせやすいです。「この値は必ず 32bit でなければならない」理由があるときだけ固定幅を使います。

符号なしは「負にならないから」という理由では選びません。`a - b` が負になると巨大な値に化けるためです。符号なしを使うのはビット演算と、`std::size_t` を返す標準ライブラリとのやり取りに限ります。

### 3. 初期化: `{}` と `=` の使い分け
```cpp
int a{42};
int b = 42;
// int c{3.14};  // エラー: 縮小変換
int d = 3.14;    // 3 になる
```
`int a{42}` と `int b = 42` は結果が同じです。違いは型が合わないときで、`{}` は情報が欠ける変換をコンパイルエラーにし、`=` は黙って切り捨てます。

**推奨**: `{}` を基本にする。バグをコンパイル時に見つけられます。ただし `auto` と組み合わせるときは `auto x = 42;` と `=` を使います。`std::vector<int> v{10}` は「10 を 1 個」の意味になるので、「要素 10 個」が欲しいときは `v(10)` と丸括弧を使います。この違いは 22_vector で扱います。

### 4. auto
```cpp
auto speed = 600.0f; // float
auto name  = "Hero"; // const char*
```
型は初期化式から決まります。`600.0` なら `double`、`600.0f` なら `float` です。

**推奨**: 右辺を見れば型がわかるとき (`auto p = std::make_unique<Enemy>();`) や、型名が長いとき (イテレータなど) に使う。`auto x = GetValue();` のように型が読み取れない場合や、`int` か `std::int64_t` かが重要な場合は型を明記します。

### 5. 範囲とオーバーフロー
```cpp
std::uint8_t u = 255;
++u; // 0
```
符号なし整数は最大値を超えると 0 に戻ります (定義された動作)。符号付き整数のオーバーフローは未定義動作で、最適化によって予想外の結果になります。

**推奨**: 値の上限が `int` を超えうるなら最初から `std::int64_t` にする。上限を確認したいときは `std::numeric_limits<T>::max()` を使う。

### 6. 浮動小数点の誤差
```cpp
0.1 + 0.2 == 0.3 // false
```
`0.1` は 2 進数で正確に表せないため誤差が出ます。

**推奨**: 普通の計算は `double`。`float` はメモリ量や GPU とのやり取りが重要な場面 (頂点データなど) で使います。比較は `std::abs(a - b) < epsilon` のように許容誤差で行います。

## ハマりどころ
- `auto x = 1 / 2;` は整数同士の割り算なので `0`。`1.0 / 2` にする
- `std::uint8_t` は `unsigned char` の別名なので、`std::cout` では文字として出力される。`std::println` なら数値で出る
- `-1 < 0u` は false。符号付きと符号なしを比べると符号付きが変換される。`-Wall -Wextra` で警告が出るので無視しない
- `for (std::size_t i = v.size() - 1; i >= 0; --i)` は無限ループ。`i >= 0` が常に true になる

## Unreal Engine ではこう使う
- UE では素の `int` ではなく `int32` を使うのが規約。`int32`、`uint8`、`int64` が標準
- Blueprint に公開する整数は `int32` か `int64`。`uint8` は主に `enum` に使う
- `TArray::Num()` は `int32` を返すので、UE では配列のサイズも `int32` で扱う (標準ライブラリの `size_t` と違う点に注意)
- UE5 のワールド座標 (`FVector`) は `double`。ゲームロジックの値は `float` が多い
- 浮動小数点の比較は `FMath::IsNearlyEqual`、`FVector::Equals` を使う
- 文字列リテラルは `TEXT("Hero")` で書き、`FString` に入れる

## 参考
- https://en.cppreference.com/w/cpp/language/types
- https://en.cppreference.com/w/cpp/types/integer
- https://en.cppreference.com/w/cpp/language/auto
- https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#es106-dont-try-to-avoid-negative-values-by-using-unsigned
- https://dev.epicgames.com/documentation/en-us/unreal-engine/epic-cplusplus-coding-standard-for-unreal-engine