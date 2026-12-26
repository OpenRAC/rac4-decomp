/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0xAC];
    u8 *vars; /* the centre is at 0x60 */
} Moby;

extern f32 rand_angle_pal(void);
extern f32 rand_range_pal(f32, f32);
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern s32 rand_below_pal(s32);
extern void particle_spawn_drifting_puff_pal(vu0_q *, s32, s32, f32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern u8 *particle_spawn_over_floor(vu0_q *, vu0_q *, f32, f32, s32);

/* A vector with its w lane cleared. */
static __inline__ vu0_q clear_w(vu0_q v) {
    return vu0_set_w(v, vu0_w_bits_q(0));
}

/* Throws up one glowing piece from a random point of a circle of radius up to 3.5 round the moby's centre. position and
 * velocity are read before they are set, as on the disc: all four lanes are set in turn. */
void water_volume_emit_glow_piece(Moby *moby) {
    u8 *vars = moby->vars;
    f32 angle;
    f32 radius;
    f32 size;
    f32 height;
    f32 value;
    f32 scale;
    u8 *particle;
    vu0_q position;
    vu0_q velocity;

    angle = rand_angle_pal();
    radius = rand_range_pal(0.0f, 3.5f);
    value = math_cos(angle) * radius;
    position = vu0_set_x(position, vu0_float_x(value));
    value = math_sin(angle) * radius;
    position = vu0_set_y(position, vu0_float_x(value));
    position = vu0_set_z(position, vu0_const_x(0));
    position = clear_w(position);
    position = vu0_add_xyz(*(vu0_q *)(vars + 0x60), position);
    value = rand_range_pal(-0.3f, 0.3f);
    velocity = vu0_set_x(velocity, vu0_float_x(value));
    value = rand_range_pal(-0.3f, 0.3f);
    velocity = vu0_set_y(velocity, vu0_float_x(value));
    value = rand_range_pal(0.6f, 1.2f);
    velocity = vu0_set_z(velocity, vu0_float_x(value));
    velocity = clear_w(velocity);
    height = *(f32 *)(vars + 0x68) + 1.2f;
    velocity = vu0_resize_at(&velocity, rand_range_pal(0.004f, 0.012000001f));
    size = rand_range_pal(0.1f, 0.15f);
    if (rand_below_pal(20) == 0) {
        particle_spawn_drifting_puff_pal(&position, 0, 0x88206880, size * 0.01f, 210.00002f);
    }
    scale = size * 210000.0f;
    particle = particle_spawn_over_floor(&position, &velocity, scale, height,
                             color_mix_pal(0x88203050, 0x882098A0, rand_range_pal(0.0f, 1.0f)));
    if (particle) {
        particle[3] = 0x44;
    }
}
