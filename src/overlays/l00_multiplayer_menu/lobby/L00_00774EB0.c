#include "common.h"
/* Ported from rac3-decomp's func_L39_006D8EF0 (src/levels/39_multiplayer_menu/L39_006D8E90.c, GPL-3.0), the same code in both games. */

s32 func_0015DB80(s32, s32);
void *func_L00_00779218(void *arg0);
/* Aligns the address up to 4, allocates the 0x184-byte connection object from it and initializes
   it. */
void *func_L00_00774EB0(u32 address) {
    u32 align = 4;
    u32 aligned = address;
    u32 rem = address % align;
    void *object;
    if (rem != 0) {
        aligned = address + (align - rem);
    }
    object = (void *) func_0015DB80(0x184, (s32) aligned);
    return func_L00_00779218(object);
}
