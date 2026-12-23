#include "changes.h"

#include <string.h>

enum { HEADER_BYTES = 32, STEP_BYTES = 12 };

static uint64_t number(const uint8_t *at, int bytes) {
    uint64_t value = 0;

    for (int i = 0; i < bytes; i++) {
        value |= (uint64_t)at[i] << (8 * i);
    }
    return value;
}

static uint64_t hash_of(const uint8_t *data, size_t size) { /* FNV-1a, 64 bits */
    uint64_t hash = 0xCBF29CE484222325ull;

    for (size_t i = 0; i < size; i++) {
        hash = (hash ^ data[i]) * 0x100000001B3ull;
    }
    return hash;
}

size_t changes_original_size(const Changes *changes) { return (size_t)number(changes->bytes + 16, 4); }

size_t changes_result_size(const Changes *changes) { return (size_t)number(changes->bytes + 28, 4); }

int changes_valid(const Changes *changes, size_t most) {
    return changes->size >= HEADER_BYTES && memcmp(changes->bytes, "STDELTA1", 8) == 0 &&
           changes_original_size(changes) <= most && changes_result_size(changes) > 0 && changes_result_size(changes) <= most;
}

int changes_fit(const Changes *changes, const uint8_t *data) {
    return hash_of(data, changes_original_size(changes)) == number(changes->bytes + 8, 8);
}

int changes_apply(const Changes *changes, const uint8_t *data, uint8_t *out) {
    const size_t original = changes_original_size(changes), result = changes_result_size(changes);
    size_t at = HEADER_BYTES, made = 0;

    while (at < changes->size) {
        if (changes->size - at < STEP_BYTES) {
            return 0;
        }
        const size_t place = (size_t)number(changes->bytes + at, 4);
        const size_t copied = (size_t)number(changes->bytes + at + 4, 4);
        const size_t added = (size_t)number(changes->bytes + at + 8, 4);
        at += STEP_BYTES;
        if (place > original || copied > original - place || added > changes->size - at || copied > result - made ||
            added > result - made - copied) {
            return 0;
        }
        memcpy(out + made, data + place, copied);
        made += copied;
        memcpy(out + made, changes->bytes + at, added);
        made += added;
        at += added;
    }
    return made == result && hash_of(out, result) == number(changes->bytes + 20, 8);
}
