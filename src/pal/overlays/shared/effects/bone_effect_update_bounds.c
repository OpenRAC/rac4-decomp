/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xB8 - 0x20];
    u8 *parent;
    u8 padBC[0x100 - 0xBC];
} Moby;

typedef struct {
    u8 pad00[0x0C];
    s32 count;
    u8 pad10[0x18 - 0x10];
    f32 radius;
    f32 height;
    s32 x20;
    u8 pad24[0x28 - 0x24];
    f32 own_radius;
    f32 own_height;
    u8 pad30[0x38 - 0x30];
    s32 part[6];
    s32 active[4];
    f32 part_radius[2];
    f32 part_height[2];
} Group;

/* Two ends and one radius; to.w is 0 for a ball, which has only the first end. */
typedef struct {
    vu0_q from; /* w is the radius */
    vu0_q to;
} Capsule;

extern s32 game_frame_count;
extern Moby *D_002214F4;
extern s32 moby_collect_volumes(s32, s32);

#define CAPSULES ((Capsule *)0x70000000)

/* The square of the length of a vector on the ground plane. */
static __inline__ f32 ground_square(vu0_q v) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_mul(v, v));
    return vu0_read_x(saved[0]);
}

/* Measures, one part per frame, how far a group's shapes reach from its center, on the ground and in height. */
void bone_effect_update_bounds(Moby *moby, Group *group)
{
    s32 index = (game_frame_count + (moby - D_002214F4)) % (group->count + 2);
    s32 shape, count, i, j;
    f32 radius, height;
    vu0_q center;
    Capsule *capsule;

    if (index < group->count) {
        if (!group->active[index])
            return;
        shape = group->part[index];
        if (!shape)
            return;
    } else {
        if (index != group->count || !group->x20)
            return;
        shape = (s32)moby->parent;
    }
    count = moby_collect_volumes(shape, 0);
    radius = 0.1f * 0.1f;
    height = 0.1f;
    center = *(vu0_q *)(moby->parent + 0x10);
    capsule = CAPSULES;
    for (i = 0; i < count; i++, capsule++) {
        vu0_q middle = vu0_from_quad(center);
        f32 reach, rise;

        if (((f32 *)capsule)[7] == 0.0f) {
            f32 flat, r;

            flat = ground_square(vu0_sub_xyz(capsule->from, middle));
            r = vec_w(capsule->from);
            reach = flat + r * r;
            rise = fabs_asm(vec_z(capsule->from) - vec_z(middle)) + r;
            radius = radius < reach ? reach : radius;
            height = height < rise ? rise : height;
        } else {
            f32 flat, r, flat2, r2;

            flat = ground_square(vu0_sub_xyz(capsule->from, middle));
            r = vec_w(capsule->from);
            reach = flat + r * r;
            rise = fabs_asm(vec_z(capsule->from) - vec_z(middle)) + r;
            radius = radius < reach ? reach : radius;
            height = height < rise ? rise : height;

            flat2 = ground_square(vu0_sub_xyz(capsule->to, middle));
            r2 = vu0_lane_w(capsule->from);
            reach = flat2 + r2 * r2;
            rise = fabs_asm(vu0_lane_z(capsule->to) - vec_z(middle)) + r2;
            radius = radius < reach ? reach : radius;
            height = height < rise ? rise : height;
        }
    }
    radius = __builtin_sqrtf(radius);
    if (index < group->count) {
        group->part_radius[index] = radius;
        group->part_height[index] = height;
    } else {
        group->own_radius = radius;
        group->own_height = height;
    }
    group->radius = group->own_radius;
    group->height = group->own_height;
    for (j = 0; j < group->count; j++) {
        group->radius = group->radius < group->part_radius[j] ? group->part_radius[j] : group->radius;
        group->height = group->height < group->part_height[j] ? group->part_height[j] : group->height;
    }
}
