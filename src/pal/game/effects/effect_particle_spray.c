/* cflags: @divpad -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
} Target;

typedef struct {
    u8 pad0[0x40];
    vu0_q position;
    u8 pad50[0x78 - 0x50];
    Target *target;
} Data;

typedef struct {
    u8 pad0[0xAC];
    Data *data;
} Source;

typedef struct {
    u8 pad0[0x5C];
    u8 *palette;
} Effects;

extern u8 D_00221318;
extern vu0_q camera_position;
extern Effects particle_texture_lists;
extern void screen_overlay_draw_callback(void *);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern u8 *particle_spawn_falling_puff_pal(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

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
void effect_particle_spray(Source *src)
{
    Data *data = src->data;
    f32 pair[2];
    vu0_q velocity[1];
    vu0_q position[1];
    vu0_q *drift;
    u8 *part;
    s32 i, n, spin;
    f32 x, y, angle;

    callback_list_append_pal(&D_00221318, screen_overlay_draw_callback, src);
    for (i = 0x31; i >= 0; i--) {
        x = rand_range_signed_pal(0.0f, 0.15f);
        y = rand_range_signed_pal(0.0f, 0.15f);
        offset(position, data->position, x, y);
        angle = math_atan2_pal(vec_x(data->target->position) - vec_x(camera_position), vec_y(data->target->position) - vec_y(camera_position));
        angle = angle_add_pal(angle, rand_range_signed_pal(0.0f, -6.2831855f));
        drift = velocity;
        flat_velocity(drift, angle, pair);
        n = (rand_int_pal(0x14, 0x28) * 5 + 2) / 6;
        spin = rand_int_pal(-2, -4);
        part = particle_spawn_falling_puff_pal(position, drift, n, 0x606060, spin, 0x40, 0, 126000.0078125f, 231000.0f, 0.0f, 0);
        if (part != 0) {
            part[2] = *particle_texture_lists.palette;
        }
    }
}
