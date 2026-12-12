<h1 align="center">🔀 push_swap</h1>

<p align="center">
  <img src="https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white">
  <img src="https://img.shields.io/badge/Sorting-algorithm-orange?style=for-the-badge">
  <img src="https://img.shields.io/badge/Linked_lists-blue?style=for-the-badge">
  <img src="https://img.shields.io/badge/42_mark-100%2F100-success?style=for-the-badge">
</p>

<p align="center">
Sort a list of integers using <b>two stacks</b> and a tiny set of operations — and print the shortest sequence of operations you can find.
</p>

---

## 📑 Table of contents

- [Overview](#-overview)
- [The operations](#-the-operations)
- [Input parsing](#-input-parsing)
- [The algorithm](#-the-algorithm)
  - [Small inputs (2–5)](#small-inputs-25)
  - [Large inputs: chunk sort](#large-inputs-chunk-sort)
- [Worked example](#-worked-example)
- [Project structure](#-project-structure)
- [Getting started](#-getting-started)
- [What I learned](#-what-i-learned)

---

## 🔎 Overview

| | |
|:--|:--|
| Input | Integers as arguments: `./push_swap 3 2 5 1 4` or `./push_swap "3 2 5 1 4"` |
| Output | One operation per line on stdout, sorting stack **A** in ascending order |
| Errors | `Error` on stderr for invalid input |
| Already sorted | Prints nothing |
| Data structure | Singly linked list `t_stack { value, index, next }` |

---

## 🛠️ The operations

| Op | Effect |
|:--:|:--|
| `sa` | Swap the first two elements of A |
| `pa` | Take the top of B and put it on A |
| `pb` | Take the top of A and put it on B |
| `ra` / `rb` | Rotate A / B up: the first element becomes the last |
| `rra` / `rrb` | Reverse-rotate A / B: the last element becomes the first |

Each operation is a small function in `tools/` that updates the list and prints its name.

---

## 🧹 Input parsing

`parse/` turns the arguments into stack A:

1. Each argument can hold several numbers separated by spaces (`ft_split`).
2. Each number may start with `+` or `-`, then digits only.
3. `ft_atoi` reports an error on `int` overflow.
4. Duplicates are rejected (`valid_stack`).

Any problem → `Error\n` on stderr, memory freed, exit.

```bash
./push_swap 1 2 a        # Error
./push_swap 1 2 2        # Error  (duplicate)
./push_swap 2147483648   # Error  (overflow)
```

---

## 🧠 The algorithm

`sort_stack` picks a strategy from the size:

| Size | Strategy |
|:--:|:--|
| already sorted | nothing |
| 2 | `sa` |
| 3 | `sort_three`: at most 2 moves |
| 4–5 | push the smallest numbers to B, sort 3, push back |
| 6+ | chunk sort |

### Small inputs (2–5)

- **3 numbers** — if the biggest is on top: `ra`; if it's in the middle: `rra`; then `sa` if the first two are still in the wrong order.
- **4–5 numbers** — move the smallest to the top (with `ra` or `rra`, whichever is shorter), `pb` it, repeat until 3 are left, `sort_three`, then `pa` everything back.

### Large inputs: chunk sort

**1. Indexing** — every value is replaced by its rank (`index_stack`), so the numbers become `0 … n-1`. The algorithm only looks at ranks.

**2. Push to B in chunks** (`push_chunks`) — a counter `i` starts at 0 and the chunk size is **16** (≤ 100 numbers) or **33** (> 100):

```
while A is not empty:
    if   top.index <= i              → pb          i++   (small: stays on top of B)
    elif top.index <= i + chunk      → pb, rb      i++   (bigger: goes to the bottom of B)
    else                             → ra                (not yet, look at the next one)
```

This leaves B roughly sorted in a "mountain" shape, with the largest ranks reachable quickly from the top or the bottom.

**3. Push back to A** (`push_back`) — repeat until B is empty:

- find the position of the **largest** index in B,
- bring it to the top with `rb` if it's in the upper half, `rrb` otherwise (the shortest way),
- `pa`.

A is rebuilt from the largest to the smallest, so it ends sorted.

---

## 🔍 Worked example

```bash
$ ./push_swap 2 1 3 6 5 8
```

1. Size 6 → chunk sort. Ranks: `2→1, 1→0, 3→2, 6→4, 5→3, 8→5`.
2. Numbers go to B in chunk order; bigger ranks are rotated to the bottom of B.
3. The max of B is brought to the top and pushed back to A each time.
4. A = `1 2 3 5 6 8` ✅

Check the result with the 42 checker:

```bash
ARG="2 1 3 6 5 8"; ./push_swap $ARG | ./checker_linux $ARG   # OK
```

---

## 📂 Project structure

```
push_swap/
├── Makefile
├── includes/push_swap.h   # t_stack, prototypes
├── parse/
│   ├── main.c             # entry point, Error handling
│   ├── parse.c            # split arguments, validate numbers
│   ├── add_node.c         # append to the list
│   └── stack_tools.c      # size, clear, duplicate check
├── sort/
│   ├── sort.c             # chooses the strategy
│   ├── small.c            # 2, 3, 4–5 numbers
│   ├── indexing.c         # value → rank
│   ├── large.c            # chunk push + push back
│   └── chunk_tools.c      # chunk size, move_to_top
└── tools/                 # sa, pa/pb, ra/rb, rra/rrb, ft_split, ft_atoi
```

---

## 🚀 Getting started

```bash
git clone git@github.com:YoussefTalai/push_swap.git
cd push_swap
make
./push_swap 3 2 5 1 4
```

Count the moves for 100 random numbers:

```bash
ARG=$(shuf -i 1-1000 -n 100 | tr '\n' ' '); ./push_swap $ARG | wc -l
```

---

## 💡 What I learned

- Designing a sorting algorithm under strong constraints
- Linked list manipulation (push, rotate, reverse-rotate)
- Normalizing data (ranking) to simplify an algorithm
- Robust input validation (overflow, duplicates, bad characters)
- Measuring and optimizing the number of operations

---

## 👤 Author

**Youssef Talai** — [`ytalai`](https://profile.intra.42.fr/users/ytalai) · 1337 Khouribga
