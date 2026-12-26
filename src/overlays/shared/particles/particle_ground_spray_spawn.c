/* cflags: @divpad -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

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

extern u8 D_00222A98;
extern vu0_q camera_position;
extern Target *current_hero;
extern Effects particle_texture_table;
extern void func_L01_00434E18(void *);
extern void callback_list_append(void *, void (*)(void *), void *);
extern f32 rand_range_signed(f32, f32);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_type_61_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Returns d with its x, y and z replaced by those of s. */
static __inline__ vu0_q copy_xyz(vu0_q d, vu0_q s) {
    __asm__("vmove.xyz %0, %1" : "+j"(d) : "j"(s));
    return d;
}

/* Stores from moved by x and y, with probably 0.1 added upward. */
static __inline__ void offset(vu0_q *dst, vu0_q from, f32 x, f32 y) {
    *dst = vu0_add_xyz(from, vu0_pack(vu0_xy_floats(x, y), vu0_zw_const(0x3DCCCCCD)));
}

/* Stores a horizontal velocity of 1/6 unit at the given angle. */
static __inline__ void flat_velocity(vu0_q *dst, f32 angle, f32 *pair) {
    f32 s, c;
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    s = pair[0] * (1.0f / 6.0f);
    c = pair[1] * (1.0f / 6.0f);
    *dst = copy_xyz(*dst, vu0_pack(vu0_pair_floats(c, s), vu0_pair_const(0, 0)));
}

/* Queues func_L01_00434E18 for drawing and spawns 50 particles scattered up to 0.15 units around
   the point at the start of the data, each drifting in a random horizontal direction. */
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

    callback_list_append(&D_00222A98, func_L01_00434E18, moby);
    for (i = 0x31; i >= 0; i--) {
        x = rand_range_signed(0.0f, 0.15f);
        y = rand_range_signed(0.0f, 0.15f);
        offset(position, vars->position, x, y);
        angle = math_atan2(vec_x(current_hero->position) - vec_x(camera_position), vec_y(current_hero->position) - vec_y(camera_position));
        angle = angle_add(angle, rand_range_signed(0.0f, -6.2831855f));
        drift = velocity;
        flat_velocity(drift, angle, pair);
        n = rand_int(0x14, 0x28);
        spin = rand_int(-2, -4);
        particle = particle_type_61_spawn(position, drift, n, 0x606060, spin, 0x40, 0, 126000.0078125f, 231000.0f, 0.0f, 0);
        if (particle != 0) {
            particle[2] = *particle_texture_table.palette;
        }
    }
}
