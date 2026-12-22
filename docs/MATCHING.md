Matching decomp
===============

C that the original compiler turns into the same bytes as ODELL.EXE, in `decomp/match`. The state of it is in
[decomp/match/STATUS.md](../decomp/match/STATUS.md).

Compiler: **Borland C++ 3.1**, `bcc -c -ml -3 -W -Z -r-`. Plain `-Od` reloads a far pointer before every use,
which the original doesn't do; `-Z` (suppress redundant loads) gives the original's code.

The compiler
------------

The linker version in the header is 5.10, and the run-time's banner is "Borland C++ - Copyright 1991
Borland Intl.". Together they point to **Borland C++ 3.1** (1992, TLINK 5.1), and its code is the same.

We can't ship it: you need your own copy. Needed from an installed Borland C++ 3.1:

- `BIN`: `BCC.EXE`, `TLINK.EXE`, `TASM.EXE`, `RC.EXE` and the files next to them
- `INCLUDE`
- `LIB`: at least `C0WL.OBJ`, `CWL.LIB`, `MATHWL.LIB`, `IMPORT.LIB`

It runs in DOSBox. Keep it outside the repository, or in `bc31/` (ignored by git).

What the code shows
-------------------

- **Large model** (`-ml`): every call is far, every pointer 32 bits.
- **386 code** (`-3`): `push dword`, `movsx`, `shld edx, eax, 10h`.
- **All functions exportable** (`-W`): each starts `mov ax, ds / nop / inc bp / push bp / mov bp, sp /
  push ds / mov ds, ax`.
- **Not optimised**: jumps to the next instruction, unreachable jumps after `break` and `return`, a
  variable read again on the line after it was written. No register variables (`-r-`).
- `switch` in the three forms Borland uses: compares, a jump table, and a search of a value table.
- Structure copies call the run-time (1:022c, `N_SCOPY@`).

All of this makes matching much easier than in an optimised program: the C's statements and the order of
its locals can be read off the code.

Source files
------------

A far call inside a segment is `push cs / call` when the compiler had already seen the function in the same
file, and `nop / push cs / call` when the linker shortened it (a later function, or another file). So:

- In segments 2-7 and 9-11 the linker only ever shortened calls to later functions. That fits
  one source file per segment.
- Segment 8 has at least two files: 8:0780 calls back to 8:0000 and 8:0688 through the linker, so a file
  ends between 8:0688 and 8:0780.
- Identical strings are repeated in the data segment ("IMAGE" ten times), so they were not merged
  (no `-d`), and they are in the order of the code. Each string's place shows which function has it.

Order of work
-------------

1. Segment by segment, smallest functions first: 11, 6, 8, 9, 7, 5, 2, 10, 3, 4.
2. Link, with the run-time from the compiler's library, and compare the whole EXE.
