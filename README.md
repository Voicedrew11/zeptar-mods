# Zeptar mods

Mods for [Zeptar](https://github.com/verdite-project/zeptar), the PC port of Shadow Tower.

You need a version of Zeptar with mod support (a Mods page in its F1 menu; version 0.1.0 does not have it yet) and your own
disc of the game, the US version. No whole game files are in here: a mod has only what it changes.

**To install one:** press Install on its page on [verdite.org](https://verdite.org/mods/zeptar/), or download its `.stmod`
from [Releases](https://github.com/Voicedrew11/zeptar-mods/releases), drop it on Zeptar's window and start Zeptar again. Then
turn it on under F1 > Mods and start once more.

## Rurufon Outfits

| Maid | Emilia | Santa | Shrine Maiden |
| --- | --- | --- | --- |
| ![Rurufon in a maid uniform](rurufon-outfits/pictures/maid.jpg) | ![Rurufon in Emilia's dress](rurufon-outfits/pictures/emilia.jpg) | ![Rurufon in a Santa costume](rurufon-outfits/pictures/santa.jpg) | ![Rurufon as a shrine maiden](rurufon-outfits/pictures/shrine.jpg) |

New clothes for Rurufon, in every area she is in: a maid uniform, Emilia's dress from Re:Zero, a Santa costume,
or a shrine maiden's hakama. Pick one with **Outfit** on the Mods page while you play, then start Zeptar again to see it. Turn the mod off for her own
clothes.

The mod has a script, so Zeptar leaves it off until you turn it on.

### Changing it

`rurufon-outfits` is a [Godot](https://godotengine.org) project for [Verdot](https://github.com/verdite-project/verdot), the
mod editor: copy Verdot's `godot/addons` into it to open it. The mod is the folder `mods/rurufon-outfits` in it.

- `outfits/` has a folder for each outfit, of six files of changes made with `zeptar --mod-changes` (Zeptar's `docs/MODS.md`,
  "Files").
- `files/` is what Zeptar uses. `scripts/main.gd` copies the chosen outfit's files there.
- A new outfit is a folder more in `outfits/`, its name in `OUTFITS` in the script, and a choice in `mod.json`.

## Adding another mod

Each mod has its own folder here, its own entry in `verdite-mods.json` and its own releases. verdite.org reads them about
every half hour.

1. Put its Verdot project in a new folder, such as `my-mod/`, with a picture or two in `my-mod/pictures/`.
2. Add an entry to the `mods` list in [verdite-mods.json](verdite-mods.json) (up to 20 mods), after a comma:

   ```json
   {
     "id": "my-mod",
     "game": "zeptar",
     "summary": "One line for its card.",
     "about": "More for its page.\n\nA blank line starts a new paragraph.",
     "categories": ["gameplay"],
     "screenshots": [{ "file": "my-mod/pictures/one.jpg", "caption": "What it shows" }],
     "download": "my-mod*.stmod"
   }
   ```

   `id` is the end of its page's address. `download` must match only this mod's file. Categories: `gameplay`, `content`,
   `graphics`, `audio`, `interface`, `translation`, `fixes`, `tools`.
3. Make the `.stmod` with Verdot's Make Mod, and release it under a tag of its id and version:

   ```sh
   gh release create my-mod-1.0 my-mod.stmod --title "My Mod 1.0" --notes "What is new"
   ```

An update is a new version in `mod.json` and step 3 again (`my-mod-1.1`). Problems show on
https://verdite.org/mods/status/.
