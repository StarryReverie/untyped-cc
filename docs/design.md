# 编译器实验设计文档

## 概述

实现一个将 C-like 语言编译为 x86 汇编的编译器，同时满足 V1 和 V2 实验要求。
V2 是 V1 的严格超集，因此直接实现 V2 编译器。

## 编译流水线

```
源码文件 → Lexer → Token流 → Parser → AST → Codegen → 汇编字符串 → stdout
```

## 文件结构与命名空间规范

### 命名空间规则

- 文件在哪个目录下，就属于哪个命名空间
- 命名空间与目录结构一一对应

| 文件路径 | 命名空间 |
|----------|----------|
| `src/lexer.h`, `src/lexer.cpp` | `lexer`（含 `Token`, `TokenType`, `tokenize()`） |
| `src/ast/*.h` | `ast`（含所有 AST 节点类） |
| `src/parser.h`, `src/parser.cpp` | `parser`（含 `Parser` 类） |
| `src/codegen/*.h`, `src/codegen/*.cpp` | `codegen`（含 `generate()`, `CodegenContext` 等） |
| `src/main.cpp` | 无命名空间（只做串联） |

### 头文件引入规则

每个模块提供一个 `mod.h` 作为唯一公开入口，外部只需 include 该入口：

```cpp
#include "lexer/mod.h"       // 得到 lexer::Token, lexer::TokenType, lexer::tokenize()
#include "ast/mod.h"         // 得到 ast::* 所有节点
#include "parser/mod.h"      // 得到 parser::Parser
#include "codegen/mod.h"     // 得到 codegen::generate(), codegen::CodegenContext
```

模块内部文件之间可以直接 include 具体头文件（如 `#include "ast/node.h"`），不强制走 `mod.h`。
`mod.h` 的 include 顺序保证从底层到高层，避免前向声明问题。

### 命名风格（与 Rust 一致）

- **类型名**（class, struct, enum, using 别名）：UpperCamelCase
  - 连续大写缩写只首字母大写：`AstNode` 而非 `ASTNode`，`AstVisitor` 而非 `ASTVisitor`
- **函数/方法**：snake_case
- **枚举值**：UpperCamelCase（与 Rust enum variant 一致）
- **变量/参数**：snake_case
- **常量**（constexpr / const）：snake_case
- **文件名**：snake_case

```cpp
// 类型
class AstNode {};
enum class TokenType { KeywordInt, Identifier, ... };
// 函数
auto tokenize(const std::string& source) -> std::vector<Token>;
// 变量
auto token_count = tokens.size();
```

### 命名空间使用风格

禁止 `using namespace xxx;`。使用显式限定：

```cpp
auto tokens = lexer::tokenize(source);
auto expr = std::make_unique<ast::BinaryExpr>(...);
parser::Parser p(tokens);
auto asm_out = codegen::generate(program);
```

如果某个类型使用频繁，允许 `using` 声明引入单个类型：

```cpp
using ast::BinaryExpr;
```

### 文件结构

```
src/
  lexer/
    mod.h                         # 模块入口（include 所有公开头文件）
    token.h                       # TokenType 枚举 + Token 结构体
    lexer.h                       # tokenize() 声明
    lexer.cpp                     # 词法分析实现

  ast/
    mod.h                         # 模块入口（include 所有节点头文件）
    node.h                        # AST 节点基类 + Visitor 接口
    primary_expr.h                # ConstExpr + IdentExpr
    binary_expr.h                 # BinaryExpr
    unary_expr.h                  # UnaryExpr
    call_expr.h                   # CallExpr（函数调用）
    var_decl_stmt.h               # VarDeclStmt（变量声明，含多变量+初始化）
    assign_stmt.h                 # AssignStmt（赋值语句）
    return_stmt.h                 # ReturnStmt
    if_stmt.h                     # IfStmt（含 else 分支）
    while_stmt.h                  # WhileStmt
    loop_control_stmt.h           # BreakStmt + ContinueStmt
    block_stmt.h                  # BlockStmt（语句块）
    expr_stmt.h                   # ExprStmt（表达式作为语句）
    func_def.h                    # FuncDef（函数定义：返回类型、名称、参数、函数体）
    program.h                     # Program（函数列表）

  parser/
    mod.h                         # 模块入口
    parser.h                      # Parser 类声明
    parser.cpp                    # 递归下降语法分析（表达式优先级 + 语句分派）

  codegen/
    mod.h                         # 模块入口
    context.h                     # CodegenContext 声明
    context.cpp                   # 变量偏移表、label 计数器、while 循环栈
    codegen.h                     # generate() 接口
    codegen.cpp                   # x86 汇编生成（函数 prologue/epilogue、表达式栈式求值、控制流）

  main.cpp                        # 读文件 → tokenize → parse → generate → 输出

tests/
  test_main.cpp                   # 测试基础设施验证
  test_lexer.cpp                  # Lexer 单元测试
  test_parser.cpp                 # Parser 单元测试
  test_codegen.cpp                # Codegen 单元测试

testcases/
  cases/                          # 测试用例源文件
  answers/                        # 预期输出

CMakeLists.txt
justfile
```

## 模块接口设计

### Token（lexer/token.h）

```cpp
namespace lexer {

enum class TokenType {
    // 关键字
    KeywordInt, KeywordVoid, KeywordReturn, KeywordIf, KeywordElse,
    KeywordWhile, KeywordBreak, KeywordContinue,
    // 标识符和常量
    Identifier, IntConst,
    // 运算符
    Assign,
    Plus, Minus, Star, Slash, Percent,
    Lt, Le, Gt, Ge, Eq, Ne,
    Amp, Pipe, Caret, And, Or,
    Bang, Tilde,
    // 标点
    Semi, Comma,
    LBrace, RBrace, LParen, RParen,
    // 结束
    Eof,
};

struct Token {
    TokenType type;
    std::string literal;
};

}  // namespace lexer
```

### Lexer（lexer/lexer.h / lexer.cpp）

```cpp
namespace lexer {

auto tokenize(const std::string& source) -> std::vector<Token>;

}  // namespace lexer
```

### AST 节点

继承体系（所有类型在 `ast` 命名空间下）：

```
AstNode
├── Expr
│   ├── ConstExpr
│   ├── IdentExpr
│   ├── BinaryExpr
│   ├── UnaryExpr
│   └── CallExpr
├── Stmt
│   ├── VarDeclStmt
│   ├── AssignStmt
│   ├── ReturnStmt
│   ├── IfStmt
│   ├── WhileStmt
│   ├── BreakStmt
│   ├── ContinueStmt
│   ├── BlockStmt
│   └── ExprStmt
├── FuncDef
└── Program
```

使用 Visitor 模式遍历 AST：

```cpp
namespace ast {

class AstVisitor {
public:
    virtual ~AstVisitor() = default;
    virtual void visit(const ConstExpr&) = 0;
    virtual void visit(const IdentExpr&) = 0;
    virtual void visit(const BinaryExpr&) = 0;
    virtual void visit(const UnaryExpr&) = 0;
    virtual void visit(const CallExpr&) = 0;
    virtual void visit(const VarDeclStmt&) = 0;
    virtual void visit(const AssignStmt&) = 0;
    virtual void visit(const ReturnStmt&) = 0;
    virtual void visit(const IfStmt&) = 0;
    virtual void visit(const WhileStmt&) = 0;
    virtual void visit(const BreakStmt&) = 0;
    virtual void visit(const ContinueStmt&) = 0;
    virtual void visit(const BlockStmt&) = 0;
    virtual void visit(const ExprStmt&) = 0;
    virtual void visit(const FuncDef&) = 0;
    virtual void visit(const Program&) = 0;
};

}  // namespace ast
```

### Parser（parser/parser.h / parser.cpp）

```cpp
namespace parser {

class Parser {
public:
    explicit Parser(const std::vector<lexer::Token>& tokens);
    auto parse() -> ast::Program;

private:
    // 表达式解析（按优先级从低到高）
    auto parse_expression() -> std::unique_ptr<ast::Expr>;
    auto parse_logical_or() -> std::unique_ptr<ast::Expr>;
    auto parse_logical_and() -> std::unique_ptr<ast::Expr>;
    auto parse_bitwise_or() -> std::unique_ptr<ast::Expr>;
    auto parse_bitwise_xor() -> std::unique_ptr<ast::Expr>;
    auto parse_bitwise_and() -> std::unique_ptr<ast::Expr>;
    auto parse_equality() -> std::unique_ptr<ast::Expr>;
    auto parse_relational() -> std::unique_ptr<ast::Expr>;
    auto parse_additive() -> std::unique_ptr<ast::Expr>;
    auto parse_multiplicative() -> std::unique_ptr<ast::Expr>;
    auto parse_unary() -> std::unique_ptr<ast::Expr>;
    auto parse_primary() -> std::unique_ptr<ast::Expr>;

    // 语句解析
    auto parse_statement() -> std::unique_ptr<ast::Stmt>;
    auto parse_var_decl() -> std::unique_ptr<ast::VarDeclStmt>;
    auto parse_if_stmt() -> std::unique_ptr<ast::IfStmt>;
    auto parse_while_stmt() -> std::unique_ptr<ast::WhileStmt>;
    auto parse_return_stmt() -> std::unique_ptr<ast::ReturnStmt>;
    auto parse_block() -> std::unique_ptr<ast::BlockStmt>;

    // 顶层
    auto parse_func_def() -> std::unique_ptr<ast::FuncDef>;

    // 辅助
    auto peek() -> const lexer::Token&;
    auto advance() -> const lexer::Token&;
    auto expect(lexer::TokenType) -> const lexer::Token&;
    auto match(lexer::TokenType) -> bool;
};

}  // namespace parser
```

### Codegen（codegen/）

```cpp
namespace codegen {

class CodegenContext {
public:
    auto alloc_variable(const std::string& name) -> int;
    auto lookup_variable(const std::string& name) -> int;
    auto next_label(const std::string& prefix) -> std::string;
    void push_while_label(const std::string& cond, const std::string& end);
    void pop_while_label();
    auto current_while_cond() -> const std::string&;
    auto current_while_end() -> const std::string&;
    void reset();
};

auto generate(const ast::Program& program) -> std::string;

}  // namespace codegen
```

Codegen 通过继承 ASTVisitor 实现，遍历 AST 节点时输出汇编指令。
表达式求值采用栈式方法：子表达式结果 push 到栈上，运算符 pop 操作数、计算、push 结果。

### Main（main.cpp）

```cpp
#include "lexer/mod.h"
#include "parser/mod.h"
#include "codegen/mod.h"

int main(int argc, char* argv[]) {
    auto source = read_file(argv[1]);
    auto tokens = lexer::tokenize(source);
    auto ast = parser::Parser(tokens).parse();
    auto assembly = codegen::generate(ast);
    std::cout << assembly;
}
```

## 表达式优先级（从低到高，与 C89 一致）

| 优先级 | 运算符 | 结合性 |
|--------|--------|--------|
| 1 (最低) | `\|\|` | 左 |
| 2 | `&&` | 左 |
| 3 | `\|` | 左 |
| 4 | `^` | 左 |
| 5 | `&` | 左 |
| 6 | `== !=` | 左 |
| 7 | `< <= > >=` | 左 |
| 8 | `+ -` | 左 |
| 9 | `* / %` | 左 |
| 10 (最高) | 一元 `- ! ~` | 右 |

## x86 汇编代码生成策略

### 栈帧布局

```
高地址
┌──────────┐
│ 返回地址  │
├──────────┤
│ 旧 ebp   │ ← ebp
├──────────┤
│ 第1个变量 │ [ebp-4]
├──────────┤
│ 第2个变量 │ [ebp-8]
├──────────┤
│ ...      │
└──────────┘ ← esp
```

### 表达式求值

每个表达式子节点将结果 push 到栈上：
1. `ConstExpr` → `mov eax, <value>; push eax`
2. `IdentExpr` → `mov eax, DWORD PTR [ebp-N]; push eax`
3. `BinaryExpr` → pop ebx, pop eax, 计算, push eax
4. `UnaryExpr` → pop eax, 计算, push eax
5. `CallExpr` → push 参数, call 函数, push eax

### println_int 实现

通过 printf 实现：
```asm
.data
format_str:
    .asciz "%d\n"
.extern printf
```

调用时：`push <value>; push offset format_str; call printf; add esp, 8`

### 控制流

- **if/else**：条件求值 → `cmp eax, 0; je .L_if_end_N` → else 分支（如有）→ `.L_if_end_N:`
- **while**：`.L_while_cond_N:` → 条件求值 → `je .L_while_end_N` → 循环体 → `jmp .L_while_cond_N` → `.L_while_end_N:`
- **break** → `jmp .L_while_end_N`（当前循环的结束 label）
- **continue** → `jmp .L_while_cond_N`（当前循环的条件 label）
- 维护 while label 栈处理嵌套

### 函数调用约定

- 调用者负责 push 参数（从右到左）
- 被调用者：`push ebp; mov ebp, esp; sub esp, <frame_size>`
- 返回值放 `eax`
- 被调用者：`leave; ret`
- 支持递归（每次 call 有独立栈帧）

## 实现顺序

1. `token.h` — 定义所有 token 类型
2. `lexer.h / lexer.cpp` — 词法分析，可用单元测试独立验证
3. `ast/*.h` — 所有 AST 节点定义
4. `parser.h / parser.cpp` — 语法分析，可测试 AST 结构
5. `codegen/context.*` — 代码生成上下文
6. `codegen/codegen.*` — 汇编代码生成
7. `main.cpp` — 串联流水线

每步完成后独立测试，不依赖后续步骤。

## V1 适配

V1 提交时只需修改 CMakeLists.txt 中的可执行文件名：

```cmake
add_executable(Compilerlab1 ...)   # V1
add_executable(Compilerlab4 ...)   # V2
```

源码完全相同，无需改动。
