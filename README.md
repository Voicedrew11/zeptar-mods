# Zeptar mods

Mods for [Zeptar](https://github.com/verdite-project/zeptar), the PC port of Shadow Tower.

You need a version of Zeptar with mod support (a Mods page in its F1 menu; version 0.1.0 does not have it yet) and your own
disc of the game, the US version. No whole game files are in here: a mod has only what it changes.

**To install one:** download its `.stmod` from [Releases](https://github.com/Voicedrew11/zeptar-mods/releases), drop it on
Zeptar's window and start Zeptar again. Then turn it on under F1 > Mods and start once more.

## Rurufon Outfits

| Maid | Emilia |
| --- | --- |
| ![Rurufon in a maid uniform](rurufon-outfits/pictures/maid.jpg) | ![Rurufon in Emilia's dress](rurufon-outfits/pictures/emilia.jpg) |

New clothes for Rurufon, in every area she is in: a maid uniform, or Emilia's dress from Re:Zero. Pick one with **Outfit**
on the Mods page. It is seen the next time you come where she is. Turn the mod off for her own clothes.

The mod has a small program of its own (`rurufon-outfits/native`), for Windows and Linux, so Zeptar leaves it off until you
turn it on.

### Changing it

`rurufon-outfits` is a [Godot](https://godotengine.org) project for Verdot, the mod editor; the mod is the folder
`mods/rurufon-outfits` in it.

- An outfit is six files of changes in `outfits/`, made with `zeptar --mod-changes` (Zeptar's `docs/MODS.md`, "Files").
- `ZEPTAR=<Zeptar's source> MINGW=<llvm-mingw>/bin rurufon-outfits/native/build.sh` tests and builds the program.
