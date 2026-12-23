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
on the Mods page while you play, then start Zeptar again to see it. Turn the mod off for her own clothes.

The mod has a script, so Zeptar leaves it off until you turn it on.

### Changing it

`rurufon-outfits` is a [Godot](https://godotengine.org) project for [Verdot](https://github.com/verdite-project/verdot), the
mod editor: copy Verdot's `godot/addons` into it to open it. The mod is the folder `mods/rurufon-outfits` in it.

- `outfits/` has a folder for each outfit, of six files of changes made with `zeptar --mod-changes` (Zeptar's `docs/MODS.md`,
  "Files").
- `files/` is what Zeptar uses. `scripts/main.gd` copies the chosen outfit's files there.
- A new outfit is a folder more in `outfits/`, its name in `OUTFITS` in the script, and a choice in `mod.json`.
