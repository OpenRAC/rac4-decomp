/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x13];
    u16 flags;
} Moby;

typedef struct {
    u8 pad0[0x10];
    Moby *chosen;
    u8 pad14[6];
    s16 kinds;
    u16 flags;
    s16 hold;
    u8 pad20[0xC];
    s16 any;
    s16 pad2E;
    s32 zone;
    f32 range;
    f32 height;
} Query;

typedef struct {
    f32 health;
    u8 pad4[0x43];
    u8 hidden;
} Info;

extern s32 moby_get_target_flags(Moby *);
extern Info *moby_get_damage_vars(Moby *);
extern s32 func_00510CA8(Moby *);
extern s32 nav_area_list_has_value(Moby *, s32);

/* 1 if a number is less than another. */
static __inline__ s64 is_less(f32 a, f32 b) {
    s64 r = 1;

    if (!(a < b)) {
        r = 0;
    }
    return r;
}

/* 1 if two points are farther apart, level, than a length. */
static __inline__ s64 is_farther(vu0_q a, vu0_q b, f32 length) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b)));
    return is_less(length * length, vu0_read_x(saved[0]));
}

/* Says if an object can be the target of another one under the conditions of a search. */
s32 target_query_accepts(Moby *seeker, Query *query, Moby *target) {
    Info *info;

    if (target == seeker || target == 0 || target->state == 0xFE || target->state == 0xFD
        || ((target->flags & 1) && func_00510CA8(target) == 0)) {
        return 0;
    }
    if (target == query->chosen && query->hold > 0) {
        return 1;
    }
    if (!(query->flags & 0x1000) && !(moby_get_target_flags(target) & query->kinds)) {
        return 0;
    }
    if ((query->flags & 0x1000) && (moby_get_target_flags(target) & 7)) {
        return 0;
    }
    info = moby_get_damage_vars(target);
    if (info == 0 || info->hidden || info->health <= 0.0f) {
        return 0;
    }
    if (query->any) {
        return 1;
    }
    if (is_less(query->height, fabs_asm(vec_z(seeker->position) - vec_z(target->position))) & 0xFF) {
        return 0;
    }
    if (query->zone != -1) {
        if (nav_area_list_has_value(target, query->zone) == 0) {
            return 0;
        }
    } else if (is_farther(seeker->position, target->position, query->range) & 0xFF) {
        return 0;
    }
    return 1;
}
