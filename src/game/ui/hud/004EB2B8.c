/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x10];
    u8 alpha;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x98 - 0x36];
    s32 f98;
} Moby;

typedef struct {
    u8 pad00[0xB8];
    Moby *parts[4];
} Menu;

extern Menu D_00327A60;
extern void func_004EAF58(Moby *, s32);

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Puts one object, or the menu's four without one, back at the start: far away and hidden. */
void func_004EB2B8(Moby *only_moby) {
    s32 count = only_moby != 0 ? 1 : 4;
    s32 i;

    for (i = 0; i < count; i++) {
        Moby *moby = only_moby;

        if (moby == 0) {
            moby = D_00327A60.parts[i];
        }
        func_004EAF58(moby, 0x3EF);
        moby->position = vu0_set_xyz(moby->position, join(vu0_pair_const_q(0x40A00000, 0x40A00000), vu0_pair_const_q(0x40A00000, 0)));
        moby->flags |= 0x43;
        moby->f98 = 0;
        moby->alpha = 0xFF;
    }
}
