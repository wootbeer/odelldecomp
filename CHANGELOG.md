Changelog
=========

0.4.1
-----
### Fixed
- Closing the window while a menu is open, or a second time while the game asks about saving, left a game that did nothing
  and couldn't be closed. Now the menu closes first, and the question stays until it is answered
- Closing the window during the opening logo works
- No more flash of green under a menu that opens during a game

0.4.0
-----
### Added
- Options for nearly every setting on the command line, such as `--widescreen native --aspect 16:9 --view scrolling`. They
  are for that run only. `--help` lists them

### Changed
- Portable: on Windows and Linux saves and settings are in a `userdata` folder next to the program. What 0.3.0 saved in your
  user folder is copied there at the first start, and stays where it was too. `--data-dir` chooses another folder
- The window opens in the shape chosen for the picture

### Fixed
- `--set` and `--speed` no longer end up in the settings file
- On Windows the program's folder can have letters of any language in its name

0.3.0
-----
The first release. Everything here is compared with the original game of 1994.

### Added
- Runs on Windows 10 and 11, Linux, the Steam Deck and Android, with your own copy of the game's files
- The whole reef at once (F7), or a scrolling reef that follows your fish (F8), with five camera distances, smooth movement
  and blended seams between the nine paintings
- Widescreen: 16:9, 16:10, ultrawide, phones and any other size of the window. Native lets the living reef go on around the
  screen you are in, on tall displays too. The picture's shape can be chosen, from 4:3 to 32:9
- Full screen, any window size, sharp or smooth scaling, screen filters, and smooth text at the display's resolution
- Gamepads, and keys to swim, bite and use the special ability; all keys and buttons can be changed
- Touch controls: the fish follows your finger, two fingers move the camera, and round buttons do the rest. The buttons are
  automatic (hidden while you use a gamepad), always there or hidden
- Five save states, an automatic one when you leave the game on Android, rewind and fast-forward
- Separate volumes for sounds and music
- The menu bar can be hidden while you play
- A Port menu with all of this, and Help > About Odell Port

### Changed
- Music is played by an emulated OPL3 sound chip, or by a SoundFont of yours
- The text is smooth, and the painting goes on, darker, at the sides of a wide display. Both can be turned off in Port > Picture
- Saved games are in your user folder. They are the same files, so each version loads the other's
- The game starts without PRODUCT.PF, which only has the About box's text

### Fixed
- Long messages and scores no longer overrun the memory set aside for them
- A score of one digit no longer reads memory before its text
- Create-A-Fish no longer reads past the end of its price lists, and Cancel no longer tests a value that was never set
- Some mirrored pictures no longer use a wrong picture number
- Opening a file that isn't a saved game, or a damaged one, gives a message
- In the whole, scrolling and native widescreen reef, creatures notice each other across its left and right edges
