/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x58];
    u8 power;
    u8 pad59[0x138 - 0x59];
    f32 relative_yaw;
    u8 pad13C[0x170 - 0x13C];
    vu0_q start;
    vu0_q end;
    s32 kind;
    u8 pad194[4];
    f32 angle;
    f32 range;
    u8 pad1A0[8];
    s32 sound;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xF8 - 0xB0];
    f32 yaw;
} Moby;

typedef struct {
    u8 pad00[0x19];
    u8 f19;
    u8 pad1A[0x16];
} DamageRecord;

extern s32 *level_splines[];
extern s32 zero_vector[2];
extern s32 D_00222518;
extern vu0_q D_0023EF60;
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern f32 angle_sub_pal(f32, f32);
extern vu0_q path_interpolate_point(s32 *, s32, f32);
extern s32 line_sound_set_ends(s32, vu0_q *, vu0_q *);
extern f32 lerp_float_pal(f32, f32, f32);
extern void damage_record_init_pal(void *, void *, s32, f32, vu0_q);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern u8 *particle_spawn_size_color_blend(vu0_q *, void *, s32, s32, u32, u32, f32, f32, f32, s32);
extern f32 math_atan2_pal(f32, f32);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern void sweeping_beam_draw(Moby *);

/* An angle from 0 to a full turn. */
static __inline__ f32 full_turn(f32 angle) {
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    return angle;
}

/* The distance between two points, as a lane. */
static __inline__ vu0_q distance_x(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(a, b);

    way = vu0_sum_slot_xyz(vu0_mul(way, way), vu0_ones(), &saved[1]);
    return vu0_sqrt_into(way, saved, way);
}

/* The vector at an address. */
static __inline__ vu0_q load(const vu0_q *v) {
    return *v;
}

/* Aims the beam at its place on the path, pulls it out to what it hits and starts the sparks there. */
void sweeping_beam_aim(Moby *moby) {
    Vars *vars = moby->vars;
    s32 *path;
    f32 turn;
    f32 length;
    s32 hit;
    vu0_q target;
    vu0_q way;
    vu0_q point;

    moby_joint_world_position_pal(moby, 1, &vars->start);
    path = level_splines[vars->kind];
    turn = full_turn(angle_sub_pal(moby->yaw, vars->angle));
    length = 20.0f;
    target = path_interpolate_point(path, 1, turn * 0.15915494f * (f32)path[0]);
    way = vu0_sub_xyz(target, load(&vars->start));
    line_sound_set_ends(vars->sound, &moby->position, &target);
    vars->range = lerp_float_pal(length, vars->range, 0.98800004f);
    way = vu0_resize_at(&way, length);
    target = vu0_add_xyz(vars->start, way);
    {
        DamageRecord damage;

        damage_record_init_pal(&damage, moby, 0x11, vars->power, vu0_resize_at_slot(&way, 5.0f));
        damage.f19 = 2;
        hit = coll_test_line(&vars->start, &target, 0, moby, &damage);
    }
    if (hit) {
        vu0_q *spot = &D_0023EF60;

        vars->end = *spot;
        vu0_store_x(&vars->range, distance_x(vars->end, vars->start));
        particle_spawn_size_color_blend(&vars->end, &zero_vector, 0x19, 0, 0x80204080, 0x204080, 126000.01f, 126000.01f, 0.0f, 0);
    } else {
        vars->end = target;
    }
    moby_joint_world_position_pal(moby, 0, &point);
    vars->relative_yaw = angle_sub_pal(math_atan2_pal(vec_x(vars->end) - vec_x(point), vec_y(vars->end) - vec_y(point)), moby->yaw);
    callback_list_append_pal(&D_00222518, sweeping_beam_draw, moby);
}
