/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} Member;

typedef struct {
    u8 pad0[0xC];
    s32 target_count;
    vu0_q targets;
    u8 pad20[0xB0];
    Member *members[16];
    s32 count;
} Squad;

typedef struct {
    vu0_q q;
} Vector;

extern s32 D_00222B50[2];
extern s32 game_frame_count[1];
extern void target_list_collect(s32 *, vu0_q *, s32, s32, vu0_q *, s32, s32, f32);

static __inline__ void grow(vu0_q *sum, vu0_q add) {
    *sum = vu0_add_xyz(*sum, add);
}

static __inline__ f32 length_of(vu0_q delta) {
    vu0_q saved[2];

    delta = vu0_reduce_xyz(vu0_square(delta), vu0_ones());
    return vec_x(vu0_sqrt_into(delta, saved, delta));
}

/* About every fourth frame, finds a sphere round the squad's members (8 units wider than the
   farthest) and collects the targets near it into the squad's target list; clears the count when
   there are no members. */
void squad_update_target_list(Squad *squad) {
    Vector center = *(Vector *)D_00222B50;
    f32 radius = 0.0f;
    f32 distance;
    f32 total;
    f32 scale;
    s32 count = squad->count;
    s32 i;

    if (count <= 0) {
        squad->target_count = 0;
        return;
    }
    if ((game_frame_count[0] & 4) != (((s32)squad >> 8) & 4)) {
        return;
    }
    for (i = 0; i < count; i++) {
        grow(&center.q, squad->members[i]->pos);
    }
    total = squad->count;
    scale = 1.0f / total;
    center.q = vu0_scale_xyz(center.q, vu0_float_x(scale));
    for (i = 0; i < squad->count; i++) {
        distance = length_of(vu0_sub_xyz(center.q, squad->members[i]->pos));
        if (radius < distance) {
            radius = distance;
        }
    }
    target_list_collect(&squad->target_count, &squad->targets, 0x30, 7, &center.q, 0, 0, radius + 8.0f);
}
