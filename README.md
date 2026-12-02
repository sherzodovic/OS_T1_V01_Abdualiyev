# OS_T1_V01_Abdualiyev

Operatsion tizimlar fani, 1-topshiriq, **1-variant**.

Muhit: Linux / WSL2, GCC.

## Tarkibi

| Papka / fayl | Mazmuni |
| --- | --- |
| `A_qism/` | `hello.c`, `hello.i`, `hello.s`, `hello.o` va bajariluvchi `hello` fayli |
| `task1/main.c` | 1-topshiriq, B qism: raqamlar yig'indisi, soni, teskari son + `raqamlar()` (pointerlar) |
| `task2/main.c` | 2-topshiriq: dinamik massivni pointer arifmetikasi bilan teskarilash |
| `task2/valgrind.txt` | `valgrind --leak-check=full ./main` natijasi |

## 1-topshiriq, A qism (4 bosqich)

```bash
cd A_qism
gcc -E hello.c -o hello.i     # 1. preprosessor
gcc -S hello.i -o hello.s     # 2. assembler matni
gcc -c hello.s -o hello.o     # 3. ob'ekt fayl
gcc hello.o -o hello          # 4. linking
./hello
```

## 1-topshiriq, B qism

```bash
cd task1
gcc -Wall -Wextra -o main main.c
./main
```

Dastur bitta butun son so'raydi. Masalan: `12345`, `-907`, `1999999999`.
Noto'g'ri kiritish (harf, int chegarasidan katta son, ortiqcha belgilar) xabar bilan rad etiladi.

## 2-topshiriq

```bash
cd task2
gcc -Wall -Wextra -g -o main main.c
./main
valgrind --leak-check=full ./main
```

Dastur massiv o'lchamini (1..1000000), so'ng elementlarni so'raydi va massivni teskari tartibda chiqaradi.
