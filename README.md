# CSE106 Project: Number Theory and Graph Theory Libraries in C

**Sazia Binte Mohiuddin** (2026-2-60-010), CSE106 Discrete Mathematics, Section 12, East West University, Fall 2026

| File | Contents |
|------|----------|
| `numberTheory.h` / `numberTheory.c` | `GCD`, `isPrime`, `nPr`, `nCr` |
| `graphTheory.h` / `graphTheory.c` | `createGraph`, `createAdjacencyMatrix`, `printDegree` |
| `main.c` | Test program (parts 1 to 8) |

## Documents

- [Project report](2026-2-60-010_CSE106_Report.pdf)
- [User manual](2026-2-60-010_CSE106_UserManual.pdf)

## Build and run

```
gcc -Wall main.c numberTheory.c graphTheory.c -o cse106
./cse106        # all tests (Windows: cse106.exe)
./cse106 4      # only part 4
```

Call `srand((unsigned) time(NULL));` once in `main` before creating graphs. Free each row of a returned array, then the array itself.
