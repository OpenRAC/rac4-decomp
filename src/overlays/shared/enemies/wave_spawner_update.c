/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x40];
    f32 f40;
    f32 f44;
    u8 pad48[0x38];
} Joint;

typedef struct {
    u8 pad00[0xF0];
    s32 fF0;
    void *fF4;
    void *fF8;
    s32 fFC;
    s32 f100;
    s32 f104;
    u8 f108;
    u8 pad109[7];
    Joint joints[3];
} Vars;

typedef struct {
    u8 pad00[0xC];
    f32 fC;
    vu0_q pos;
    u8 f20;
    u8 pad21[0x10];
    u8 f31;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x62];
    s32 f98;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
    f32 turn[3];
} Moby;

typedef struct {
    vu0_q pos;
    f32 f10;
    f32 f14;
} Extra;

extern vu0_q D_00222580[];
vu0_q *D_00222590 = D_00222580;
extern s32 zero_vector[2];

extern s32 func_L05_004EEE30(Moby *);
extern s32 func_L05_004EEEC8(Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern f32 math_lerp_cosine(f32, f32, f32);
extern s32 timer_tick(s32 *);
extern void moby_set_state(Moby *, s32, s32);
extern s32 func_L01_0056A828(void *, s32);
extern s32 func_L01_0056B748(void *);
extern s32 func_L01_0056B840(void *);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern void func_L01_0056F298(void *, void *, vu0_q, void *, s32, Extra *);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_0047B6A8(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern void joint_layer_update(Moby *, Joint *, s32, f32, f32);
extern void moby_update_bounds(Moby *);



/* Whether the state is new: only the first call after a change says so. */
static __inline__ s32 first_frame(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ void clear_wave(Moby *moby, Vars *vars) {
    vars->f108 = 0;
    vars->fF4 = NULL;
    vars->fF8 = NULL;
    moby_set_state(moby, 4, -1);
}

static __inline__ void set4(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

/* Updates a spawner with three doors: they open in 45 frames, a wave comes out one by one in rows of four, 3 apart, and
 * spread over a quarter of a circle, then they close again; when it is destroyed it blows up and vanishes.
 * extra.pos is read before it is set, as on the disc (lqc2 $vf1, 0xC0($sp)): only its w is left. */
void wave_spawner_update(Moby *moby) {
    Vars *vars = moby->vars;

    if (func_L05_004EEE30(moby)) {
        return;
    }
    if (func_L05_004EEEC8(moby)) {
        return;
    }
    switch (moby->f20) {
    case 2: {
        f32 part;

        if (first_frame(moby)) {
            vars->fFC = 45;
            sound_play_moby(2, 0, moby);
        }
        part = vars->fFC * 0.022222223f;
        vars->joints[0].f40 = math_lerp_cosine(2.443461f, 0.0f, part);
        vars->joints[1].f40 = math_lerp_cosine(2.443461f, 0.0f, part);
        vars->joints[2].f44 = math_lerp_cosine(-2.443461f, 0.0f, part);
        if (timer_tick(&vars->fFC)) {
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    case 3:
        if (first_frame(moby)) {
            vars->f104 = 0;
            vars->f100 = func_L01_0056A828(vars->fF8, -1);
        }
        vars->joints[0].f40 = 2.443461f;
        vars->joints[1].f40 = 2.443461f;
        vars->joints[2].f44 = -2.443461f;
        if (func_L01_0056B748(vars->fF8)) {
            clear_wave(moby, vars);
        } else if (timer_tick(&vars->fFC) && func_L01_0056B840(vars->fF8)) {
            f32 turn[4];
            Extra extra;
            f32 sc[2];
            s32 vf15;
            s32 acc;
                            s32 rows = vars->f100 / 4 + (vars->f100 % 4 > 0);
            s32 row = vars->f104 / 4;
            f32 radius = (row + 1) * 3.0f;
            s32 in_row;
            f32 angle;
            vu0_q offset;
            vu0_q from;

            in_row = row == rows - 1 && vars->f100 != 4 ? vars->f100 % 4 : 4;
            angle = 90.0f / in_row * (vars->f104 % 4);
            angle = angle_add(angle * 0.017453292f, angle_sub(moby->turn[2], 0.7853982f));
            {
                const vu0_q *m = moby->basis;
                vu0_q v = *D_00222590, x = m[0], y = m[1], z = m[2];

                offset = vu0_turn4_row(v, x, y, z, vu0_unit_r(), acc);
            }
            set4(turn, 0.0f, 0.0f, angle, 0.0f);
            vu0_lanes_xy(vu0_c60_acc(angle, vf15, acc), sc);
            from = vu0_add_xyz(offset, moby->pos);
            extra.pos = vu0_set_xyz(extra.pos, vu0_join(vu0_quad_floats(sc[1] * radius, sc[0] * radius), vu0_pair_const_q(0, 0)));
            extra.pos = vu0_add_xyz(extra.pos, moby->pos);
            extra.f10 = 3.0f;
            extra.f14 = 0.3f;
            func_L01_0056F298(vars->fF4, vars->fF8, from, turn, 4, &extra);
            vars->fFC = vars->fF0;
            vars->f104++;

            if (func_L01_0056B748(vars->fF8)) {
                clear_wave(moby, vars);
            }
        }
        break;
    case 4: {
        f32 part;

        if (first_frame(moby)) {
            vars->fFC = 45;
            sound_play_moby(3, 0, moby);
        }
        part = vars->fFC * 0.022222223f;
        vars->joints[0].f40 = math_lerp_cosine(0.0f, 2.443461f, part);
        vars->joints[1].f40 = math_lerp_cosine(0.0f, 2.443461f, part);
        vars->joints[2].f44 = math_lerp_cosine(0.0f, -2.443461f, part);
        if (timer_tick(&vars->fFC)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    case 5:
        sound_play_moby(0, 0, moby);
        explosion_spawn(moby->pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.5f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800,
                      0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                      *(vu0_q *)zero_vector);
        func_0047B6A8(moby, 0xFFFF, *(vu0_q *)zero_vector, 1, 0x23, -1.0f, 7.0f, 10.0f, 8.0f, 11.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
        moby->f98 = 0;
        moby->flags |= 3;
        moby->f31 = 0;
        break;
    }
    joint_layer_update(moby, &vars->joints[0], 0, 0.03f, 0.3f);
    joint_layer_update(moby, &vars->joints[1], 1, 0.03f, 0.3f);
    joint_layer_update(moby, &vars->joints[2], 2, 0.03f, 0.3f);
    moby_update_bounds(moby);
    moby->fC *= 2.0f;
}
