Matching decomp
===============

C that the original compiler turns into the same bytes as ODELL.EXE, in `decomp/match`. The state of it is in
[decomp/match/STATUS.md](../decomp/match/STATUS.md).

**Done: the whole ODELL.EXE comes out identical**, all 641,552 bytes of it. SHA-256
`0c0fd2ab8d189eb38e9dd8190394d536c94bedcc145f5b6c68474979dcd89086`.

```
BC31_DIR=path/to/borlandc python decomp/tools/match.py all    # function by function -> STATUS.md
BC31_DIR=path/to/borlandc python decomp/tools/link.py         # build the EXE and compare all of it
```

Both need DOSBox. `link.py` takes the resources (dialogs, menus, sounds, icons) from your own ODELL.EXE; the
code, the data, the run-time, the relocations and the header are built.

How the original was built
--------------------------

1. `bcc -c -ml -3 -W -Z -d -r- -v` for each C file: large model, 386, all functions exportable, no redundant loads,
   equal strings merged, no register variables, debug information.
2. `tasm` for the four picture routines of segment 5 (`BLIT.ASM`).
3. `tlink /Twe /c /s /v`, with `C0WL.OBJ`, `IMPORT.LIB`, `MATHWL.LIB` and `CWL.LIB`. TLINK packs small files together
   into segments of up to 8 KB, which is where the segments come from.
4. `rlink -t -31` adds the resources: protected mode only, Windows 3.1.
5. `tdstrip` takes the debug information out again. It leaves the 16 bytes `NB02 FF FF ...` at the very end.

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
- Structure copies call the run-time (1:022c, `F_SCOPY@`).

All of this makes matching much easier than in an optimised program: the C's statements and the order of
its locals can be read off the code.

Source files
------------

The names of the original's files are lost, but where each began and ended still shows. `decomp/match` has one file for
each, named after its segment:

- A file starts at an even address; a zero byte after a function fills up to one.
- A call to a function further up is `push cs / call` only inside the same file.
- A segment relocation inside a file points to the start of that file, not to the function it is for.
- Each file's strings and variables lie together in the data segment, in the order of the files. The same
  string twice ("IMAGE") means two files, as `-d` merges them within one.
- Relocations are written per 1 KB of code, counted from the start of the file, each lot backwards.
- A far call to a later function only became `nop / push cs / call` in the first file of a segment, so one that stayed
  far means nothing.

A few borders between files that no evidence decides are drawn where that gives the fewest files.

What the C has to look like
---------------------------

- Variables without a value are laid out in the reverse order of their **first declaration**. That is why the `extern`
  lines of `ODELL.H` are sorted by address, the last one first.
- Initial values of local arrays and structures come before the file's strings.
- `return TRUE/FALSE` of a condition: `mov ax, 1 / jmp / xor ax, ax`.
- Two calls that differ in one argument share their tail. Whether two branches do depends on where each one
  jumps next, so `break`, `return 0` and falling out of an `if` give different code.
- `dec ax` for `x - 1` means `x` is unsigned; for a signed one it is `add ax, 0FFFFh`.
- An unused local still takes room, and a block with a local of its own is not merged with others.
