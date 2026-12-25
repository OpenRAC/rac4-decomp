/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    union { u16 flags; struct { u8 low; u8 code; } b; } h;
    u16 value[4];
} Key;

/* Binary searches the key table for a key code and returns its character, choosing the column
   from shift (bit 0), caps lock (bit 1) and AltGr (bit 3). Returns the code with bit 31 set when
   not found, also bit 30 when the key needs num lock (bit 2). */
s32 usb_keyboard_lookup_char(u8 key_code, u32 modifiers, Key *table, s32 count) {
    u32 failed = 0x80000000;
    s32 low = 0;
    s32 high = count - 1;
    s32 middle;
    s32 mode;
    s32 zero = 0;

    while (low <= high) {
        s32 num_lock = (modifiers >> 2) & 1;
        s32 alt_gr = (modifiers >> 3) & 1;
        s32 shift = modifiers & 1;
        s32 caps_lock = (modifiers >> 1) & 1;

        middle = (low + high) / 2;
        if (key_code < table[middle].h.b.code) {
            high = middle - 1;
        } else if (table[middle].h.b.code < key_code) {
            low = middle + 1;
        } else {
            if (table[middle].h.flags & 2) {
                if (!num_lock) {
                    failed |= 0x40000000;
                    break;
                }
            }
            mode = shift ? 3 : 2;
            if (!alt_gr) {
                mode = shift ? 1 : zero;
                if (caps_lock) {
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
    return key_code | failed;
}
