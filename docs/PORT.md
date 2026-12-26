The Port
========

`src/game/` is the decompiled game (`decomp/match`) as portable C, still one file per object file of
ODELL.EXE. It calls Windows 3.1 by its own names (`src/sys/win16.h`), and these files answer:

| File in `src/sys` | What |
|---|---|
| `w16.c` | Windows 3.1's 16-bit handles, messages, structures, memory, resources, timers and cursors, on the files below |
| `w32_*.c` | the window system: windows, dialogs, controls, menus, drawing. Written for the Endorfun port |
| `ne.c` | reads the resources of ODELL.EXE and the game's DLLs, and checks that they are the known version |
| `sound.c`, `opl_music.cpp` | sounds, and music on an emulated OPL3 (or on `soundfont.sf2` in the game's folder) |
| `font_data.h` | the fonts, drawn by `tools/mkfont.py` from Liberation Sans |
| `smooth.c` | the same text again at the display's resolution, from the letters' outlines (`font_outline.h`) |
| `port.c`, `port.h` | what is new: the Port menu, the settings (`port.ini` in `userdata`), keys and gamepad |
| `touch.c` | fingers as the pointer, and the round buttons |
| `port_main.c` | the program's start: finding the game's files, and the folder for saves and settings |
| `options.c` | the command line's words for the settings, and `--help` |
| `display.c` | the window: scaling, filters, the reef's picture, the sides of wide displays |
| `script.c` | the test options |

There is a desktop of 640x400, black, with the game's window in the middle. The program shows the part
the windows cover: some dialogs are wider than the game's window.

The whole reef
--------------

`src/game/reefview.c`. The original only has the screen the player is in: its creatures are sprites, all others are
moved by simpler rules. With Port > Whole reef or Scrolling reef (`reef_wide`) all nine screens are one stage of
1536x960, every creature is a sprite and moves by the rules of the player's screen, and the left and right edges
meet. So the reef is a little livelier than in the original view, which is untouched and the default.

The game's window is filled with one unused colour where the reef belongs, and the reef is drawn there in as many
pixels as the screen has. The nine paintings have different colours where they meet; "Blend the seams" evens that out.

On a wide display (`layout` in `display.c`) the desktop's picture gets `extra` more pixels at each side. `draw_sides` lets the
menu bar and the line below the reef go on there, and `Reef_Frame` makes a wider picture: up to the reef's width, after which
it is drawn again, darker. The game knows places in the reef from the pointer, so those next to its window work too
(`w32_pointer_area`). Without `reef_wide`, `Game_Beside` has the painting or the title's reflection.

With Widescreen > Native (`reef_native`) the one-screen view is `reef_wide` too, with a camera that stands on the fish's screen.
On a tall display `tall` more rows of reef come between the window's 320 and its status line. The desktop has no place for
them, so for the pointer they are below the window: `port_row` and `port_row_back` convert, and `Row` in the game.

Save states and rewind (`src/game/snapshot.c`) keep the reef's 119 creatures and the game's variables, not the
sprites: these are made again. They work in and between all views.

Building
--------

    cmake -S . -B build
    cmake --build build

SDL2 is downloaded and built in if it isn't installed. For Windows on Linux add
`-DCMAKE_TOOLCHAIN_FILE=cmake/mingw-w64.cmake`.

For Android (`android/`; needs the Android SDK, with NDK 26.3.11579264 and CMake 3.22.1):

    cd android
    ./gradlew assembleRelease

The APK is `android/app/build/outputs/apk/release/app-release.apk`. Releases: [RELEASING.md](RELEASING.md).

Testing
-------

The options at the top of `script.c` play a script and save screenshots without a window. `--random SEED`
plays by itself, `--speed N` runs the clock faster. With the sanitizers:

    cmake -S . -B build/dbg -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_FLAGS="-fsanitize=address,undefined -fno-sanitize=alignment"
    cmake --build build/dbg
    build/dbg/OdellDownUnder --game gamefiles --headless --speed 12 --random 1 --quit 40000

`--set NAME=VALUE` changes a setting of `port.ini` for one run, such as `--set reef=2` for the whole reef.
`--data-dir DIR` keeps a test's saves and settings away from the program's own `userdata`.
`--set touch=2` shows the touch buttons and large menus on a desktop; `--fdown`, `--fmove` and `--fup X,Y@MS` are a
finger, in thousandths of the screen, and `--gdown`, `--gmove`, `--gup` a second one; `--pad N@MS` presses a gamepad's button.

The original EXE runs in Wine (32-bit, `WINEARCH=win32`; its About box and Info crash there), which is the way to compare
the port with it. The port's Windows build runs in Wine too.

Bugs of the original fixed in the port
--------------------------------------

They did no visible harm in 1994, but would crash here:

- Messages of up to 255 characters were built in buffers of 70 or 100.
- Create-A-Fish read one past the end of its price lists, and Cancel tested a variable that was never set.
- The score display read the character before the string when the score had one digit.
- A mirrored frame's number was used with its flag still in it.
- Without PRODUCT.PF, which only has the About box's text, the game stopped.

The other oddities in [NOTES.md](NOTES.md) are as they were.
