The Port
========

`src/game/` is the decompiled game (`decomp/match/src`) as portable C, still one file per object file of
ODELL.EXE. It calls Windows 3.1 by its own names (`src/sys/win16.h`), and these files answer:

| File in `src/sys` | What |
|---|---|
| `w16.c` | Windows 3.1's 16-bit handles, messages, structures, memory, resources, timers and cursors, on the files below |
| `w32_*.c` | the window system: windows, dialogs, controls, menus, drawing. Written for the Endorfun port |
| `ne.c` | reads the resources of ODELL.EXE and the game's DLLs, and checks that they are the known version |
| `sound.c`, `opl_music.cpp` | sounds, and music on an emulated OPL3 (or on `soundfont.sf2` in the game's folder) |
| `font_data.h` | the fonts, drawn by `tools/mkfont.py` from Liberation Sans |
| `port_main.c` | the program: finds the game, shows the picture, test options |

There is a desktop of 640x400, black, with the game's window in the middle. The program shows the part
the windows cover: some dialogs are wider than the game's window.

Building
--------

    cmake -S . -B build
    cmake --build build

SDL2 is downloaded and built in if it isn't installed. For Windows on Linux add
`-DCMAKE_TOOLCHAIN_FILE=cmake/mingw-w64.cmake`.

Testing
-------

The options at the top of `port_main.c` play a script and save screenshots without a window. `--random SEED`
plays by itself, `--speed N` runs the clock faster. With the sanitizers:

    cmake -S . -B build/dbg -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_FLAGS="-fsanitize=address,undefined -fno-sanitize=alignment"
    cmake --build build/dbg
    build/dbg/odell --game gamefiles --headless --speed 12 --random 1 --quit 40000

Bugs of the original fixed in the port
--------------------------------------

They did no visible harm in 1994, but would crash here:

- Messages of up to 255 characters were built in buffers of 70 or 100.
- Create-A-Fish read one past the end of its price lists, and Cancel tested a variable that was never set.
- The score display read the character before the string when the score had one digit.
- A mirrored frame's number was used with its flag still in it.

The other oddities in [NOTES.md](NOTES.md) are as they were.
