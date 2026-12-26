/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct CratePvars {
    u8 pad00[0x120];
    vu0_q velocity;
    void *crate_above;
    void *crate_below;
    s32 f138;
    s32 flags;
    u8 pad140[4];
    s32 f144;
    u8 pad148[8];
    s32 min_difficulty;
    u8 pad154[6];
    s16 f15A;
    u8 pad15C[4];
    s32 f160;
    u8 pad164[4];
    s32 f168;
    s32 f16C;
    u8 pad170[0x2C];
    void *repair_drone;
    u8 pad1A0[0x84];
    s32 broken;
    u8 pad228[4];
    u8 f22C;
} CratePvars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xD];
    s16 f2E;
    u8 pad30[4];
    u16 mode_flags;
    u8 pad36[0x76];
    CratePvars *vars;
    u8 padB0[0xC];
    s16 oClass;
    u8 padBE[2];
    vu0_q rot[3];
} Moby;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    void (*fC)(Moby *);
} ClassVtable;

typedef struct {
    u8 pad000[0x301];
    u8 f301;
    u8 pad302[2];
} Entry;

extern s32 current_level;
extern s32 game_difficulty;
extern s32 D_0021E878;
extern Entry level_progress[];
extern u8 collision_hit_point[];
extern ClassVtable *class_vtable_get(s32, s32, s32);
extern void moby_delete(Moby *);
extern void moby_pool_release(Moby *);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern s32 func_004776D8(void *);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern void matrix_turn_half_away(vu0_q *, vu0_q, vu0_q *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern Moby *repair_drone_spawn(Moby *, s32);
extern void crate_stack_settle(Moby *);

static __inline__ vu0_q along_up(vu0_q *m, f32 length) {
    return vu0_resize_copy(m[2], length);
}

/* Sets up a crate: removes it when its reward is already taken or it belongs to an older visit,
   else gives it a random turn, drops it onto the ground under custom gravity, settles its stack
   and applies class values. Returns 1 if it stays. */
s32 crate_init(Moby *moby) {
    CratePvars *pvars = moby->vars;
    vu0_q first[3];
    vu0_q start;
    vu0_q end;

    if (moby->oClass == 0x1F7 && pvars->f22C && ((level_progress + (current_level - 1) % 20)->f301 >> pvars->f22C & 1)) {
        ClassVtable *hook = class_vtable_get(0x2682, 0, 0x28);

        if (hook && hook->fC) {
            hook->fC(moby);
        }
        moby_delete(moby);
        return 0;
    }
    if (game_difficulty < pvars->min_difficulty) {
        moby_delete(moby);
        return 0;
    }
    if (pvars->broken) {
        moby->f2E = 0x7F80;
        moby->state = 7;
        moby_pool_release(moby);
        return 0;
    }
    pvars->f168 = rand_int(0xF0, 0x168);
    if (rand_below(2)) {
        pvars->f16C = -1;
    } else {
        pvars->f16C = 1;
    }
    if (pvars->crate_above && !func_004776D8(pvars->crate_above)) {
        pvars->crate_above = 0;
    }
    if (pvars->crate_below && !func_004776D8(pvars->crate_below)) {
        pvars->crate_below = 0;
    }
    qzero_r(&pvars->velocity);
    moby->state = 1;
    pvars->f138 = 0;
    if (moby->oClass == 0x1FF) {
        pvars->f144++;
    }
    if (D_0021E878) {
        moby->mode_flags |= 0x100;
        matrix_turn_half_away(moby->rot, gravity_get_direction(moby->pos, 0), first);
        start = along_up(moby->rot, 0.5f);
        end = along_up(moby->rot, -4.0f);
        end = vu0_add_xyz(end, moby->pos);
        start = vu0_add_xyz(start, moby->pos);
        if (coll_test_line(&start, &end, 2, moby, 0)) {
            vu0_q next[3];

            moby->pos = *(vu0_q *)collision_hit_point;
            matrix_turn_half_away(moby->rot, gravity_get_direction(moby->pos, 0), next);
        }
        pvars->f160 = 1;
    }
    if (pvars->f160 == 0) {
        pvars->flags |= 0x14;
        if (((u8)pvars->flags ^ 1) & 1) {
            crate_stack_settle(moby);
        }
    }
    pvars->repair_drone = 0;
    if (moby->oClass == 0x1FF) {
        pvars->f15A = 0x64;
    } else if (moby->oClass == 0x1F5) {
        pvars->repair_drone = repair_drone_spawn(moby, 0);
    }
    return 1;
}
