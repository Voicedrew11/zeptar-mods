/* Rurufon Outfits: gives Rurufon the outfit the player chose, as the game loads her.
 *
 * The game loads a creature's textures, then its model, each into a block of its model heap, and calls a function when one is
 * there. This is hooked there: a file that is one of hers on the disc is changed in place, before the game looks at it. Each
 * outfit has the changes to her six files (two in each of the three areas she is in). All of it runs on the game's thread. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "changes.h"
#include "zeptar_mod.h"

enum { OUTFITS = 2, AREAS = 3, MOST_BYTES = 1 << 20, PATH_BYTES = 1200 };

typedef enum { TEXTURES, MODEL, KINDS } Kind;

static const char *const outfit_folders[OUTFITS] = {"maid", "emilia"}; /* in the order of mod.json's choices */
static const char *const kind_names[KINDS] = {"textures", "model"};
static const int areas[AREAS] = {17, 26, 27};

static const ZtApi *zeptar;
static ZtMod *this_mod;
static Changes outfits[OUTFITS][KINDS][AREAS]; /* read once, kept until the game ends: a plugin is never unloaded */
static int ready;                              /* both hooks are in: else her textures would not be her model's */
static int worn;                               /* her textures' outfit, which her model then has too */
static void (*textures_loaded)(void *file);
static void (*model_loaded)(void *file);

/* The start of the heap's header before each block (decomp/include/game/core/memory.h, StBlock) */
typedef struct {
    uint8_t state, tag;
    uint16_t slot;
    int32_t size;
    void *owner;
} BlockHeader;

static size_t block_size(const uint8_t *file) {
    BlockHeader header;

    memcpy(&header, file - sizeof header, sizeof header);
    return header.size > 0 ? (size_t)header.size : 0;
}

static FILE *open_file(const char *path) {
#ifdef _WIN32
    wchar_t wide[PATH_BYTES];

    return MultiByteToWideChar(CP_UTF8, 0, path, -1, wide, PATH_BYTES) > 0 ? _wfopen(wide, L"rb") : NULL;
#else
    return fopen(path, "rb");
#endif
}

/* What the file holds, for the caller to free; NULL when it cannot be read or is not under MOST_BYTES */
static uint8_t *read_file(const char *path, size_t *size) {
    FILE *file = open_file(path);
    uint8_t *bytes = file != NULL ? malloc(MOST_BYTES) : NULL;

    if (bytes != NULL) {
        *size = fread(bytes, 1, MOST_BYTES, file);
        if (ferror(file) || *size == MOST_BYTES) { /* (as large as there is room: perhaps larger) */
            free(bytes);
            bytes = NULL;
        }
    }
    if (file != NULL) {
        fclose(file);
    }
    return bytes;
}

static int read_outfits(void) {
    for (int outfit = 0; outfit < OUTFITS; outfit++) {
        for (int kind = 0; kind < KINDS; kind++) {
            for (int area = 0; area < AREAS; area++) {
                char path[PATH_BYTES];
                size_t size = 0;
                const int length = snprintf(path, sizeof path, "%s/outfits/%s/area%d_%s.delta", zeptar->mod_folder(this_mod),
                                            outfit_folders[outfit], areas[area], kind_names[kind]);
                uint8_t *bytes = length > 0 && (size_t)length < sizeof path ? read_file(path, &size) : NULL;
                const Changes read = {bytes, size};

                if (bytes == NULL || !changes_valid(&read, MOST_BYTES)) {
                    free(bytes);
                    zeptar->log(this_mod, "%s cannot be used", path);
                    return 0;
                }
                outfits[outfit][kind][area] = read;
            }
        }
    }
    return 1;
}

/* Changes the file in its block when it is one of hers */
static void dress(uint8_t *file, Kind kind) {
    const size_t room = ready ? block_size(file) : 0;

    for (int area = 0; area < AREAS; area++) {
        const Changes *changes = &outfits[worn][kind][area];
        const size_t size = changes_result_size(changes);

        if (size == 0 || changes_original_size(changes) > room || size > room || !changes_fit(changes, file)) {
            continue;
        }
        uint8_t *made = malloc(size);
        if (made != NULL && changes_apply(changes, file, made)) {
            memcpy(file, made, size);
            zeptar->log(this_mod, "area %d: her %s changed to the %s outfit's", areas[area], kind_names[kind], outfit_folders[worn]);
        } else {
            zeptar->log(this_mod, "area %d: her %s cannot be changed", areas[area], kind_names[kind]);
        }
        free(made);
        return;
    }
}

static void on_textures_loaded(void *file) {
    const int chosen = zeptar->setting(this_mod, "outfit");

    worn = chosen >= 0 && chosen < OUTFITS ? chosen : 0;
    dress(file, TEXTURES);
    textures_loaded(file);
}

static void on_model_loaded(void *file) {
    dress(file, MODEL);
    model_loaded(file);
}

ZT_EXPORT int zt_mod_init(const ZtApi *api, ZtMod *mod) {
    zeptar = api;
    this_mod = mod;
    if (api->major != ZT_API_MAJOR || api->minor < 1 || !read_outfits()) { /* (minor 1: settings) */
        return 0;
    }
    if (!api->hook(mod, "creature_tim_loaded", (void *)on_textures_loaded, (void **)&textures_loaded) ||
        !api->hook(mod, "creature_model_loaded", (void *)on_model_loaded, (void **)&model_loaded)) {
        return 0;
    }
    ready = 1;
    return ZT_API_MAJOR;
}
