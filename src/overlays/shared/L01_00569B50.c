/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} Member;

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    vu0_q pos;
    u8 pad20[0xB0];
    Member *members[16];
    s32 count;
} Group;

typedef struct {
    vu0_q q;
} Vector;

extern s32 D_00222B50[2];
extern s32 D_0021DDB8[1];
extern void func_0048EC70(s32 *, vu0_q *, s32, s32, vu0_q *, s32, s32, f32);

static __inline__ void grow(vu0_q *sum, vu0_q add) {
    *sum = vu0_add_xyz(*sum, add);
}

static __inline__ f32 length_of(vu0_q delta) {
    vu0_q saved[2];

    delta = vu0_reduce_xyz(vu0_square(delta), vu0_ones());
    return vec_x(vu0_sqrt_into(delta, saved, delta));
}

/* Every fourth frame, wrap a sphere round the group's members and pass it on. */
void func_L01_00569B50(Group *group) {
    Vector center = *(Vector *)D_00222B50;
    f32 radius = 0.0f;
    f32 distance;
    f32 total;
    f32 scale;
    s32 count = group->count;
    s32 i;

    if (count <= 0) {
        group->fC = 0;
        return;
    }
    if ((D_0021DDB8[0] & 4) != (((s32)group >> 8) & 4)) {
        return;
    }
    for (i = 0; i < count; i++) {
        grow(&center.q, group->members[i]->pos);
    }
    total = group->count;
    scale = 1.0f / total;
    center.q = vu0_scale_xyz(center.q, vu0_float_x(scale));
    for (i = 0; i < group->count; i++) {
        distance = length_of(vu0_sub_xyz(center.q, group->members[i]->pos));
        if (radius < distance) {
            radius = distance;
        }
    }
    func_0048EC70(&group->fC, &group->pos, 0x30, 7, &center.q, 0, 0, radius + 8.0f);
}
