#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006D8F58 (src/levels/39_multiplayer_menu/L39_006D8E90.c, GPL-3.0), the same code in both games. */

s32 placement_new(s32, s32);
void *mp_buddies_initialize(void *arg0);
/* Aligns the address up to 4, allocates the 0x48-byte buddy object from it and initializes it. */
void *mp_lobby_make_buddy(u32 address) {
    u32 align = 4;
    u32 aligned = address;
    u32 rem = address % align;
    void *object;
    if (rem != 0) {
        aligned = address + (align - rem);
    }
    object = (void *) placement_new(0x48, (s32) aligned);
    return mp_buddies_initialize(object);
}
