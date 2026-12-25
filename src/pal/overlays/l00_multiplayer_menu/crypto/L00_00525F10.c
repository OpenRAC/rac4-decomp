/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, L39_004E9A68.c, func_L39_004E9C10 and func_L39_004E9CD0. */
typedef struct {
    u32 x;
    u32 y;
    u32 entries[256];
} MenuStreamKey;

void func_L00_00525F10(MenuStreamKey *key, u64 length, const u8 *input, u8 *output)
{
    u32 *entries;
    u32 x, y, first, second, index;
    u8 *destination;

    if (length == 0) {
        return;
    }
    entries = key->entries;
    x = (key->x + 1) & 0xFF;
    y = key->y;
    first = entries[x];
    do {
        y = (y + first) & 0xFF;
        second = entries[y];
        entries[x] = second;
        entries[y] = first;
        x = (x + 1) & 0xFF;
        index = (first + second) & 0xFF;
        first = entries[x];
        destination = output++;
        *destination = *input++ ^ entries[index];
    } while (--length);
    key->x = (x - 1) & 0xFF;
    key->y = y;
}

/* Initializes an RC4 key state from a key of the given length. */
void rc4_set_key(MenuStreamKey *state, s32 key_len, const u8 *key_bytes)
{
    u32 value;
    s32 index, offset;
    u32 *entries;
    s32 i;

    entries = state->entries;
    state->x = 0;
    state->y = 0;
    for (i = 0; i < 256; i++) {
        entries[i] = i;
    }
    index = offset = 0;
    for (i = 0; i < 256; i++) {
        value = entries[i];
        offset = (key_bytes[index] + value + offset) & 0xFF;
        if (++index == key_len) {
            index = 0;
        }
        entries[i] = entries[offset];
        entries[offset] = value;
    }
}
