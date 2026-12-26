/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x14];
    u16 flags;
    u8 pad36[0x8A];
    vu0_q axes[3];
} Moby;

typedef struct {
    u8 pad0[0x2EF0];
    Moby *moby;
} Player;

typedef struct {
    u8 pad0[0x130];
    Player *player;
} SightOwner;

typedef struct {
    u8 pad0[0x14];
    f32 height;
} Record;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[4];
    vu0_q point;
} Hit;

extern Hit collision_hit;
extern vu0_q coll_hit_point[];
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern Record *moby_get_damage_vars(void *);

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones()), saved));
}

static __inline__ void add_to(vu0_q *out, vu0_q v) {
    *out = vu0_add_xyz(*out, v);
}

static __inline__ s32 blocked(vu0_q *from, vu0_q *to, Moby *ignore, s32 *count) {
    s32 result = coll_test_line(from, to, 4, ignore, 0);

    if (result) {
        result = (*count)++ < 11;
    }
    return result;
}

static __inline__ s32 is_none(Moby *moby) {
    if (moby == NULL) {
        return 1;
    }
    return 0;
}

/* Returns whether nothing solid lies between the player's moby, at eye height, and the target;
   hits on soft objects are stepped through, at most 11 times. Returns 1 when there is no player. */
s32 hero_has_line_of_sight(SightOwner *owner, Moby *target) {
    vu0_q step, from, to;
    Moby *moby;
    Moby *skip_moby;
    Record *target_record;
    s32 visible, i;

    if (owner->player == NULL) {
        return 1;
    }
    moby = owner->player->moby;
    if (moby == NULL) {
        return 1;
    }
    from = moby->position;
    to = target->position;
    target_record = moby_get_damage_vars(target);
    if (target_record != NULL) {
        vu0_q up = target->axes[2];

        up = vu0_resize_at_slot(&up, target_record->height);
        to = vu0_add_xyz(target->position, up);
    } else {
        to = target->position;
    }
    visible = 1;
    add_to(&from, vu0_resize_at(&moby->axes[2], 1.15f));
    skip_moby = moby;
    i = 0;
    while (blocked(&from, &to, skip_moby, &i)) {
        skip_moby = collision_hit.moby;
        if (is_none(skip_moby)) {
            visible = 0;
            break;
        }
        if (!(skip_moby->flags & 0x1000)) {
            visible = 0;
            break;
        }
        if (skip_moby == target) {
            break;
        }
        if (distance(collision_hit.point, from) < 0.01f) {
            if (distance(coll_hit_point[0], to) <= 0.1f) {
                break;
            }
            {
                vu0_q start = from;
                vu0_q raw = vu0_sub_xyz(to, start);
                vu0_q nudge = raw;

                step = raw;
                vu0_normalize(&step);
                nudge = vu0_resize_at(&nudge, 0.1f);
                add_to(&from, nudge);
            }
        } else {
            from = coll_hit_point[0];
        }
    }
    return visible;
}
