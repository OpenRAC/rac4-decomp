#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Type1 {
    u8 pad0[0x7E0];
    void *f7E0[2];
    u8 pad7E8[0x7FC - 0x7E8];
    s32 f7FC;
    u8 pad800[0x2318 - 0x800];
    s32 f2318;
    u8 pad231C[0x25CC - 0x231C];
    s32 f25CC;
    u8 pad25D0[0x2EF0 - 0x25D0];
    u8 *f2EF0;
} Type1;

extern s32 D_002206C0__pal[2];
void *moby_add_anim_layer(void *, s32, s32, s32, f32, s32, s32);

/* Adds the animation layer for one of the hero's two slots if it has none, choosing the sequence
   by the weapon held and a short blend for some states and animations. */
void hero_add_weapon_anim_layer(Type1 *p, s32 i, s32 arg2, s32 id, s32 arg4, s32 arg5) {
    s32 count;
    u8 *o;
    s32 mode;
    s32 cls;

    mode = p->f2318;
    if (p->f7E0[i] == 0) {
        if (mode != 0xF || i == 0) {
            count = 10;
            if (p->f25CC == 0x7D || p->f25CC == 3) {
                count = 1;
            }
            o = p->f2EF0;
            if ((u8)(o[0x54] - 0xC) <= 6) {
                count = 1;
            }
            if (p->f2318 == 0x10) {
                count = 1;
            }
            if (p->f2318 == 5) {
                id = 0x42;
                cls = *(s32 *)(*(u8 **)(o + 0x24) + 0x150);
            } else if (p->f2318 == 3) {
                id = 0x44;
                cls = *(s32 *)(*(u8 **)(o + 0x24) + 0x158);
            } else if (p->f2318 == 2) {
                id = 0x40;
                cls = *(s32 *)(*(u8 **)(o + 0x24) + 0x148);
            } else if (p->f2318 == 0xF) {
                id = 0x2E;
                cls = *(s32 *)(*(u8 **)(o + 0x24) + 0x100);
            } else if (p->f2318 == 4 || p->f2318 == 10 || p->f2318 == 13) {
                id = 0x44;
                cls = *(s32 *)(*(u8 **)(o + 0x24) + 0x158);
            } else {
                cls = *(s32 *)(*(u8 **)(o + 0x24) + 0x180);
            }
            p->f7E0[i] = moby_add_anim_layer(p->f2EF0, cls, id, count, arg4, D_002206C0__pal[i], 0xFF);
            if (i == 1 || p->f2318 == 0xF) {
                p->f7FC = p->f2318;
            }
        }
    }
}
