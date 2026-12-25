#include "common.h"

/* Returns 1 when the entry's flag at 0x20 is 0xF and the linked object's byte 0x460 is clear. */
s64 func_L01_003D7858(u8 *moby) {
    s64 result = 0;
    if ((*(u8 **)(moby + 0xAC))[0x460] == 0) {
        s32 t = (moby[0x20] == 0xF);
        result = t;
    }
    return result;
}
