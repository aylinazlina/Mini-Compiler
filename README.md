# 🧠 MiniPy Compiler — A Python-like Mini Compiler using Lex & YACC

> **Author:** Azlina Arabi Hossain Aylin  
> **Platform:** Bodhi Linux (VirtualBox)  
> **Languages & Tools:** C, Lex (Flex), YACC (Bison), GCC, Makefile

---

## 🚀 Introduction

**MiniPy** is a simplified **compiler for a subset of the Python language**, built entirely from scratch using **Lex** and **YACC**.  
It takes a small Python-style program as input (variables, expressions, loops, conditionals, and print statements) and produces a **pseudo-assembly code** as output.

The purpose of this project is to **demonstrate the core phases of compiler construction** — from lexical and syntax analysis to code generation — in an **educational and readable** way.

---

## ⚙️ Features

✅ Lexical Analysis using **Flex**  
✅ Syntax Parsing using **Bison**  
✅ Abstract Syntax Tree (AST) construction  
✅ Symbol Table management  
✅ Pseudo-assembly code generation  
✅ Supports:

- Variable assignments
- Arithmetic operations `+ - * / %`
- Relational operators `< > <= >= == !=`
- Control structures: `if`, `else`, `while`
- Print statements

---

## 🧩 Example Input (MiniPy code)

```python
a = 5;
b = 3;
c = a + b;
print(c);
```


## 🚀 Example Output (MiniPy code)
```

;; ---- MiniPy Pseudo Assembly ----
LOAD_CONST 5
STORE a
LOAD_CONST 3
STORE b
LOAD a
PUSH
LOAD b
POP R1
ADD R1
STORE c
LOAD c
PRINT
HALT

```


## ✅  Build and Run
```
make clean
make
./mini tests/test_if.mpy

output => 
gcc out.s -o out -no-pie
./out

assembly code output => 
cat out.s

```



