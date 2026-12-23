#include "changes.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failed;
#define CHECK(what) ((what) ? (void)0 : (void)(failed++, fprintf(stderr, "line %d: %s\n", __LINE__, #what)))

static uint64_t fnv(const char *text) {
    uint64_t hash = 0xCBF29CE484222325ull;
    for (; *text; text++) hash = (hash ^ (uint8_t)*text) * 0x100000001B3ull;
    return hash;
}
static size_t put(uint8_t *out, size_t at, uint64_t value, int bytes) {
    for (int i = 0; i < bytes; i++) out[at++] = (uint8_t)(value >> (8 * i));
    return at;
}

int main(void) {
    const char *original = "black armour", *result = "black dress"; /* 6 copied, 5 new */
    uint8_t file[64], out[11];
    size_t at = 8;

    memcpy(file, "STDELTA1", 8);
    at = put(file, at, fnv(original), 8), at = put(file, at, 12, 4);
    at = put(file, at, fnv(result), 8), at = put(file, at, 11, 4);
    at = put(file, at, 0, 4), at = put(file, at, 6, 4), at = put(file, at, 5, 4);
    memcpy(file + at, "dress", 5), at += 5;

    Changes changes = {file, at};
    CHECK(changes_valid(&changes, 100) && !changes_valid(&changes, 11));
    CHECK(changes_fit(&changes, (const uint8_t *)original) && !changes_fit(&changes, (const uint8_t *)"black armou!"));
    CHECK(changes_apply(&changes, (const uint8_t *)original, out) && memcmp(out, result, 11) == 0);

    /* cut short anywhere, and any byte wrong: refused, and never read or written past an end (run with the sanitizers) */
    for (size_t size = 0; size < at; size++) {
        uint8_t *cut = malloc(size ? size : 1);
        if (cut == NULL) return 2;
        memcpy(cut, file, size);
        const Changes less = {cut, size};
        CHECK(!changes_valid(&less, 100) || !changes_apply(&less, (const uint8_t *)original, out));
        free(cut);
    }
    for (size_t wrong = 32; wrong < at; wrong++) {
        file[wrong] ^= 0xff;
        CHECK(!changes_apply(&changes, (const uint8_t *)original, out));
        file[wrong] ^= 0xff;
    }
    puts(failed ? "changes: FAILED" : "changes: ok");
    return failed != 0;
}
