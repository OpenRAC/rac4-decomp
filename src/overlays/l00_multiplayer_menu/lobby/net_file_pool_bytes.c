#include "common.h"
#include "names/levels.h"

/* Returns how many bytes a file request pool needs from the given address: a 16-byte header
   rounded up to 4, the 0xD8-byte records, and rounding again. */
s32 net_file_pool_bytes(s32 base, s32 count) {
    u32 align;
    u32 temp_hi;
    u32 end;
    u32 records;

    align = 4;
    records = base + 0x10;
    temp_hi = records % align;
    if (temp_hi != 0) {
        records += align - temp_hi;
    }
    end = (count * 0xD8) + records;
    temp_hi = end % align;
    if (temp_hi != 0) {
        end += align - temp_hi;
    }
    return end - base;
}
