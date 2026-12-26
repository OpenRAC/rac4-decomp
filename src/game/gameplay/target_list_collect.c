/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xBC - 0x20];
    s16 kind;
} Moby;

typedef struct {
    u8 type;
    u8 pad01[7];
    s32 flags;
} TargetInfo;

extern void mem_clear_quadword_pairs(void *, s32);
extern TargetInfo *moby_get_target_info(Moby *);
extern Moby *target_moby_list[];

static __inline__ s32 is_set(vu0_q v) {
    s32 r = 0;

    if (vec_x(v) != 0.0f || vec_y(v) != 0.0f || vec_z(v) != 0.0f || vec_w(v) != 0.0f) {
        r = 1;
    }
    return (u8)r;
}

static __inline__ s32 is_far(const vu0_q *a, const vu0_q *b, f32 limit) {
    vu0_q saved[1];
    vu0_q d = vu0_square(vu0_sub_xyz(*a, *b));
    s32 r = 1;

    d = vu0_sum_slot_xyz(d, vu0_ones(), saved);
    saved[0] = d;
    if (!(vu0_read_x(d) > limit)) {
        r = 0;
    }
    return (u8)r;
}

static __inline__ s32 moby_count(Moby **list) {
    s32 i;

    for (i = 0; i < 0x80 && list[i] != 0; i++) {
    }
    return i;
}

static __inline__ s32 kind_count(const s32 *list) {
    s32 i;

    for (i = 0; i < 0x80 && list[i] != -1; i++) {
    }
    return i;
}

/* Lists the targets of the given kinds, without those of two exclusion lists and those too far from a point. Returns the last one of type 1. */
Moby *target_list_collect(s32 *count, Moby **out, s32 max, s32 flags, const vu0_q *pos, Moby **skip, const s32 *skip_kinds, f32 radius) {
    s32 use_radius;
    f32 limit;
    Moby *found;
    Moby *moby;
    s32 i;

    if (out == 0 || max == 0) {
none:
        return 0;
    }
    if (skip != 0 && moby_count(skip) == 0x80) {
        goto none;
    }
    if (skip_kinds != 0 && kind_count(skip_kinds) == 0x80) {
        goto none;
    }
    use_radius = 0;
    limit = 0.0f;
    if (radius != -1.0f && is_set(*pos)) {
        use_radius = 1;
        limit = radius * radius;
    }
    mem_clear_quadword_pairs(out, max * 4);
    found = 0;
    *count = 0;
    for (i = 0; (moby = target_moby_list[i]) != 0; i++) {
        TargetInfo *info = moby_get_target_info(moby);

        if (info == 0 || !(info->flags & flags) || *count >= max) {
            continue;
        }
        if (skip != 0) {
            s32 j;

            for (j = 0; skip[j] != 0 && moby != skip[j]; j++) {
            }
            if (skip[j] != 0) {
                continue;
            }
        }
        if (skip_kinds != 0) {
            s32 j;

            for (j = 0; skip_kinds[j] != -1 && moby->kind != skip_kinds[j]; j++) {
            }
            if (skip_kinds[j] != -1) {
                continue;
            }
        }
        if (use_radius && is_far(&moby->pos, pos, limit)) {
            continue;
        }
        out[(*count)++] = moby;
        if (info->type == 1) {
            found = moby;
        }
    }
    return found;
}
