/* cflags: -fno-rerun-loop-opt -fno-gcse @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    vu0_q velocity;
    u8 pad10[4];
    s16 timer;
    u8 owner;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[4];
    s32 f4;
} Weapon;

typedef struct {
    u8 pad0[0x270];
    vu0_q down;
    u8 pad280[0x25CC - 0x280];
    s32 state;
    u8 pad25D0[0x2F28 - 0x25D0];
    Weapon *weapon;
} Player;

extern u8 *D_00270A18[];
extern s32 func_001633D8(void);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F10(f32, f32);
extern vu0_q func_004784B8(f32);
extern u8 *func_00492AC8(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, s32, f32);
extern u8 *func_00493A18(vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern Player *func_00511CC0(s32);
extern Player *hero_get_by_index(s32);

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

static __inline__ void add_to(vu0_q *v, vu0_q delta) {
    *v = vu0_add_xyz(*v, delta);
}

/* The step of a length from one point towards another. */
static __inline__ vu0_q step_to(vu0_q *from, vu0_q *to, f32 length) {
    s32 acc;

    return vu0_resize_acc(vu0_sub_xyz(*to, *from), length, acc);
}

static __inline__ void move_by(vu0_q *point, vu0_q *step) {
    *point = vu0_add_xyz(*point, *step);
}

/* Lays the trail of a shot: a particle every tenth of a unit from its last position to this one, and now and then a
 * spark that flies back.
 *
 * -fno-gcse and -fno-rerun-loop-opt: without the first the direction's copy goes (984 bytes), without the second the
 * constants 0.02 and 6 leave the particle loop (1008 bytes).
 * blue is a byte in a struct: retail keeps the compare's result apart from the flag (`sltu v0; daddu a0,v0`) and
 * widens it at the test (`andi`); a plain u8, s8, s16, s32 or s64 variable loses one or both. */
void func_00436A78(Moby *moby, vu0_q to, vu0_q from) {
    Vars *vars = moby->vars;
    Player *player = hero_get_by_index(vars->owner);
    vu0_q point;
    vu0_q velocity;
    vu0_q dir;
    f32 length;
    s32 count;
    s32 i;
    struct {
        u8 blue;
    } trail;

    trail.blue = 0;
    if (player != 0) {
        if (player->state != 0x9B && player->weapon != 0) {
            trail.blue = player->weapon->f4 != 0;
        }
    }
    if (!trail.blue) {
        player = func_00511CC0(0);
    }
    length = length_of(vars->velocity);
    point = from;
    count = (s32)(length / 0.1f);
    dir = step_to(&from, &to, length / count);
    for (i = 0; i < count; i++) {
        s32 mode = (s32)func_00472F10(1.0f, 3.0f);
        f32 fall = func_00472EB8(0.1f, 0.2f);
        s32 life;
        s32 texture;
        s32 color;
        u8 *particle;

        velocity = vu0_scale_xyz(player->down, vu0_float_x(-(fall * 0.020000001f)));
        life = func_00472E70(3, 6);
        if (func_001633D8() & 2) {
            texture = 0x40;
            color = 0xFF7F40;
        } else {
            texture = 0x60;
            color = 0xFF4040;
        }
        particle = func_00493A18(&point, &velocity, (life * 5 + 2) / 6, texture, color, mode, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        move_by(&point, &dir);
        if (particle != 0) {
            particle[2] = *D_00270A18[23];
            particle[3] = texture == 0x40 ? 0x48 : 0x44;
        }
    }
    if (vars->timer < 50 && func_00472E40(2)) {
        vu0_q spark;
        u8 *particle;
        s32 color = 0x7F80DFFF;

        spark = vu0_scale_xyz(vars->velocity, vu0_const_x(0xBD23D70B));
        add_to(&spark, func_004784B8(0.120000005f));
        spark = vu0_add_z(spark, vu0_const_x(0x3D75C290));
        if (func_00472E40(2)) {
            color = 0x7F407FFF;
        }
        particle = func_00492AC8(&moby->position, &spark, color, 0xFF, func_00472E70(8, 0x11), 0, -1, -1, 0, 94500.0f);
        if (particle != 0) {
            *(vu0_q *)(particle + 0x20) = vu0_set_w(*(vu0_q *)(particle + 0x20), vu0_w_bits(0x3B1D4952));
            particle[2] = *D_00270A18[53];
        }
    }
}
