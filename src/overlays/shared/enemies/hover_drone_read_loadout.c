#include "common.h"
#include "names/levels.h"

/* Sets the drone's capability bytes from its six weapon type bytes at vars+0x47C: type 1, 5 and
   9 set vars+0x60F, 0x60D and 0x60C, and type 6 clears 0x610. */
void hover_drone_read_loadout(u8 *moby) {
    u8 *vars;
    u8 *slot;
    s32 i;
    u8 one;
    s32 five, compareOne, six, nine;

    vars = *(u8 **)(moby + 0xAC);
    vars[0x610] = 1;
    vars[0x60D] = 0;
    vars[0x60F] = 0;
    vars[0x60C] = 0;
    five = 5;
    compareOne = 1;
    six = 6;
    nine = 9;
    one = 1;
    slot = vars + 0x47C;
    for (i = 0; i < 6; i++) {
        s32 value;

        if (*slot == 0) {
            goto next;
        }
        value = *slot;
        if (value == five) {
            goto matchFive;
        }
        if (value < 6) {
            if (value == compareOne) {
                vars[0x60F] = value;
            }
            goto next;
        }
        if (value != six) {
            if (value == nine) {
                vars[0x60C] = one;
            }
        } else {
            vars[0x610] = 0;
        }
        goto next;
    matchFive:
        vars[0x60D] = one;
    next:
        slot++;
    }
}
