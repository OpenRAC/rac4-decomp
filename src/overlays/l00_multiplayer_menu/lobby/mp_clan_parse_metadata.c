#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_sscanf(void *, const char *, ...);
extern u8 mp_clan_metadata_format[];

// Scan three consecutive eight-byte input slots into matching unsigned-word outputs.
// Preserve the existing 32-bit address-word interface (sibling of `mp_clan_format_metadata`).
void mp_clan_parse_metadata(s32 dest, s32 values) {
    s32 value_ptr = values;
    s32 out = dest;
    u32 count = 0;
    do {
        count += 1;
        libc_sscanf((void *)out, (const char *)mp_clan_metadata_format, (u32 *)value_ptr);
        value_ptr += 4;
        out += 8;
    } while (count < 3U);
}
