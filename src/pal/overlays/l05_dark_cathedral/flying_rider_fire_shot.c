/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x64];
    s32 index;
    f32 part;
    u8 pad6C[8];
    f32 speed;
    u8 pad78[0xC];
    s32 wrap;
} Rider;

typedef struct {
    u8 pad0[0x440];
    Rider rider;
} Racer;

typedef struct {
    vu0_q position;
} Entry;

typedef struct {
    s32 index;
    f32 part;
} Spot;

typedef struct {
    s32 v;
} Int;

typedef struct {
    f32 v;
} Float;

typedef struct {
    u32 v;
} Word;

typedef struct {
    u8 pad0[0x288];
    u8 damage;
    u8 pad289[0x1C7];
    struct Moby *owner;
    u8 pad454[0x1A];
    s16 lane;
    Racer *racer;
    s32 path;
} Vars;

typedef struct Moby {
    u8 pad0[0xAC];
    u8 *vars;
} Moby;

extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern s32 path_step_point_by_distance(s32, vu0_q *, s32 *, f32 *, f32, s32);
extern Entry *flying_rider_find_path_entry(s32);
extern Moby *shot_spawn(vu0_q *, vu0_q *, Moby *, s32, u32 *, s32, u32, f32, f32);
extern void shot_set_kind_pal(Moby *, s32);
extern void shot_set_life_pal(Moby *, s16);
extern void flash_spawn(Moby *, vu0_q, s32, s32, u32, u32, f32, f32, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* A vector times a number. */
static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

/* The horizontal direction square to a vector. */
static __inline__ vu0_q cross_up(vu0_q a) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    return vu0_cross_xyz(a, up[0], a);
}

/* Fires a shot at the point of the path ahead of the rider, moved sideways by its lane. */
void flying_rider_fire_shot(Moby *moby) {
    u8 *vars = moby->vars;
    u8 *rider = *(u8 **)(vars + 0x470) + 0x440;
    vu0_q from, to, step, side;
    Int index;
    f32 part;
    u32 color;
    Entry *entry;
    Moby *shot;

    moby_joint_world_position_pal(*(Moby **)(vars + 0x450), 0, &from);
    index.v = *(s32 *)(rider + 0x64);
    part = *(f32 *)(rider + 0x68);
    path_step_point_by_distance(*(s32 *)(vars + 0x474), &to, &index.v, &part, *(f32 *)(rider + 0x74) * 17.0f - 1.5f, *(s32 *)(rider + 0x84));
    side = cross_up(vu0_sub_xyz(to, from));
    side = unit_of(side);
    entry = flying_rider_find_path_entry(*(s32 *)(vars + 0x474));
    if (entry != 0 && dot(vu0_sub_xyz(to, entry->position), side) < 0.0f) {
        side = vu0_scale_xyz(side, vu0_const_x(0xBF800000));
    }
    to = vu0_add_xyz(to, scaled(side, *(s16 *)(vars + 0x46E) - 2));
    to = vu0_add_z(to, vu0_const_x(0x3E99999A));
    step = vu0_scale_xyz(vu0_sub_xyz(to, from), vu0_const_x(0x3D70F0F1));
    color = 0x80000000;
    shot = shot_spawn(&from, &step, *(Moby **)(vars + 0x450), 1, &color, -1, 0xFFFFFFFF, 2.0f, *(vars + 0x288));
    if (shot != 0) {
        shot_set_kind_pal(shot, 3);
        shot_set_life_pal(shot, 0x4B);
        flash_spawn(*(Moby **)(vars + 0x450), from, 0, -1, 0x84304080, 0x84304080, 0.5f, 1.0f, 1.25f);
    }
}
