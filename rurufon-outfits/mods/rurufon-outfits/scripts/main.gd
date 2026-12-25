## Rurufon wears the outfit chosen on the Mods page.
##
## Zeptar reads a mod's `files` once, as it starts. Each folder in `outfits` has the same files as `files`, one outfit each; the chosen
## one's are copied there, for the next start.
extends ZeptarModBehavior

const OUTFITS: Array[String] = ["maid", "emilia", "santa", "shrine"] # (in the order of mod.json's choices)
const FILES: Array[String] = [
	"CHR1/M17.T/0005.delta", "CHR1/M17.T/0006.delta", # her model and textures in the Screeching Area
	"CHR2/M26.T/0005.delta", "CHR2/M26.T/0006.delta", # the Undead Layer
	"CHR2/M27.T/0020.delta", "CHR2/M27.T/0021.delta", # the Poisonous Cavern
]

var _laid_out := -1 # the outfit looked after last


func on_loaded() -> void:
	_lay_out(setting("outfit"))


func on_frame(_seconds: float) -> void:
	if setting("outfit") != _laid_out:
		_lay_out(setting("outfit"))


## Makes `files` the outfit's, and tells the player when that changed something
func _lay_out(outfit: int) -> void:
	_laid_out = outfit
	var folder := _mod_folder()
	if folder == "":
		game.log("the mod's folder was not found: the outfit stays as it is")
		return
	var changed := false
	for file in FILES:
		var wanted := FileAccess.get_file_as_bytes("%s/outfits/%s/%s" % [folder, OUTFITS[outfit], file])
		var to := "%s/files/%s" % [folder, file]
		if wanted.is_empty():
			game.log("%s of the %s outfit cannot be read" % [file, OUTFITS[outfit]])
			return
		if wanted == FileAccess.get_file_as_bytes(to):
			continue
		if not _write(to, wanted):
			game.notice("The outfit could not be changed")
			game.log("%s cannot be written" % to)
			return
		changed = true
	if changed:
		game.log("the %s outfit is laid out" % OUTFITS[outfit])
		game.notice("Rurufon changes when Zeptar starts again")


func _write(path: String, bytes: PackedByteArray) -> bool:
	var file := FileAccess.open(path, FileAccess.WRITE)
	if file == null or not file.store_buffer(bytes):
		return false
	file.close()
	return file.get_error() == OK


## Where the mod is. Scripts run in a copy of their own, without the outfits, somewhere in Zeptar's data folder (or in the project's, played
## from Verdot): the mod is in the `mods` beside or above it. "" when it is elsewhere (--mods).
func _mod_folder() -> String:
	var above := ProjectSettings.globalize_path("res://").trim_suffix("/")
	while above != above.get_base_dir():
		above = above.get_base_dir()
		var folder := above.path_join("mods").path_join(mod_id)
		if DirAccess.dir_exists_absolute(folder.path_join("outfits")):
			return folder
	return ""
