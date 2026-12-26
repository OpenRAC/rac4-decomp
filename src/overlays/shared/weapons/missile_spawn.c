/* cflags: @divpad -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 fD0[8];
    u8 fD8;
    u8 padD9[3];
    s32 fDC;
    u8 padE0[0x30];
} Trail;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    s32 launcher_joint;
    s16 flight_frames;
    s16 f12;
    s32 progress;
    f32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    f32 f28;
    f32 f2C;
    s32 f30;
    f32 f34;
    f32 progress_step;
    s32 kind;
    s32 f40;
    s32 f44;
    u8 pad48[4];
    u8 f4C[2];
    u8 f4E;
    u8 pad4F[0x58 - 0x4F];
    struct Moby *launcher;
    u8 pad5C[0x70 - 0x5C];
    f32 f70;
    u8 pad74[0x80 - 0x74];
    vu0_q local_offset;
    vu0_q f90;
    vu0_q fA0;
    vu0_q fB0;
    vu0_q fC0;
    Trail fD0[2];
} MissileVars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x30 - 0x20];
    u8 f30;
    u8 f31;
    s16 f32_;
    u16 mode_flags;
    u8 pad36[0xAC - 0x36];
    MissileVars *pvars;
    u8 padB0[0xB8 - 0xB0];
    struct Moby *parent;
} Moby;

typedef struct {
    u8 pad0[0x30C];
    s32 f30C;
    u8 pad310[0x2EF0 - 0x310];
    Moby *moby;
} Player;

extern s32 draw_camera;
extern Player *hero_pointers[];
extern u8 missile_ribbon_style[];
extern void effect_pieces_randomize_motion(s32 *, void *, s32, u8 *, s32);
extern Moby *moby_spawn(s32, s32);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern void moby_set_state(Moby *, s32, s32);
extern Player *func_0053CC88(Moby *);
extern void missile_set_color(Moby *, s32);

/* A real division under -ffast-math. */
static __inline__ f32 share_of(f32 a, f32 b) {
    return a / b;
}

/* Spawns a beam from a joint of its owner: tip and width come from the caller, the start point is the tip carried by the
   joint's matrix. Returns the new object, or 0 when there is none. */
Moby *missile_spawn(Moby *owner, s32 kind, s32 joint, vu0_q *tip, vu0_q *way, s32 player, s32 color, f32 f4, f32 f0,
                        f32 f8, f32 low, f32 high) {
    Moby *moby;
    MissileVars *vars;
    vu0_q rows[4];
    vu0_q start[1];
    u8 *trail;
    f32 ratio;
    s32 i;

    moby = moby_spawn(0x2052, 0x150);
    if (moby == NULL) {
        return NULL;
    }
    vars = moby->pvars;
    moby->f30 = 0xFF;
    moby->f32_ = 0xFF;
    moby->f31 = 1;
    moby->mode_flags |= 0x41;
    if (player >= 0) {
        moby->parent = hero_pointers[player]->moby;
    } else {
        moby->parent = NULL;
    }
    vars->f24 = player;
    vars->f20 = color;
    {
        Player *holder;

    holder = func_0053CC88(owner);
    if (holder != NULL) {
        missile_set_color(moby, holder->f30C);
    } else {
        missile_set_color(moby, 1);
    }
    }
    vars->f0 = f0;
    vars->f18 = 0.01f;
    vars->f4 = f4;
    vars->launcher = owner;
    vars->flight_frames = 0;
    vars->f12 = 0;
    vars->launcher_joint = joint;
    vars->f8 = f8;
    vars->progress = 0;
    vars->local_offset = *tip;
    vars->local_offset = vu0_set_w(vars->local_offset, vu0_w_bits(0));
    vars->f90 = *way;
    vars->kind = kind;
    qzero(&vars->fC0);
    vars->f28 = (f8 - 10.0f) * -0.08f + 2.0f;
    vars->f2C = share_of(f8, 10.0f);
    moby_joint_world_matrix(owner, joint, rows);
    moby->position = rows[3];
    vars->fB0 = rows[3];
    start[0] = vu0_turn4(vars->local_offset, rows);
    vars->fA0 = start[0];
    vars->f40 = 0;
    vars->f44 = 0;
    vars->f30 = 0;
    ratio = vars->f0 / vars->f8;
    vars->f34 = low + high;
    vars->f70 = -1.0f;
    vars->progress_step = ratio < 1.0f ? ratio : 1.0f;
    moby_set_state(moby, 1, -1);
    effect_pieces_randomize_motion(&draw_camera, vars->fD0, 2, missile_ribbon_style, 1);
    for (i = 0, trail = (u8 *)vars; i < 2; i++) {
        vars->f4C[i] = 0;
        trail[0xD8] = 0;
        *(s32 *)(trail + 0xDC) = 0;
        trail += 0x40;
    }
    vars->f4E = 0;
    return moby;
}
