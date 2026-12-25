/* cflags: -O2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Shape;

typedef struct {
    u8 pad0[0x24];
    Shape *shape;
    u8 pad28[0x98 - 0x28];
    s32 f98;
    u8 pad9C[0xBC - 0x9C];
    s16 type;
} Moby;

typedef struct {
    u8 pad0[0x2B0];
    void *f2B0;
} Holder;

typedef struct {
    u8 pad0[0x2EF0];
    Moby *moby;
    Holder *holder;
} Player;

typedef struct {
    u8 pad0[0x2C];
    s16 f2C;
    u8 pad2E[0x3E - 0x2E];
    u8 f3E;
    u8 pad3F[0x70 - 0x3F];
    f32 f70[1];
} Vars;

typedef struct {
    u8 pad0[0x74];
    s32 f74;
} Link;

extern Player *hero_pointers[];
extern void *coll_hit_moby[];
extern Link *func_00476690(void *);
extern vu0_q moby_random_volume_point(Moby *, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);

/* A share kept within 0 and 100. */
static __inline__ f32 within(f32 share) {
    share = share < 100.0f ? share : 100.0f;
    return share > 0.0f ? share : 0.0f;
}

/* Brings the share of one watcher up to date: it grows while the way to the moby is free or the moby is the
 * player's own, falls otherwise, and is kept within 0 and 100. */
void func_L01_005A1958(Vars *vars, Moby *moby, s32 index, vu0_q from, s32 count) {
    vu0_q end;
    s32 hidden;
    s32 seen = 0;
    s32 own;
    f32 idle;

    end = moby_random_volume_point(moby, func_00476690(moby)->f74);
    hidden = moby->f98 != 0;
    moby->f98 = 0;
    if (vars->f2C != 0 || !coll_test_line(&from, &end, 2, 0, 0)) {
        seen = 1;
    }
    own = seen;
    if (hidden) {
        moby->f98 = moby->shape->f10;
    }
    idle = 0.0f;
    if (!own && moby->type == 0x23F7) {
        Player *found = NULL;
        Player *player;
        s32 i;

        for (i = 0, player = hero_pointers[0]; i < 10; i++, player = hero_pointers[i]) {
            if (player != NULL && player->moby == moby) {
                found = player;
                break;
            }
        }
        if (found->holder != NULL && found->holder->f2B0 == coll_hit_moby[0]) {
            own = 1;
        }
    }
    vars->f70[index] *= (f32)(vars->f3E - 1) / (f32)vars->f3E;
    vars->f70[index] += count * (own ? 100.0f / vars->f3E : idle);
    vars->f70[index] = within(vars->f70[index]);
}
