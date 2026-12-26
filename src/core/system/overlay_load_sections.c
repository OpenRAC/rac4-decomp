#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 current_level;

/* Loads a chain of 16-byte-headed records (destination, size, unused word, key), copying each
   payload to its destination while the key matches the first one. While `current_level` is 1 to 39
   only payloads below 'limit' are copied. Returns the key, probably the program's entry point. */
s32 overlay_load_sections(u8 *data, u32 limit) {
    u8 *record;
    s32 key = 0;
    u8 *dest;
    u8 *end;
    u8 *end2;
    u8 *p;
    u8 *s;
    s32 size;

    while (record = data, data = record + 0x10, dest = *(u8 **)record, s = data,
           key == 0 ? (key = *(s32 *)(record + 0xC), 1) : key == *(s32 *)(record + 0xC)) {
        size = *(s32 *)(record + 4);
        if ((u32)(current_level - 1) >= 0x27 || ((u32)dest < limit && (u32)(dest + size) < limit)) {
            if (size != 0) {
                if ((size & 7) == 0 && ((u32)data & 7) == 0 && ((u32)dest & 7) == 0) {
                    end = dest + size;
                    p = dest;
                    s = data;
                    while (p != end) {
                        *(u64 *)p = *(u64 *)s;
                        p += 8;
                        s += 8;
                    }
                } else if ((size & 3) == 0 && ((u32)data & 3) == 0 && ((u32)dest & 3) == 0) {
                    end2 = dest + size;
                    while (dest != end2) {
                        *(s32 *)dest = *(s32 *)s;
                        dest += 4;
                        s += 4;
                    }
                } else {
                    end = dest + size;
                    p = dest;
                    s = data;
                    while (p != end) {
                        *p = *s;
                        p++;
                        s++;
                    }
                }
            }
        }
        data += (*(s32 *)(record + 4) + 3) & ~3;
    }
    return key;
}
