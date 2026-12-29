# Cacto Lang

The cacto language compiler.

---

## Table of Contents

- [What's Cacto and why Cacto](#what-is-cacto)
- [Cacto code](#how-does-cacto-aims-to-look-like)


## What is Cacto?

The Cacto Language is a unstable in-progress language that aims to be simple and expressive. It exists to remove C code boilerplate code by adding easier loops and memory handling while still having good performance.

Cacto compiler (```cactoc``` or simply ```cacto```) compile cacto code (```.cacto```) to C11 code and call ```gcc```, the GNU C Compiler to compile the compiled cacto code to generate an executable program.

Currently there's no other Cacto Compiler. In a distant future, ```cactoc``` could use LLVM tools through ```clang```.

## How does Cacto aims to look like

```
@import { myfunc, mytype } from "mylib.cacto"

@unaligned
type Player { str name, int age };
type Admin { str name, str passwd };

collection User { Player, Admin };

User user = Player("Jonathan", 21);

for letter in user.name {
    print(letter);
    print(" ");
}

match user {
    Player { print("Welcome back, player!"); }
    Admin { validPasswd(user.passwd); }
}

```