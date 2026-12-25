/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad00[0xC];
    u32 f0C;
    u16 f10;
} Unk1ED8528;

/* Returns the index of the lowest pending field at or after the cursor position and moves the
   position there; 0xFFFF when none is left. */
u32 func_01ED8528(Unk1ED8528 *cursor) {
    u16 bit;
    u32 mask;
    if (cursor == NULL) {
        return 0xFFFF;
    }
    bit = cursor->f10;
    mask = cursor->f0C;
    while (bit < 0x20) {
        u32 v1 = mask >> bit;
        if (v1 & 1) {
            cursor->f10 = bit;
            return bit;
        }
        if (v1 == 0) {
            return 0xFFFF;
        }
        bit++;
    }
    cursor->f10 = -1;
    return 0xFFFF;
}
