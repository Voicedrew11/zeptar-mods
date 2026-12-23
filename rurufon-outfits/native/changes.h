/* A file of changes (.delta), as Zeptar's --mod-changes writes it: what differs from a file of the player's own disc.
 * Little-endian: "STDELTA1", u64 hash and u32 size of the original, u64 hash and u32 size of the result, then steps to the
 * end: u32 place and u32 length to copy from the original, u32 length of new bytes, those bytes. */
#ifndef CHANGES_H
#define CHANGES_H

#include <stddef.h>
#include <stdint.h>

/* `bytes` belongs to whoever filled it in, and has to outlive its use here */
typedef struct {
    const uint8_t *bytes;
    size_t size;
} Changes;

/* Whether the header can be read and names sizes of at most `most` bytes, the result's not 0 */
int changes_valid(const Changes *changes, size_t most);
size_t changes_original_size(const Changes *changes);
size_t changes_result_size(const Changes *changes);
/* 1 when `data`, of changes_original_size bytes, is the file they were made from */
int changes_fit(const Changes *changes, const uint8_t *data);
/* Writes changes_result_size bytes to `out`, which is not `data`. 1 when done, 0 when the file is damaged (`out` is then
 * not to be used). Only for changes that fit `data`. */
int changes_apply(const Changes *changes, const uint8_t *data, uint8_t *out);

#endif
