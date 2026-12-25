#include "common.h"

extern s32 func_00469C40(u8 *, s32);
extern u8 *D_0023AB20[];
extern s32 D_003DBF10[];

/* Unpacks entry id of a table in the loaded pack into dest and stores its size; an invalid id
   falls back to entry 0. */
void func_004F3390(s32 id, s32 *out_size, s32 dest)
{
    s32 valid = id < 36;
    u8 *base = D_0023AB20[0];
    s32 delta = *(s32 *)(base + 0xC);
    u8 *section = base + delta;
    s32 count = *(s32 *)section;
    s32 **entries = (s32 **)(section + 0x10);
    s32 mapped;
    s32 offset;

    if (valid) {
        mapped = D_003DBF10[id];
        if (mapped != -1 && mapped < count && entries[mapped] != 0) {
            goto selected;
        }
    }
    id = 0;

selected:
    offset = D_003DBF10[id];
    *out_size = func_00469C40(section + (s32)entries[offset], dest);
}
