/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    union { u16 flags; struct { u8 low; u8 code; } b; } h;
    u16 value[4];
} Key;

/* Binary searches the key table for a character and returns its code in the requested mode, or the character with a failure flag. */
s32 func_001550F8(u8 key, u32 modifiers, Key *table, s32 count) {
    u32 failed = 0x80000000;
    s32 low = 0;
    s32 high = count - 1;
    s32 middle;
    s32 mode;
    s32 plain = 0;

    while (low <= high) {
        s32 b2 = (modifiers >> 2) & 1;
        s32 b3 = (modifiers >> 3) & 1;
        s32 b0 = modifiers & 1;
        s32 b1 = (modifiers >> 1) & 1;

        middle = (low + high) / 2;
        if (key < table[middle].h.b.code) {
            high = middle - 1;
        } else if (table[middle].h.b.code < key) {
            low = middle + 1;
        } else {
            if (table[middle].h.flags & 2) {
                if (!b2) {
                    failed |= 0x40000000;
                    break;
                }
            }
            mode = b0 ? 3 : 2;
            if (!b3) {
                mode = b0 ? 1 : plain;
                if (b1) {
                    mode ^= table[middle].h.flags & 1;
                }
            }
            switch (mode) {
            case 1:
                return table[middle].value[1];
            case 2:
                return table[middle].value[2];
            case 3:
                return table[middle].value[3];
            case 0:
            default:
                return table[middle].value[0];
            }
        }
    }
    return key | failed;
}
