The 1994 program
================

This source builds ODELL.EXE of Odell Down Under byte for byte. It is kept as the historical copy: no features, no
fixes, only names and comments may change. Run `python decomp/tools/link.py` after any change; it has to end with
"The whole file is identical."

How it is built: [docs/MATCHING.md](../../docs/MATCHING.md). Function by function: [STATUS.md](STATUS.md).

`CONSTS.H` names the numbers: creatures, what they are doing, bites, sounds, messages, dialogs. Creatures, sounds and
messages are called what the game and its manual call them; the rest of the names are ours. The tag `byte-match` has the source as it was when it first
matched, before most of them had names.
