/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_07.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    void *pvars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
    vu0_q fF0;
} Moby;

extern s32 cuboid_platform_glow_offset[2];
extern vu0_q camera_position_l07;
f32 cuboid_platform_glow_facing_threshold = 0;
s32 cuboid_platform_glow_base_color = 0x80;
s32 cuboid_platform_glow_facing_color = 0x60004080;
f32 cuboid_platform_glow_size = 1.5f;
f32 cuboid_platform_glow_camera_offset = 1.0f;
extern s32 color_mix(s32, s32, f32);
extern void draw_camera_facing_square(vu0_q, s32, f32, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;
    vu0_q *unit = &r;

    r = v;
    vu0_normalize(unit);
    return r;
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), saved);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Draws a glow at a point of the object, brighter the more the object faces away from the camera. */
void cuboid_platform_draw_glow(Moby *moby) {
    vu0_q position = moby->position;
    vu0_q view;
    f32 facing;

    position = vu0_add_xyz(position, vu0_turn(*(vu0_q *)cuboid_platform_glow_offset, moby->basis));
    view = vu0_sub_xyz(camera_position_l07, position);
    view = unit_of(view);
    facing = dot(view, vu0_scale_xyz(moby->basis[2], vu0_const_x(0xBF800000)));
    if (cuboid_platform_glow_facing_threshold < facing) {
        draw_camera_facing_square(position, color_mix(cuboid_platform_glow_base_color, cuboid_platform_glow_facing_color, facing * facing), cuboid_platform_glow_size, cuboid_platform_glow_camera_offset);
    }
}
