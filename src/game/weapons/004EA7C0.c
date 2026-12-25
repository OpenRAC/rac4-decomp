#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct Rec20 {
    u128 v0;
    f32 f10;
    f32 f14;
    f32 f18;
    void *f1C;
} Rec20;

extern u128 func_0047ACC0(u128, s32, void *);
extern void *local_hero_get(s32);
extern s32 is_online_game;
extern Rec20 D_00326A60[];

/* Takes a free projectile path slot of 128 for a moby, storing three factors and the gravity
   direction at its position; returns the slot or -1. */
s32 func_004EA7C0(void *moby, u128 *position, void *hero, f32 x, f32 y, f32 z) {
    Rec20 *path;
    s32 i;
    u128 v;

    if (hero == NULL) {
        hero = local_hero_get(0);
    }
    for (i = 0; i < 0x80; i++) {
        if (D_00326A60[i].f1C == NULL) {
            if (position != NULL) {
                v = *position;
            } else {
                v = *(u128 *)((u8 *)moby + 0x10);
            }
            path = &D_00326A60[i];
            path->f1C = moby;
            path->f10 = x;
            path->f14 = y;
            path->f18 = z;
            if (is_online_game == 0 && *(s16 *)((u8 *)hero + 0x2F8) != 0) {
                path->v0 = *(u128 *)(*(u8 **)((u8 *)hero + 0x2EF0) + 0xE0);
            } else {
                path->v0 = func_0047ACC0(v, 1, hero);
            }
            return i;
        }
    }
    return -1;
}
