/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Hero *);
} HeroMethods;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0x266D - 0x18];
    u8 is_local;
};

typedef struct {
    u8 pad0[0x8C];
    s32 target;
    u8 pad90[0x20];
    f32 fB0;
    u8 padB4[0x5C];
    vu0_q aim_point;
} GunAimState;

typedef struct {
    u8 pad0[0x180];
    GunAimState f180;
} Vars;

extern vu0_q collision_hit_point[];
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern f32 lerp_float_pal(f32, f32, f32);
extern void moby_get_aim_point(s32, void *, s32);
extern void ridden_vehicle_set_collision(Moby *, s32);
extern vu0_q walker_get_gun_origin(void *);
extern s32 walker_target_count(Moby *, Vars *);
extern void target_marker_add(s32, Moby *, s32, f32, vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* Distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    b = vu0_sub_xyz(a, b);
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(b), vu0_ones()), saved));
}

/* Aims a gun: marks the target it is locked on, follows the line of fire to what it hits, and marks that point too.
 * aim, kind and from are read before they are set when first is 0, as on the disc (registers s0 and fp, slot 0x20). */
s32 walker_aim_gun(Moby *moby, Vars *vars, Hero *hero, vu0_q *place, f32 *reach, s32 first) {
    vu0_q from;
    vu0_q end;
    vu0_q way;
    GunAimState *aim;
    s32 target;
    s32 kind;
    s32 color;
    f32 far;
    vu0_q *start;

    if (first != 0) {
        from = walker_get_gun_origin(moby);
        kind = 0x26;
        aim = &vars->f180;
    }
    if (aim->fB0 > 0.0f) {
        target = aim->target;
        moby_get_aim_point(target, place, 0);
        far = distance(*place, from);
        *reach = far / 40.0f;
        far = fabs_asm(0.9f - far * 0.65f / 150.0f);
        if (hero->is_local != 0) {
            target_marker_add(hero->methods->f4C(hero), moby, 0xFF4F4FFF, far, place, kind, -1, 4, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    } else {
        target = 0;
    }
    way = vu0_resize_copy(vu0_sub_xyz(aim->aim_point, from), 40.0f);
    end = vu0_add_xyz(from, way);
    start = &from;
    ridden_vehicle_set_collision(moby, 0);
    if (coll_test_line(start, &end, 0, moby, 0) != 0) {
        far = distance(from, collision_hit_point[0]) / 40.0f;
    } else {
        far = 1.0f;
    }
    ridden_vehicle_set_collision(moby, 1);
    if (far < *reach) {
        *reach = lerp_float_pal(*reach, far, 0.23861672f);
    } else {
        *reach = lerp_float_pal(*reach, far, 0.034792762f);
    }
    way = vu0_scale_xyz(way, vu0_float_x(*reach));
    far = *reach * 40.0f;
    end = vu0_add_xyz(from, way);
    if (target == 0) {
        *place = end;
    }
    color = walker_target_count(moby, vars) == 6 ? 0xFF0FFF8F : 0xFF0FFF0F;
    far = fabs_asm(0.9f - far * 0.65f / 150.0f);
    if (hero->is_local != 0) {
        target_marker_add(hero->methods->f4C(hero), moby, color, far, &end, kind, -1, 4, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
    return target;
}
