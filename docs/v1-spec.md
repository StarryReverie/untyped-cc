# V1 一代编译器实验规格

## 环境

- 实现语言：C++14
- 编译环境：g++-11, cmake
- 测试环境：Ubuntu 22.04, gcc-11
- 可执行文件名：`Compilerlab1`
- gcc 汇编编译选项：`-m32 -no-pie`

## 文法

### 关键字

`int`, `return`, `main`

### 标识符

符合 C89 标准：`[A-Za-z_][0-9A-Za-z_]*`

### 常量

十进制整型，如 `1`、`223`、`10`

### 运算符

- 赋值：`=`
- 二元运算符：`+` `-` `*` `/` `%` `<` `<=` `>` `>=` `==` `!=` `&` `|` `^`
- 操作符优先级与 C89 相同
- 比较运算符结果为 1（真）或 0（假）

### 标点符号

`;` `{` `}` `(` `)`

### 语句

| 语句 | 示例 | 说明 |
|------|------|------|
| 变量声明 | `int a;` | 单变量，无初始化 |
| 简单赋值 | `a = b&1;` | 表达式中只有一个二元运算符（等级一） |
| 复杂赋值 | `a = (d+b&1)/(e!=3^b/c&&d);` | 多运算符、不同优先级、嵌套括号（等级二） |
| return | `return 0;` | 参数为常数 |
| 函数调用 | `println_int(a);` | 参数为常数或变量 |

### 函数定义

只支持 main 函数：

```
int main() { ... }
int main(int argc, int argv) { ... }
```

### 预置函数

`println_int(int a)` — 等价于 `printf("%d\n", a)`

## 测试用例

- 等级一（90%）：每个表达式只含一个二元运算符，无括号
- 等级二（10%）：多运算符、不同优先级、嵌套括号
- Token 之间可能无分隔，也可能有多个空格或回车

## 输入输出

- 输入：命令行参数指定源文件路径
- 输出：向 stdout 输出 x86 汇编代码
- 评分：生成的汇编编译运行后，输出是否符合预期

## 示例

### 输入

```c
int main() {
    int a;
    int b;
    int c;
    a = 1;
    println_int(a);
    b = 2;
    println_int(b);
    c = 114514;
    println_int(c);
    return 0;
}
```

### 输出

```asm
.intel_syntax noprefix
.global main
.extern printf
.data
format_str:
    .asciz "%d\n"
.text
main:
    push ebp
    mov ebp, esp
    sub esp, 0x100
    mov eax, 1
    mov DWORD PTR [ebp-4], eax
    push DWORD PTR [ebp-4]
    push offset format_str
    call printf
    add esp, 8
    mov eax, 2
    mov DWORD PTR [ebp-8], eax
    push DWORD PTR [ebp-8]
    push offset format_str
    call printf
    add esp, 8
    mov eax, 114514
    mov DWORD PTR [ebp-12], eax
    push DWORD PTR [ebp-12]
    push offset format_str
    call printf
    add esp, 8
    mov eax, 0
    leave
    ret
```

### 运行结果

```
1
2
114514
```

## 提交方式

希冀平台 GitLab 仓库链接，格式：`https://gitlab.eduxiji.net/myuser/myproj.git --branch=mybranchname`
仓库须设为 private。
