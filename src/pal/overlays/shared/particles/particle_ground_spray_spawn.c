/* cflags: @divpad -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
} Target;

typedef struct {
    vu0_q position;
} Data;

typedef struct {
    u8 pad0[0xAC];
    Data *data;
} Source;

typedef struct {
    u8 pad0[0x5C];
    u8 *palette;
} Effects;

extern u8 D_L01_00222B98;
extern vu0_q D_L00_0022CAC0;
extern Target *current_hero;
extern Effects particle_texture_table;
extern void net_errno_ptr_forward(void *);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

static __inline__ vu0_q copy_xyz(vu0_q d, vu0_q s) {
    __asm__("vmove.xyz %0, %1" : "+j"(d) : "j"(s));
    return d;
}

static __inline__ void offset(vu0_q *dst, vu0_q from, f32 x, f32 y) {
    *dst = vu0_add_xyz(from, vu0_pack(vu0_xy_floats(x, y), vu0_zw_const(0x3DCCCCCD)));
}

static __inline__ void flat_velocity(vu0_q *dst, f32 angle, f32 *pair) {
    f32 s, c;
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    s = pair[0] * 0.20000002f;
    c = pair[1] * 0.20000002f;
    *dst = copy_xyz(*dst, vu0_pack(vu0_pair_floats(c, s), vu0_pair_const(0, 0)));
}

/* Spray 50 particles around the object's offset, heading away from the camera point. */
void particle_ground_spray_spawn(Source *moby)
{
    Data *vars = moby->data;
    f32 pair[2];
    vu0_q velocity[1];
    vu0_q position[1];
    vu0_q *drift;
    u8 *particle;
    s32 i, n, spin;
    f32 x, y, angle;

    callback_list_append_pal(&D_L01_00222B98, net_errno_ptr_forward, moby);
    for (i = 0x31; i >= 0; i--) {
        x = rand_range_signed_pal(0.0f, 0.15f);
        y = rand_range_signed_pal(0.0f, 0.15f);
        offset(position, vars->position, x, y);
        angle = math_atan2_pal(vec_x(current_hero->position) - vec_x(D_L00_0022CAC0), vec_y(current_hero->position) - vec_y(D_L00_0022CAC0));
        angle = angle_add_pal(angle, rand_range_signed_pal(0.0f, -6.2831855f));
        drift = velocity;
        flat_velocity(drift, angle, pair);
        n = (rand_int_pal(0x14, 0x28) * 5 + 2) / 6;
        spin = rand_int_pal(-2, -4);
        particle = func_L00_0061AB40(position, drift, n, 0x606060, spin, 0x40, 0, 126000.0078125f, 231000.0f, 0.0f, 0);
        if (particle != 0) {
            particle[2] = *particle_texture_table.palette;
        }
    }
}
