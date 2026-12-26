#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006D8EF0 (src/levels/39_multiplayer_menu/L39_006D8E90.c, GPL-3.0), the same code in both games. */

s32 placement_new(s32, s32);
void *mp_ignore_initialize(void *arg0);
/* Aligns the address up to 4, allocates the 0x50-byte ignore object from it and initializes it. */
void *mp_lobby_make_ignore(u32 address) {
    u32 align = 4;
    u32 aligned = address;
    u32 rem = address % align;
    void *object;
    if (rem != 0) {
        aligned = address + (align - rem);
    }
    object = (void *) placement_new(0x50, (s32) aligned);
    return mp_ignore_initialize(object);
}
