#include "common.h"

extern u8 D_001D2200[][0x80];
u16 D_0021FCC4 = 0;

/* Gives an entry of the table the next running number (0 to 1022) and returns the handle made of the number and
 * the index; -1 for no entry. */
s16 func_004DFEC8(s32 index) {
    u16 serial;
    u16 *slot;

    if (index == -1) {
        return -1;
    }
    serial = D_0021FCC4;
    D_0021FCC4 = serial + 1;
    slot = (u16 *)D_001D2200[index];
    slot[0x318 / 2] = serial;
    D_0021FCC4 = D_0021FCC4 % 0x3FF;
    return index | (serial << 6);
}
