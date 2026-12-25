#include "common.h"

extern void *func_006AA550(void *, void *, void *);
extern void *func_L00_006A99B0(void *);
extern s32 D_0021DB4C;
extern s32 D_002204A0;
extern s32 D_002204A8;
extern s32 D_002204B0;

/* Drops the hero's references to deleted mobys, then records the network id of what the hero is
   targeting: another hero, a matching guber of class 0x253A, or a null id. */
void func_L00_007029A0(u8 *hero) {
    u8 *moby;
    u8 *target_hero;
    u8 *guber;
    u8 *r;
    s32 key;
    struct { u8 b; } active;

    moby = *(u8 **)(hero + 0x1848);
    if (moby == 0 || moby[0x20] == 0xFE || moby[0x20] == 0xFD) {
        *(u8 **)(hero + 0x1848) = 0;
    }
    moby = *(u8 **)(hero + 0x2DEC);
    if (moby == 0 || moby[0x20] == 0xFE || moby[0x20] == 0xFD) {
        *(u8 **)(hero + 0x2DEC) = 0;
    }
    moby = *(u8 **)(hero + 0x5F0);
    if (moby == 0 || moby[0x20] == 0xFE || moby[0x20] == 0xFD) {
        *(u8 **)(hero + 0x5F0) = 0;
    }
    target_hero = func_L00_006A99B0(*(void **)(hero + 0x1848));
    active.b = 0;
    if (target_hero != 0) {
        if (*(s32 *)(target_hero + 0x25CC) != 0x9B) {
            r = *(u8 **)(target_hero + 0x2F28);
            if (r != 0) {
                active.b = *(s32 *)(r + 4) != 0;
            }
        }
    }
    if (active.b != 0) {
        *(s32 *)(*(u8 **)(*(u8 **)(hero + 0x2F28) + 4) + 0x50) =
            *(s32 *)(*(u8 **)(*(u8 **)(target_hero + 0x2F28) + 4) + 0x38) ^ D_0021DB4C;
    } else {
        guber = ((void *(*)(void *))func_006AA550)(*(void **)(hero + 0x1848));
        if (guber != 0 &&
            ((u32)(*(s32 *)guber & D_002204A8) >> D_002204A0) == 6 &&
            ((u8 *(*)(void *))*(void **)(*(u8 **)(guber + 0x14) + 0x10))(guber) != 0 &&
            *(s16 *)(((u8 *(*)(void *))*(void **)(*(u8 **)(guber + 0x14) + 0x10))(guber) + 0xBC) == 0x253A) {
            *(s32 *)(*(u8 **)(*(u8 **)(hero + 0x2F28) + 4) + 0x50) = *(s32 *)guber ^ D_0021DB4C;
        } else {
            key = D_0021DB4C;
            *(s32 *)(*(u8 **)(*(u8 **)(hero + 0x2F28) + 4) + 0x50) = D_002204B0 ^ key;
        }
    }
}
