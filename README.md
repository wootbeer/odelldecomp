# Odell Down Under Decomp and Port

A decompile of **Odell Down Under** (MECC, 1994, Windows 3.1) into C, and a port of it to Windows 10/11, Linux,
the Steam Deck and Android.

Unofficial fan project, not affiliated with the rights holders. **No game files are included.** You need
your own copy of the game.

## Features
- The whole game: every mode, the field guide, saved games, sound and music
- The reef as one large or scrolling screen, if you want it
- Native widescreen for any display, full screen, scaling, filters and smooth text
- Gamepad, touch and keyboard controls, all keys and buttons changeable
- Save states, rewind and fast-forward
- Portable: everything stays in the program's folder

The decompile is finished: the source in `decomp/match` builds the original ODELL.EXE, byte for byte. The port is new, so
expect a bug or two; [tell us](https://github.com/wootbeer/odelldecomp/issues) when you find one. It has been played on
Windows and Android; the Steam Deck has not been tried yet.

## Download
Get the latest version from [Releases](https://github.com/wootbeer/odelldecomp/releases). What is new, changed and fixed
since 1994 is in [CHANGELOG.md](CHANGELOG.md).

- **Windows**: the `windows-x64` download. Extract it, copy the game files (below) into `gamefiles`, start `OdellDownUnder.exe`.
- **Linux**: the `linux-x64` download, the same way. It needs nothing installed.
- **Steam Deck**: the `linux-x64` download. In Desktop Mode, extract it, copy the game files into `gamefiles`, and add
  `OdellDownUnder` to Steam with "Add a Non-Steam Game". No Proton is needed. It starts full screen and the Deck's controls work
  as a gamepad.
- **Android**: install the APK. It asks for the game files when it starts: pick a zip of them, the files, or their
  folder. [Obtainium](https://github.com/ImranR98/Obtainium) can keep it updated: add
  `https://github.com/wootbeer/odelldecomp`.

## Playing
Put the game files (below) in a `gamefiles` folder next to the program and start it. Building it yourself: [docs/PORT.md](docs/PORT.md).

The game starts as it was in 1994. Everything new is in the **Port** menu, and is remembered:

| | Key | Gamepad |
|---|---|---|
| Whole reef: all nine screens at once, on or off | F7 | Y |
| Scrolling reef: the view follows your fish, on or off | F8 | LB |
| Camera nearer, farther | = and -, mouse wheel | press the right, left stick |
| Swim | mouse, arrows or WASD | left stick or D-pad |
| Bite the nearest creature | Return or E (or click one) | A |
| Special ability | Space | X |
| Info, Continue | Escape | B |
| Move the pointer, click | mouse | right stick, RB |
| Fast-forward, rewind (hold; up to two minutes back) | Tab, Backspace | RT, LT |
| Save, load state 1 | F5, F9 | |
| Menu | F10 | Start |
| Full screen | F11 | |

Port > Controls changes the keys and buttons.

**On a wide or tall display** choose how to fill it in Port > Picture > Widescreen:
- **Native**: the living reef goes on around the screen you are in. The view changes when your fish leaves the picture.
- **Darker sides** (the default): only the painting goes on, as nothing outside the screen was seen in 1994.
- **Off**: black bars.

The picture's shape, from 4:3 to 32:9, is in the same menu. Port > Hide the menu bar gives the reef that room too while you
play: F10, Alt, or Start on a gamepad opens the menu.

**On a touch screen** the fish follows your finger: tap a creature to bite it, spread or pinch two fingers to move
the camera. The round buttons are Reef (the whole reef), Faster, Rewind, Special (your fish's ability), Bite (the nearest
creature) and, while the menu bar is hidden, Menu. Android's Back opens the menu too. The buttons go away while you use a
gamepad; Port > Touch buttons can also keep them always or never.

**On Android** the game is saved when you leave it: Port > Load state > Automatic.

**Saves and settings** are in the `userdata` folder next to the program (Windows and Linux), so you can move or copy the
whole folder. For a new version, extract it over the old one, or copy `gamefiles` and `userdata` to the new folder. If the
program's folder can't be written to, they are in `%APPDATA%\Odell Down Under` or `~/.local/share/Odell Down Under`.

**Saved games** (`.gam`) are the same files as the original's, so old ones still work, and the original can load new ones.
Copy yours to `userdata/SAVES` (make the folder if there is none yet) and choose File > Load Game.

**Command line**: nearly every setting has an option, for that run only. `--help` lists them all.

    OdellDownUnder --fullscreen --widescreen native --view scrolling --volume 80

| Option | |
|---|---|
| `--game DIR`, `--data-dir DIR` | the folders of the game's files, and of saves and settings |
| `--fullscreen`, `--windowed`, `--size 1280x720`, `--scale 2` | the window |
| `--view screen\|scrolling\|whole`, `--camera 1-5` | the reef |
| `--widescreen off\|sides\|native`, `--aspect window\|4:3\|16:10\|16:9\|21:9\|32:9` | wide and tall displays |
| `--scaling sharp\|smooth\|whole`, `--filter none\|scanlines\|monitor`, `--smooth-text on\|off` | the picture |
| `--smooth-motion`, `--blend-seams`, `--mark-fish` `on\|off` | the large reef |
| `--menu-bar show\|hide`, `--touch auto\|always\|hidden` | what is on the screen |
| `--speed 1-100`, `--volume`, `--sounds`, `--music` `0-100` | speed and sound |
| `--key bite=F`, `--button bite=x` | keys and gamepad buttons |

More: [docs/PORT.md](docs/PORT.md) for the port, [docs/DECOMP.md](docs/DECOMP.md) for the decompile and its tools, and
[docs/NOTES.md](docs/NOTES.md) for how the game works.

## Game Files
Copy these from the game's `ODELL` folder into `gamefiles`:

| File | SHA-1 |
|---|---|
| ABOUMWIN.MID | `288e830a1893ee07b53ba6e0e92525397879f51d` |
| ATTRES.DLL | `4b4cf07a5bfc50e64e2d7054529df3d8e0626063` |
| CREAMWIN.MID | `8cfca7c98359680b8cb73e6582291f02d984da52` |
| DATARES.DLL | `7e51ec1fb2d7336f634f6c0738597e9f49488e7d` |
| EXPLMWIN.MID | `ce1fae26fd66e860038112fe33eb01b7e592c217` |
| EXPL_WIN.MID | `9d068d9e3e263d98f51bf9f19bdbaa391389995c` |
| FISHRES.DLL | `56142514c77e235e474b69d49864237cff3e0956` |
| IMGRES.DLL | `522b46aa2dcc2a5b103ab342d0fd1404c115a4e3` |
| INFOMWIN.MID | `1d063d101b3506efbe2144a155b25442e825c2a0` |
| INFORES.DLL | `e209f93cecd1c7bf139c9c2137346687a18230a1` |
| MAINMWIN.MID | `bf09835d23990a55f8ee45a58e40038ba0c6751f` |
| ODELL.EXE | `dba760b81c789a7ece7a58c1bf13c6b6262ad273` |
| PNTRES.DLL | `9f5e332539558ec45fcabec40ae3bdfe32ab8c5a` |
| PRODUCT.PF (the About box's text; not required) | `f29ebb6bda0fe5b628636030e22348d054513859` |
| REEFMWIN.MID | `00f21f2f4384466a4ec071e037101a0bfa9e5ade` |
| SELEMWIN.MID | `7a672ef8d0e9fbc6e0617323e6007268bac4092a` |
| SUCCMWIN.MID | `901fc3e184e7015c4300c9dfd5f16b4e4eee65b1` |
| TURNMWIN.MID | `1bdc82a91027e5c6fefa89c7de08d28aa9c4090f` |

## Credits
- MECC, for the original game
- [SDL2](https://libsdl.org), [ymfm](https://github.com/aaronsgiles/ymfm), ymfmidi, DMXOPL, TinySoundFont, stb_truetype and Liberation Sans; see
  [licenses](licenses)

## License
Copyright (C) 2026 wootbeer. The project's own code is free software under the GNU GPL, version 3; see [COPYING](COPYING).
The libraries and the font in it keep their own licenses, in [licenses](licenses).

Odell Down Under itself, and what the decompiled source has of it, remains the property of its rights holders. The project
claims no rights to it.
