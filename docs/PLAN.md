Plan
====

1. Map the original (done)
--------------------------
NE reader, disassembler that follows relocations and switch tables, function finder, picture, sound,
dialog and string extraction (`decomp/tools/odtool.py`). 339 functions: 67 in Borland's run-time, 272 in
the game.

2. Matching C (done)
--------------------
All 272 functions in C and assembly that build to the original ODELL.EXE, byte for byte. Needs Borland C++ 3.1,
see [MATCHING.md](MATCHING.md). It stays as it is in `decomp/match/`.

3. Port (done for Windows and Linux, see [PORT.md](PORT.md); Android next)
--------------------------------------------------------------------------
The same C on a small Windows 3.1 layer over SDL2, as in MicroMan and Endorfun: windows, menus and
dialogs drawn from the EXE's resources, 8-bit DIBs with a palette, sounds, MIDI on an emulated OPL3 or a
SoundFont. Windows, Linux, Steam Deck, Android. The game files are the player's own. The original
behaviour stays the default.

4. Modern features
------------------
- Full screen, any window size, sharp or smooth scaling, screen filters
- Gamepad and touch (the game is mouse-driven: the stick steers the fish, a second one aims at others)
- Remappable controls, save states, rewind, fast-forward
- Higher frame rate: draw between the 20 ticks a second

5. The whole reef on one screen
-------------------------------
Done; [PORT.md](PORT.md) says how. What the plan was:

The original already keeps the reef as one 1536x960 world and moves every creature on every tick
(see [NOTES.md](NOTES.md)), so this is mostly a change to the drawing:

- **Whole reef**: all of it at once, scaled to the window
- **Scrolling**: the camera follows the player. The reef wraps left to right, so it scrolls
  around without an end; top and bottom stop.

To solve:
- Sprites are made for one screen's creatures at a time (`Screen_Enter`, `Screen_Leave`): make them for all
  nine. The original's limits need checking: 75 sprites, 95 animation slots, 10 sponges.
- The nine paintings differ a little in colour at the seams, most at the bottom row: blend the
  edges, as an option. The joins between column 3 and column 1 need the same.
- Rules that ask which screen is being shown: off-screen creatures move less often, some are removed when
  off screen, and nothing is put on the player's screen. Decide what "on screen" means in each.
- The mouse: `Player_Move` pushes the fish over the edge when the pointer is near it. That goes, and
  the fish follows the pointer in the reef.
- `Reef_Distance` ignores the wrap: creatures would visibly not notice each other across the
  join. Fix it in this mode only.
- The game gets easier when you can see everything. Both views stay options; scores are kept apart if needed.
