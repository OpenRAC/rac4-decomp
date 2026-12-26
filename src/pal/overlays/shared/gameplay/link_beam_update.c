/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x18];
    s32 f18;
} Link;

typedef struct {
    u8 pad00[0x68];
    s32 home_cuboid;
    s32 far_cuboid;
    Link *f70;
    s32 watched_mobys[4];
    u8 pad84[0xC];
    f32 progress;
    s32 follow_hero;
    u8 pad98[0x48];
    vu0_q position;
} LinkBeamVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u64 f30;
    u8 pad38[0x60];
    s32 collision;
    u8 pad9C[0x10];
    LinkBeamVars *vars;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF[0x41];
} Moby;

typedef struct {
    u8 pad00[0x30];
    vu0_q position;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
} Hero;

extern s32 game_frame_count;
extern s32 current_level;
extern Hero *current_hero;
extern Moby *D_002214F4;
extern Cuboid *level_cuboids_l01;

extern void func_00474368(Moby *, s32, s32);
extern f32 math_approach(f32 *, f32, f32);
extern void link_beam_stretch(Moby *);
extern void link_beam_init(Moby *);
extern void link_beam_reset_link(Moby *);
extern s32 link_beam_is_attached(Moby *);
extern s32 moby_disable_interaction(Moby *);
extern s32 moby_enable_interaction(Moby *);

/* 1 the first time it is asked in a state. */
static __inline__ s32 state_begins(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* The square of the distance of two points on the ground. */
static __inline__ f32 square_distance(vu0_q from, vu0_q to) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_xy(vu0_square(vu0_sub_xyz(from, to)));

    saved[0] = sum;
    return vu0_read_x(sum);

}

static __inline__ s32 less(f32 a, f32 b) {
    return a < b;
}

/* Runs a beam that stretches from the object it is attached to toward a point: idle, extending,
   fully out and retracting. While idle it periodically enables or disables itself as a target,
   probably, from its listed mobys and the hero's side. */
void link_beam_update(Moby *moby) {
    LinkBeamVars *vars = moby->vars;

    if (current_level == 0x336) {
        return;
    }
    if (moby->state == 0) {
        link_beam_init(moby);
    }
    switch (moby->state) {
    case 1:
        if (state_begins(moby)) {
            moby_disable_interaction(moby);
            link_beam_reset_link(moby);
            link_beam_stretch(moby);
        }
        if ((game_frame_count & 0x1F) == (((s32)moby >> 8) & 0x1F)) {
            s32 wanted = 0;
            s32 follow_hero = vars->follow_hero;
            s32 i;

            for (i = 0; i < 4; i++) {
                if (vars->watched_mobys[i] != -1) {
                    Moby *other = (Moby *)((vars->watched_mobys[i] << 8) + (s32)D_002214F4);

                    if (other->state != 0xFE) {
                        if (other->state != 0xFD && ((other->f30 & 0x104100000000) != 0x4100000000 || other->collision != 0)) {
                            wanted = 1;
                        }
                    }
                }
            }
            if (follow_hero != 0) {
                if (less(square_distance(current_hero->position, level_cuboids_l01[vars->far_cuboid].position),
                         square_distance(current_hero->position, level_cuboids_l01[vars->home_cuboid].position))) {
                    wanted = 1;
                }
            }
            if (wanted) {
                moby_disable_interaction(moby);
            } else {
                moby_enable_interaction(moby);
            }
        }
        if (link_beam_is_attached(moby)) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        if (state_begins(moby)) {
            moby_disable_interaction(moby);
        }
        math_approach(&vars->progress, 1.0f, 0.036000002f);
        link_beam_stretch(moby);
        if (!link_beam_is_attached(moby)) {
            func_00474368(moby, 4, -1);
        } else if (vars->progress >= 1.0f) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 3:
        if (state_begins(moby)) {
            vars->f70->f18 = 0;
        }
        link_beam_stretch(moby);
        if (!link_beam_is_attached(moby)) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        if (state_begins(moby)) {
            vars->f70->f18 = 1;
        }
        math_approach(&vars->progress, 0.0f, 0.036000002f);
        link_beam_stretch(moby);
        if (link_beam_is_attached(moby)) {
            func_00474368(moby, 2, -1);
        } else if (vars->progress <= 0.0f) {
            func_00474368(moby, 1, -1);
        }
        break;
    }
    moby->fBE &= 0xFB;
    moby->position = vars->position;
}
