#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void libc_sprintf(s32, void *, s32);
extern u8 mp_clan_metadata_format[];

// Run `libc_sprintf` for three consecutive 8-byte slots of dest with `mp_clan_metadata_format`
// and the values at the matching words, then terminate the buffer.
void mp_clan_format_metadata(s32 dest, s32 values) {
    s32 value_ptr = values;
    s32 out = dest;
    u32 count = 0;
    do {
        count += 1;
        libc_sprintf(out, mp_clan_metadata_format, *(s32 *)value_ptr);
        value_ptr += 4;
        out += 8;
    } while (count < 3U);
    *(u8 *)(count * 8 + dest) = 0;
}
