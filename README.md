# push_swap

> push_swap in C — sorting integers with two stacks in as few operations as possible. 1337/42 project.

![42](https://img.shields.io/badge/1337-42%20Network-00babc?style=flat-square) ![Language](https://img.shields.io/badge/language-C-blue?style=flat-square) ![Mark](https://img.shields.io/badge/mark-100%2F100-success?style=flat-square)

## About

Sorts a list of integers using **two stacks** and a limited set of operations, printing the shortest sequence it can find.

## Features

- Input parsing: duplicates, overflows, non-numeric values
- Operations: `sa sb ss pa pb ra rb rr rra rrb rrr`
- Special-case sorting for small inputs
- Index + chunk-based algorithm for large inputs

## Build & run

```bash
make
./push_swap 3 2 5 1 4
ARG="4 67 3 87 23"; ./push_swap $ARG | wc -l
```

## Author

**Youssef Talai** — [`ytalai`](https://profile.intra.42.fr/users/ytalai) at 1337 Khouribga
