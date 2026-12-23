/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, L39_004E9A68.c, func_L39_004E9C10 and func_L39_004E9CD0. */
typedef struct {
    u32 x;
    u32 y;
    u32 entries[256];
} MenuStreamKey;

void func_L00_00525AD0(MenuStreamKey *key, s32 length, const u8 *input)
{
    u32 value;
    s32 index, offset;
    u32 *entries;
    s32 i;

    entries = key->entries;
    key->x = 0;
    key->y = 0;
    for (i = 0; i < 256; i++) {
        entries[i] = i;
    }
    index = offset = 0;
    for (i = 0; i < 256; i++) {
        value = entries[i];
        offset = (input[index] + value + offset) & 0xFF;
        if (++index == length) {
            index = 0;
        }
        entries[i] = entries[offset];
        entries[offset] = value;
    }
}
