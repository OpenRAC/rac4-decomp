/* cflags: -O2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    s32 collision;
} MobyClass;

typedef struct {
    u8 pad0[0x24];
    MobyClass *shape;
    u8 pad28[0x98 - 0x28];
    s32 collision;
    u8 pad9C[0xBC - 0x9C];
    s16 type;
} Moby;

typedef struct {
    u8 pad0[0x2B0];
    void *f2B0;
} Vehicle;

typedef struct {
    u8 pad0[0x2EF0];
    Moby *moby;
    Vehicle *holder;
} Player;

typedef struct {
    u8 pad0[0x2C];
    s16 f2C;
    u8 pad2E[0x3E - 0x2E];
    u8 share_window;
    u8 pad3F[0x70 - 0x3F];
    f32 shares[1];
} TargetList;

typedef struct {
    u8 pad0[0x74];
    s32 f74;
} DamageVars;

extern Player *hero_pointers[];
extern void *coll_hit_moby[];
extern DamageVars *moby_get_damage_vars(void *);
extern vu0_q moby_random_volume_point(Moby *, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);

/* A share kept within 0 and 100. */
static __inline__ f32 within(f32 share) {
    share = share < 100.0f ? share : 100.0f;
    return share > 0.0f ? share : 0.0f;
}

/* Brings the share of one watcher up to date: it grows while the way to the moby is free or the moby is the
 * player's own, falls otherwise, and is kept within 0 and 100. */
void target_update_watch_share(TargetList *vars, Moby *moby, s32 index, vu0_q from, s32 count) {
    vu0_q end;
    s32 hidden;
    s32 seen = 0;
    s32 own;
    f32 idle;

    end = moby_random_volume_point(moby, moby_get_damage_vars(moby)->f74);
    hidden = moby->collision != 0;
    moby->collision = 0;
    if (vars->f2C != 0 || !coll_test_line(&from, &end, 2, 0, 0)) {
        seen = 1;
    }
    own = seen;
    if (hidden) {
        moby->collision = moby->shape->collision;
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
    vars->shares[index] *= (f32)(vars->share_window - 1) / (f32)vars->share_window;
    vars->shares[index] += count * (own ? 100.0f / vars->share_window : idle);
    vars->shares[index] = within(vars->shares[index]);
}
