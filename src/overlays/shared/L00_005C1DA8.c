/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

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
} Entry;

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

extern Hit D_0023EB40;
extern vu0_q D_0023EB60[];
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern Record *func_00476690(void *);

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones()), saved));
}

static __inline__ void add_to(vu0_q *out, vu0_q v) {
    *out = vu0_add_xyz(*out, v);
}

static __inline__ s32 blocked(vu0_q *from, vu0_q *to, Moby *ignore, s32 *count) {
    s32 result = func_00441088(from, to, 4, ignore, 0);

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

/* Tells whether nothing solid stands between a player and an object; soft objects in between are stepped through. */
s32 func_L00_005C1DA8(Entry *entry, Moby *target) {
    vu0_q step, from, to;
    Moby *moby;
    Moby *ignore;
    Record *record;
    s32 seen, i;

    if (entry->player == NULL) {
        return 1;
    }
    moby = entry->player->moby;
    if (moby == NULL) {
        return 1;
    }
    from = moby->position;
    to = target->position;
    record = func_00476690(target);
    if (record != NULL) {
        vu0_q up = target->axes[2];

        up = vu0_resize_at_slot(&up, record->height);
        to = vu0_add_xyz(target->position, up);
    } else {
        to = target->position;
    }
    seen = 1;
    add_to(&from, vu0_resize_at(&moby->axes[2], 1.15f));
    ignore = moby;
    i = 0;
    while (blocked(&from, &to, ignore, &i)) {
        ignore = D_0023EB40.moby;
        if (is_none(ignore)) {
            seen = 0;
            break;
        }
        if (!(ignore->flags & 0x1000)) {
            seen = 0;
            break;
        }
        if (ignore == target) {
            break;
        }
        if (distance(D_0023EB40.point, from) < 0.01f) {
            if (distance(D_0023EB60[0], to) <= 0.1f) {
                break;
            }
            {
                vu0_q start = from;
                vu0_q raw = vu0_sub_xyz(to, start);
                vu0_q way = raw;

                step = raw;
                vu0_normalize(&step);
                way = vu0_resize_at(&way, 0.1f);
                add_to(&from, way);
            }
        } else {
            from = D_0023EB60[0];
        }
    }
    return seen;
}
