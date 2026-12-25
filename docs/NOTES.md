How Odell Down Under is put together
====================================

What is known about the original, from the binaries. Code addresses are `segment:offset` in
ODELL.EXE; `[xxxx]` is an offset in its data segment. `decomp/symbols.txt` and `decomp/match/ODELL.H` list every name
with its address; `decomp/match/CONSTS.H` says what the numbers mean.

The files
---------

| File | What it is |
|---|---|
| ODELL.EXE | The game, a 16-bit Windows 3.1 NE executable; also the sounds, dialogs and the species table |
| IMGRES.DLL | Pictures: title and score backdrops, the nine reef screens, corals and sponges |
| FISHRES.DLL | Pictures: every creature's frames, the Field Guide's pictures |
| DATARES.DLL | Animation tables |
| PNTRES.DLL | Per screen: what is painted where (coral, cave, sponge), for clicks and hiding |
| ATTRES.DLL | Title sequence data |
| INFORES.DLL | The Field Guide's and glossary's text |
| \*WIN.MID | The music, nine Standard MIDI files, played through MCI |
| DIB.DRV | Microsoft's DIB driver, stock |
| PRODUCT.PF | 350 bytes: the licence text of the About box |

The six RES DLLs have no code of their own, only resources.

ODELL.EXE
---------

Linked by TLINK 5.10; the run-time says "Borland C++ - Copyright 1991 Borland Intl.". See
[MATCHING.md](MATCHING.md).

| Segment | Size | What |
|---|---|---|
| 1 | 0x1F13 | Borland's start-up code and C run-time |
| 2 | 0x1F23 | WinMain, the window, palette, DIBs, Help and Introduction |
| 3 | 0x1250 | Reef Rulers (high scores), Pick a Fish |
| 4 | 0x1D29 | Create-A-Fish, Field Guide, Glossary |
| 5 | 0x1268 | New/Load/Save/End game, sound, music |
| 6 | 0x3E25 | The reef: every creature's behaviour |
| 7 | 0x1DDE | Data loading, what the mouse is on, the info window, keys |
| 8 | 0x1D1C | The player's fish, the game tick, entering and leaving a screen |
| 9 | 0x1B47 | The sprite engine, the status bar |
| 10 | 0x1085 | The title sequence, the About box |
| 11 | 0x175B | The grid of screens, sponges, clicks, putting creatures on the screen |
| 12 | 0x4836 | Data |

WinMain (2:0000) polls with PeekMessage. In mode 2 (playing) it calls `Game_Tick` (8:0780) when 50 ms
have passed since the last one, so the game runs at **20 ticks a second at most**.

`g_mode` is 0 title, 1 Reef Rulers display, 2 playing, 3 paused, 4 paused with an info window open, 5 minimised or
inactive.
`g_gameKind` is the kind of game: 0 Practice, 1 Challenge, 2 Tournament, 3 Create-A-Fish.

The reef is one world
---------------------

The game shows one 512x320 screen at a time, but its nine screens are a 3x3 grid in one set of
coordinates, 1536x960 (`Grid_Init`, 11:11d2). Screen n is column n % 3, row n / 3, and its backdrop
is picture 1100 + n. The nine pictures are one painting, cut up
(`python decomp/tools/odtool.py reef` joins them).

- Every position is a reef position, not a screen position.
- **x wraps**: past 1535 it comes back at the other side, both ways. y is kept in 0 to 944
  (`Reef_WrapPoint`, 6:2440).
- `Reef_Tick` (6:01d5) updates all of slots 0-49 every tick, whichever screen they are on.
- Only the drawing is by screen: creatures on the player's screen get sprites
  (`Screen_Enter`, `Screen_Leave`), and each screen has a linked list of the creatures on it
  (`g_firstOnScreen`, 10 heads, 0xFF ends a list).
- A few rules do depend on the screen being shown. In `Fish_Update` a creature on it moves every tick,
  others only when their own timer runs out, and one with flag 0x8000 is removed when it is not on it.
  Creatures are not put on it at the start either (`Fish_Spawn`).
- The painted things (PNTRES) are given in reef coordinates too.

Creatures
---------

119 records of 0x30 bytes at `g_fish`: slot 0 is the player, 1-49 other animals, 50-118 things that
stay where they are. In those only type 45 (giant clam) is updated.

| Offset | Field |
|---|---|
| 00 | u32 what it is doing, as bits: `STATE_...` in `decomp/match/CONSTS.H` |
| 04 | species |
| 06 | the other creature: prey, enemy, cleaner; 0xFF none |
| 08 | screen, 0-8 |
| 0A | player: 0, or the species number of a Create-A-Fish; 50-118: which of its species' places it has |
| 0C, 0E | next and previous on the same screen, 0xFF none |
| 10 | timer |
| 12, 14, 16, 18 | copies of the species' 298, 294, 296, 290: fast, slow and normal speed, special ability |
| 1A | i16 health, 8000 is full |
| 1C | i32 energy, 10000 is full |
| 20, 22 | where it is going |
| 24, 26 | where it is |
| 28, 2A | where it was |
| 2C | far pointer to its sprite; 0 none |

Species
-------

82 species, names in strings 1101-1182. Number 20 ("Missing Image") is the player's own fish.
In RCDATA 141 a record is 344 words, in memory 0x2BA bytes (`Data_Load`, 7:0000):

| Offset | Field |
|---|---|
| 000 | u16[82]: what happens when this one bites species n (1-17, a switch in `Fish_Bite`; 1 is eaten) |
| 0A4 | u16[82]: when attacked by species n: 1 fights back, 2 flees, 3 hides, 4 uses its ability, 6 cleans it (`Fish_ReactToAttack`) |
| 148 | u16[82]: when species n is near: 1 hunts it, 2 flees, 3 hides, 4 uses its ability (`Fish_Notice`) |
| 1EC | u16[82]: what its special ability does to species n: 1 and 3 scares, 4 kills, 6 lures, 7 hurts (`Fish_UseSpecial`) |
| 290 | special ability |
| 292 | where it lives: one of `g_regions` |
| 294, 296, 298 | speed: wandering, chasing, attacking and fleeing |
| 29A | length (energy given is 450 times this) |
| 29C | 1: swims with its own kind |
| 29E | 1: takes parasites from others |
| 2A0 | 0: does not get infected |
| 2A2 | active by 1 day, 2 night, 3 both |
| 2A6 | endurance |
| 2A8 | 1: a fish on its way to hide does not see it |
| 2AA | 0 swims, 1 stays on the bottom, inside its rectangle, 2 does not move |
| 2AC | how many there are at once |
| 2A4, 2AE | never read by the game |
| 2B8 | set to 0 when loaded |

Pictures
--------

Type 32513 resources; the format is described in `decomp/tools/images.py`. 256 colours, one palette
for everything (type 32514, id 133). Colour 0 is transparent.

| Pictures | What |
|---|---|
| IMGRES 1000, 1002 | Reef Rulers and title backdrops (512x342) |
| IMGRES 1100-1108 | the reef screens (512x320) |
| IMGRES 1200-1266 | parts of the reef drawn over the creatures |
| IMGRES 2703-2707 | sponges, 4 states each |
| FISHRES 2000-2081 | creatures by species |
| FISHRES 2100-2128 | more frames of them |
| ODELL 301-319 | sounds (type 32515), 8-bit mono WAVs, 11 or 22 kHz |

Bugs and oddities in the original
---------------------------------

- `Reef_Distance` (6:29d2) means to measure across the wrap but does `if (dx > 1535) dx = 1535 - dx`,
  which can never help: dx is at most 1535. So creatures never see each other across the reef's edge.
- The wrap is by 1535, not 1536.

Dialogs
-------

All dialogs use MS Sans Serif 8, which Windows 3.1 made bold: a dialog unit is 7/4 x 13/8 pixels. The manual's
screenshots agree (the field guide's 230x152 picture in its 533 pixel wide dialog), and so does the logo on the
start screen, which ends exactly where the address begins. The texts end their lines with LF CR.
