# C++ for Unreal Engine and Game Engine Development

## 目的
Unreal Engine でのゲーム開発に必要な C++ を基礎からおさらいし、
最終的にゲームエンジン開発に必要な C++ を身につけるための学習リポジトリです。

## 方針
- 規格は C++23
- ビルドと実行は [cuno](https://github.com/itsakeyfut/cuno) を使う
- 1ディレクトリ1テーマ。各ディレクトリに main.cpp と README.md を置く
- 各章の README は docs/template.md に従う
- raw new / delete を避け、モダン C++ の書き方を標準にする

## 第1部 Unreal Engine に必要な C++

| # | ディレクトリ | 内容 |
|---|---|---|
| 01 | 01_types | 基本型、変数、auto |
| 02 | 02_control_flow | if、switch、for、範囲for |
| 03 | 03_functions | 関数、オーバーロード、デフォルト引数 |
| 04 | 04_pointer | ポインタ、nullptr |
| 05 | 05_reference | 参照、const 参照 |
| 06 | 06_const | const、constexpr |
| 07 | 07_array_string | 配列、std::array、std::string |
| 08 | 08_class | クラス、メンバ、アクセス指定子 |
| 09 | 09_constructor | コンストラクタ、初期化子リスト、explicit |
| 10 | 10_destructor | デストラクタ、オブジェクトの寿命 |
| 11 | 11_copy | コピーコンストラクタ、コピー代入、rule of three |
| 12 | 12_inheritance | 継承、アクセス制御 |
| 13 | 13_virtual | virtual、override、final、純粋仮想 |
| 14 | 14_polymorphism | 動的ポリモーフィズム、vtable、仮想デストラクタ |
| 15 | 15_raii | RAII とリソース管理 |
| 16 | 16_unique_ptr | unique_ptr、所有権 |
| 17 | 17_shared_ptr | shared_ptr、weak_ptr、循環参照 |
| 18 | 18_value_category | lvalue、rvalue、右辺値参照 |
| 19 | 19_move | ムーブコンストラクタ、std::move、rule of five |
| 20 | 20_function_template | 関数テンプレート |
| 21 | 21_class_template | クラステンプレート、特殊化 |
| 22 | 22_vector | std::vector、容量と再確保 |
| 23 | 23_map | std::map、std::unordered_map |
| 24 | 24_iterator | イテレータ、algorithm |
| 25 | 25_lambda | ラムダ、キャプチャ |
| 26 | 26_function | std::function、関数オブジェクト |
| 27 | 27_enum | enum class |
| 28 | 28_preprocessor | マクロ、ヘッダ分割 |
| 29 | 29_concepts | concepts |
| 30 | 30_optional | std::optional (Rust の Option) |
| 31 | 31_expected | std::expected (Rust の Result) |
| 32 | 32_span | std::span |

## 第2部 ゲームエンジン開発に必要な C++

| # | ディレクトリ | 内容 |
|---|---|---|
| 33 | 33_type_deduction | decltype、decltype(auto)、テンプレートの型推論 |
| 34 | 34_attributes | [[nodiscard]]、[[maybe_unused]]、[[likely]] |
| 35 | 35_string_view | string_view と文字列のコピー回避 |
| 36 | 36_format_print | std::format、std::print |
| 37 | 37_variant | variant、visit、any |
| 38 | 38_ranges | ranges、views |
| 39 | 39_constexpr_advanced | consteval、constexpr 関数、if consteval |
| 40 | 40_variadic_template | 可変長テンプレート、fold 式 |
| 41 | 41_type_traits | type_traits、SFINAE と concepts の比較 |
| 42 | 42_crtp | CRTP と静的ポリモーフィズム |
| 43 | 43_operator_overload | 演算子オーバーロード、<=> |
| 44 | 44_memory_layout | アライメント、alignas、パディング |
| 45 | 45_allocator | placement new、自作アロケータ |
| 46 | 46_cache | キャッシュ効率、AoS と SoA |
| 47 | 47_ecs | データ指向設計と簡易 ECS |
| 48 | 48_simd | SIMD の基礎 |
| 49 | 49_thread | thread、jthread、mutex、atomic |
| 50 | 50_job_system | タスク分割とジョブシステム |
| 51 | 51_undefined_behavior | 未定義動作、sanitizer |
| 52 | 52_error_design | 例外なし設計と expected の実践 |
| 53 | 53_modules | C++20 modules |
