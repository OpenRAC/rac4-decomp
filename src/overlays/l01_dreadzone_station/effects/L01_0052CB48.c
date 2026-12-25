/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[3];
    u8 unk23;
    u8 pad24[0x10];
    u16 flags;
    u8 pad36[0xC0 - 0x36];
    vu0_q row0;
    vu0_q row1;
} Moby;

extern void func_L01_00594B18(void *, s32, s32);
extern s32 rand_below(s32);
extern s32 timer_tick(void *);
extern s32 color_pulse_step(void *, s32, s32, f32);
extern void func_004700B0(void *, s32, s32, s32);
extern f32 rand_range_signed(f32, f32);
extern void moby_joint_world_position(void *, s32, void *);
extern void moby_joint_world_matrix(void *, s32, void *);
extern void *particle_type_59_spawn(void *pos, s32 a1, s32 color, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3,
                               s32 s0, s32 s1, f32 f12, f32 f13, f32 f14);

s32 D_0021E27C = 0;
s32 D_0021E280 = 0;
extern s32 D_00222958;
extern f32 D_0022295C;
extern s32 D_00222960;

/* The fraction of a fade level. */
static __inline__ f32 fraction(f32 level, f32 full) {
    return level / full;
}

/* Fades a moby's rows, colours it, and lays a glow at one of its joints (or at its position). */
void func_L01_0052CB48(Moby *moby, s32 joint) {
    vu0_q matrix[4];
    s32 fade;
    vu0_q point;
    s32 color;
    vu0_q *rows;

    fade = D_0021E27C;
    func_L01_00594B18(&fade, 0xFF, 5);
    D_0021E27C = fade;
    if (fade < 0xFF) {
        vu0_q scale = vu0_float_x(fraction((f32)fade, 255.0f));
        moby->row0 = vu0_scale_xyz(moby->row0, scale);
        moby->row1 = vu0_scale_xyz(moby->row1, scale);
    }
    if (rand_below(0xA) == 0) {
        D_0021E280 = 0xA;
    } else {
        timer_tick(&D_0021E280);
    }
    color = color_pulse_step(&D_00222960, 0x80B07050, 0x80705030, 0.11635529f);
    func_004700B0(moby, color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF);
    moby->unk23 = (s32)(rand_range_signed(0.0f, 20.0f) + 112.0f);
    rows = matrix;
    if (joint != -1) {
        moby_joint_world_position(moby, joint, &point);
        moby_joint_world_matrix(moby, joint, rows);
    } else {
        point = moby->pos;
    }
    if (joint == 2) {
        D_0022295C = 0.2f;
    } else {
        D_0022295C = 0.15f;
    }
    {
        u64 xy = vu0_pair_const(0, 0);
        u64 zw = vu0_pair_const(0x3E19999A, 0);

        point = vu0_add_xyz(vu0_pack(xy, zw), point);
    }
    D_00222958 = joint;
    particle_type_59_spawn(&point, 0, 0x10806020, -1, 1, 2, 0, -1, 0, 0, 105000.0f, 0.15f, 1.0f);
    moby->flags |= 0x2000;
}
