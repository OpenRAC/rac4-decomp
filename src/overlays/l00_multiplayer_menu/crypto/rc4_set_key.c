/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, L39_004E9A68.c, func_L39_004E9C10 and func_L39_004E9CD0. */
typedef struct {
    u32 x;
    u32 y;
    u32 entries[256];
} MenuStreamKey;

/* Initializes an RC4 key state from a key of the given length. */
void rc4_set_key(MenuStreamKey *state, s32 key_len, const u8 *key_bytes)
{
    u32 entry;
    s32 index, swap_index;
    u32 *table;
    s32 i;

    table = state->entries;
    state->x = 0;
    state->y = 0;
    for (i = 0; i < 256; i++) {
        table[i] = i;
    }
    index = swap_index = 0;
    for (i = 0; i < 256; i++) {
        entry = table[i];
        swap_index = (key_bytes[index] + entry + swap_index) & 0xFF;
        if (++index == key_len) {
            index = 0;
        }
        table[i] = table[swap_index];
        table[swap_index] = entry;
    }
}
