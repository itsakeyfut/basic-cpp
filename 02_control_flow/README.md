# 02_control_flow: if、switch、for、範囲for

## ポイント
- 条件で使う変数は初期化付き if でスコープを絞る
- 列挙値での分岐は switch。`default` を書かずに全ケースを書くと、ケース漏れを警告で気づける
- コンテナを全部回すなら範囲 for が基本。要素は `const auto&` で受ける
- インデックスが必要なら `std::size_t`。逆順や引き算は `std::ssize()` で符号付きにする
- 回数が決まっていないループは while、最低1回実行したいなら do-while

## 前提
- 01_types

## 使うヘッダ
| ヘッダ | 何のために include するか | この章で使うもの |
|---|---|---|
| `<print>` | 書式付きで標準出力に表示する | `std::println` |
| `<array>` | 固定長配列を使う | `std::array` |
| `<string>` | 文字列を使う | `std::string` |
| `<cstddef>` | サイズを表す型を使う | `std::size_t` |
| `<iterator>` | コンテナのサイズを符号付きで取る | `std::ssize` |

`if`、`switch`、`for`、`while`、`enum class` は言語の機能なので include は不要です。

## 解説
### 1. if / else if / else
```cpp
if (hp <= 0) { ... } else if (hp < 50) { ... } else { ... }
```
上から順に評価され、最初に true になった節だけが実行されます。

**推奨**: 本体が1行でも `{}` を必ず書く。後から行を足したときに、if の外に出てしまう事故を防げます。

### 2. 初期化付き if
```cpp
if (auto total = damages[0] + damages[1]; total > 10) { ... }
```
`;` の前で宣言した変数は if と else の中だけで有効です。

**推奨**: 判定のためだけに使う変数はこの形で書く。外のスコープを汚さず、誤って後で使うこともなくなります。`switch` でも同じ書き方ができます。

### 3. switch
```cpp
switch (state) {
    case State::Run: std::println("run"); break;
}
```
整数や列挙型の値で分岐します。`break` を書かないと次の `case` に処理が流れ落ちます (フォールスルー)。

**推奨**: `enum class` を switch するときは `default` を書かず、全ての値を `case` に書く。新しい値を追加したときに `-Wall` が「ケースが足りない」と警告してくれます。文字列や範囲での分岐は switch ではできないので if を使います。

### 4. 範囲 for
```cpp
for (int d : damages) { ... }
for (const auto& name : names) { ... }
```
コンテナの全要素を先頭から順に取り出します。インデックスの範囲ミスが起きません。

**推奨**: 全要素を回すときは範囲 for を第一に選ぶ。要素の受け方は次のように使い分けます。

| 受け方 | 使う場面 |
|---|---|
| `const auto&` | 読むだけ。基本はこれ |
| `auto&` | 要素を書き換える |
| `auto` | `int` などの小さな型を読むだけ、またはコピーが欲しい |

`std::string` を `auto` で受けると毎回コピーが発生します。

### 5. インデックス付き for と std::size_t
```cpp
for (std::size_t i = 0; i < damages.size(); ++i) { ... }
```
`std::size_t` は `sizeof` の結果やコンテナの `size()` が返す符号なし整数です。64bit 環境では 8 byte です。

**推奨**: インデックスそのものが必要なとき (隣の要素と比べる、2つの配列を同時に回すなど) だけこの形を使い、ループ変数は `std::size_t` にする。`int` にすると `size()` との比較で符号の警告が出ます。

### 5-1. ループ変数の初期化は `{}` か `=` か
```cpp
for (std::size_t i = 0; i < damages.size(); ++i) { ... }
for (std::size_t i{0}; i < damages.size(); ++i) { ... }
```
どちらも結果は同じです。違いは 01_types と同じで、`{}` は縮小変換をエラーにします。ただ `0` は `std::size_t` に安全に変換できるので、ここでは差が出ません。

**推奨**: 変数宣言は `{}` を基本にしているので、ループ変数も `i{0}` に揃えてよい。ただし `i = 0` は C++ のどのコードでも見かける慣用句なので、読めるようにはしておく。どちらかにプロジェクト内で統一することが大事です。

### 5-2. 前置 `++i` と後置 `i++`
```cpp
int b = a++; // 古い値を返してから増やす
int c = ++a; // 増やしてから新しい値を返す
```
単独の文として書くなら、どちらも「1 増やす」だけで結果は同じです。違いは式の値として使ったときに出ます。

後置は「増やす前の値」を返すために、内部で古い値のコピーを作ります。`int` ではコンパイラが最適化するので差は出ませんが、イテレータや自作クラスではコピーのコストが残ることがあります。

for 文の3つ目の式も値を使わないので、`++i` と `i++` で動作は同じです。習慣として `++i` に揃えます。

**推奨**: 値を使わないなら前置 `++i` を使う。どの型でも無駄がないからです。`b = a++` のように式の中で増減させる書き方は読み間違えやすいので、増減は独立した行に書きます。

### 5-3. サイズの取り方: `.size()`、`std::size()`、`.length()`
| 書き方 | 使える対象 | 戻り値 |
|---|---|---|
| `v.size()` | 標準コンテナ (`std::array`、`std::vector`、`std::string` など) | `std::size_t` |
| `std::size(x)` | 標準コンテナと生配列 `int raw[3]` の両方 | `std::size_t` |
| `std::ssize(x)` | 同上 | 符号付き整数 |
| `s.length()` | `std::string` だけ | `size()` と完全に同じ |

C++ には `.len()` はありません。Rust の `len()` に当たるのは `.size()` です。生配列にはメンバ関数がないので `raw.size()` は書けず、`std::size(raw)` を使います。古いコードの `sizeof(raw) / sizeof(raw[0])` も同じ意味ですが、ポインタに渡した後だと間違った値になるので使いません。

**推奨**: 標準コンテナは `.size()`。生配列や、テンプレートでどちらが来るかわからないときは `std::size()`。引き算するなら `std::ssize()`。文字列も `.size()` に統一し、`.length()` は「同じもの」と覚えておけば十分です。

### 6. 符号なしの落とし穴と std::ssize
```cpp
std::size_t zero = 0;
zero - 1; // 18446744073709551615
for (auto i = std::ssize(damages) - 1; i >= 0; --i) { ... }
```
符号なし整数で 0 から 1 を引くと最大値に戻ります。そのため `std::size_t` で逆順ループを書くと `i >= 0` が常に true になり、無限ループします。

**推奨**: 逆順ループやインデックスの引き算をするときは、`std::ssize()` (C++20) で符号付きのサイズを取ってから計算する。

### 7. break と continue
```cpp
if (d == 0) continue;
if (d >= 30) break;
```
`continue` は残りを飛ばして次の周回へ、`break` はループ自体を抜けます。

**推奨**: 例外的なケースを先に `continue` で弾くと、ループ本体のネストが浅くなり読みやすくなります。二重ループを一気に抜けたいときは、ループを関数に切り出して `return` します。

### 8. while と do-while
```cpp
while (enemies > 0) { ... }
do { ... } while (retry < 2);
```
`while` は条件を先に評価し、`do-while` は本体を1回実行してから評価します。

**推奨**: 回数が決まっているなら for、条件が満たされるまで続けるなら while。do-while は「最低1回は必ず実行する」ときだけに使います。

## ハマりどころ
- `if (hp = 0)` は比較ではなく代入で、常に false になる。`-Wall` の警告を無視しない
- switch の `break` 忘れで次の case まで実行される。意図的なときは `[[fallthrough]];` を書く (34_attributes で扱う)
- `for (auto name : names)` は毎回コピーが発生する。`const auto&` で受ける
- 範囲 for の中でコンテナに要素を追加・削除すると未定義動作になる
- `for (std::size_t i = v.size() - 1; i >= 0; --i)` は無限ループ。`std::ssize()` を使う
- 生配列を関数に渡すとポインタになり、`sizeof` でもサイズが取れなくなる。配列は `std::array` か `std::span` (32_span) で渡す

## Unreal Engine ではこう使う
- `TArray` も範囲 for で回せる。`for (const AActor* Actor : Actors)` のように書く
- UE のインデックスは `int32`。`TArray::Num()` が `int32` を返すので、`std::size_t` ではなく `int32` でループする
- 逆順ループは `for (int32 i = Arr.Num() - 1; i >= 0; --i)`。`int32` は符号付きなので無限ループにならない。要素を削除しながら回すときの定番の書き方
- 範囲 for の中で `TArray` に追加・削除すると UE はアサーションで止める。削除は逆順ループか `RemoveAll` を使う
- `UENUM` の switch も全ケースを書くのが UE の慣習
- UE のコンテナは `Num()`、`FString` は `Len()` でサイズを取る。どちらも `int32` を返す

## 参考
- https://en.cppreference.com/w/cpp/language/if
- https://en.cppreference.com/w/cpp/language/switch
- https://en.cppreference.com/w/cpp/language/range-for
- https://en.cppreference.com/w/cpp/iterator/size
- https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#es71-prefer-a-range-for-statement-to-a-for-statement-when-there-is-a-choice