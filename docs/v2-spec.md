# V2 二代编译器实验规格

## 环境

- 实现语言：C++14
- 编译环境：g++-11, cmake
- 测试环境：Ubuntu 22.04, gcc-11
- 可执行文件名：`Compilerlab4`
- gcc 汇编编译选项：`-m32 -no-pie`

## 文法

### 关键字

`int`, `return`, `main`, `void`, `if`, `else`, `while`, `continue`, `break`

### 标识符

符合 C89 标准：`[A-Za-z_][0-9A-Za-z_]*`

### 常量

十进制整型，如 `1`、`223`、`10`

### 运算符

- 赋值：`=`
- 一元运算符：`-` `!` `~`
- 二元运算符：`+` `-` `*` `/` `%` `<` `<=` `>` `>=` `==` `!=` `&` `|` `^` `&&` `||`
- 操作符优先级与 C89 相同
- 比较和逻辑运算符结果为 1（真）或 0（假）
- 短路求值可选（表达式除函数调用外无副作用，不会通过短路产生递归调用）

### 标点符号

`;` `{` `}` `(` `)`

### 语句

| 语句 | 示例 | 说明 |
|------|------|------|
| 变量声明 | `int a, b=111, c=1+3;` | 多变量，可有初始化表达式 |
| 赋值 | `a = (d+b&1)/(e!=3^b/c&d);` | 复杂表达式 |
| return | `return a+b;` `return func(a);` | 参数可为表达式 |
| 函数调用 | `println_int(a+b);` | 参数可为表达式 |
| 条件 | `if (cond) { ... }` / `if (cond) { ... } else { ... }` | cond 为表达式，非零为真 |
| 循环 | `while (cond) { ... }` | 支持嵌套 |
| continue | `continue;` | 跳转到当前 while 循环条件 |
| break | `break;` | 跳出到当前 while 循环结束 |

if/else 的 if 分支和 else 分支内可包含 0 个或多个任意语句（不含 continue/break）。
while 循环体内可包含 0 个或多个任意语句（含 continue/break）。
条件语句和循环语句可嵌套。

### 函数定义

```
int func() { ... }
void func() { ... }
int func(int a, int b) { ... }
void func(int a, int b) { ... }
```

必须支持函数递归。

### 预置函数

`println_int(int a)` — 等价于 `printf("%d\n", a)`

## 测试用例

- 单一难度等级
- Token 之间可能无分隔，也可能有多个空格或回车
- 评分：生成的汇编编译运行后，输出是否符合预期

## 输入输出

- 输入：命令行参数指定源文件路径
- 输出：向 stdout 输出 x86 汇编代码

## 示例

### 输入

```c
int main() {
    int i = 0;
    while (i < 5) {
        if (i % 2 == 0) {
            println_int(i);
        }
        i = i + 1;
    }
    return 0;
}
```

### 输出

```asm
.intel_syntax noprefix
.global main
.data
format_str:
    .asciz "%d\n"
.extern printf
.text
main:
    push ebp
    mov ebp, esp
    sub esp, 8
    push 0
    pop eax
    mov DWORD PTR[ebp-4], eax
.L_while_cond_1:
    mov eax, DWORD PTR[ebp-4]
    push eax
    push 5
    pop ebx
    pop eax
    cmp eax, ebx
    setl al
    movzx eax, al
    push eax
    pop eax
    cmp eax, 0
    je .L_while_end_1
    mov eax, DWORD PTR[ebp-4]
    push eax
    push 2
    pop ebx
    pop eax
    cdq
    idiv ebx
    mov eax, edx
    push eax
    push 0
    pop ebx
    pop eax
    cmp eax, ebx
    sete al
    movzx eax, al
    push eax
    pop eax
    cmp eax, 0
    je .L_if_end_1
    mov eax, DWORD PTR[ebp-4]
    push eax
    push offset format_str
    call printf
    add esp, 4
    add esp, 4
.L_if_end_1:
    mov eax, DWORD PTR[ebp-4]
    push eax
    push 1
    pop ebx
    pop eax
    add eax, ebx
    push eax
    pop eax
    mov DWORD PTR[ebp-4], eax
    jmp .L_while_cond_1
.L_while_end_1:
    push 0
    pop eax
    leave
    ret
```

### 运行结果

```
0
2
4
```

## 提交方式

所有 cmake 工程需要的文件整理为压缩包提交（不需要 build/、.git/ 等目录）。
