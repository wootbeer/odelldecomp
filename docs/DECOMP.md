Decomp
======

| Part | Where |
|---|---|
| Analysis tools (NE reader, disassembler, resources) | `decomp/tools/` |
| Function map, 339 functions | `decomp/functions.txt` |
| Functions' names by address, all 272 of the game's | `decomp/symbols.txt` |
| Globals' names and addresses, the structures | `decomp/match/ODELL.H` |
| What the numbers mean: species, states, sounds, strings, dialogs | `decomp/match/CONSTS.H` |
| The matching C and assembly | `decomp/match/` |

The names are ours, chosen from what the code does; the original's are lost. The matching C and the port use the same
ones.

More: [NOTES.md](NOTES.md) (how the original works), [MATCHING.md](MATCHING.md), [PLAN.md](PLAN.md).

Tools
-----
Needs Python 3, `pip install capstone pillow`, and the game's `ODELL` folder copied to `gamefiles/` (or
`ODELL_DIR` set to it).

```
python decomp/tools/odtool.py check        # check your game files
python decomp/tools/odtool.py funcs        # find every function -> decomp/functions.txt
python decomp/tools/odtool.py list         # annotated disassembly -> build/odell.lst
python decomp/tools/odtool.py list 6:2440  # one function
python decomp/tools/odtool.py res          # pictures, sounds, dialogs, strings -> build/res/
python decomp/tools/odtool.py reef         # the nine screens as one picture -> build/reef.png
python decomp/tools/odtool.py strings      # the data segment's strings
```

`funcs` also lists the bytes no function reaches. In the game's segments those are jumps the compiler
left behind and a few tables.

Keeping the byte match
----------------------
The build is byte-identical to the 1994 ODELL.EXE, so `decomp/match/` is frozen as the historical copy. It
only changes in ways that still give the same bytes (names, comments); `link.py` says whether they do.

The modern version starts as a separate copy in its own folder. Features are never added to the matching source.
