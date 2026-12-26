/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_06.h"
#include "names/levels.h"

extern s32 moby_group_lists[];
extern s32 moby_array;
extern s32 moby_group_last_index;
extern u8 *level_cuboids;
extern f32 angle_add(f32, f32);

/* The length of a vector; the twin keeps its sum in the other slot. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q sq = vu0_sum_xyz(vu0_mul(v, v), vu0_ones());

    return vec_x(vu0_sqrt_into(sq, saved, sq));
}

static __inline__ f32 length_apart(vu0_q v) {
    vu0_q saved[2];
    vu0_q square = vu0_mul(v, v);

    return vu0_read_x(vu0_sqrt_into(vu0_sum_xyz(square, vu0_ones()), saved, square));
}

/* The way round a circle whose squared radius is the mean of two squares. */
static __inline__ f32 around(f32 a, f32 b) {
    return sqrt_asm((a * a + b * b) * 0.5f) * 6.2831855f;
}

/* Spreads the group's mobies evenly round a circle whose turning speed fits the ring's size,
   unless one of them is already busy. */
void moby_group_spread_on_circle(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *ring = vars + 0x100;
    u16 *p;
    u16 *q;
    u8 *m;
    u8 *matrix;
    f32 first;
    f32 second;
    f32 speed;
    f32 step;
    f32 angle;
    s32 count = 0;

    for (p = (u16 *)moby_group_lists[moby[0x21]];
         moby[0x21] != 0xFF && moby_group_last_index >= moby[0x21] && p != 0 &&
         ((s16)p[-1] >= 0 || p == (u16 *)moby_group_lists[moby[0x21]]);
         p++) {
        m = (u8 *)(moby_array + ((*p & 0x7FFF) << 8));
        if (m == 0) {
            break;
        }
        if (m[0x20] != 0) {
            return;
        }
        count++;
    }
    matrix = level_cuboids + (*(s32 *)(ring + 8) << 7);
    first = length_of(*(vu0_q *)(matrix + 0x10));
    second = length_apart(*(vu0_q *)(matrix + 0x20));
    speed = *(f32 *)(ring + 0xC) * 0.016666668f / around(first, second);
    if (count <= 0) {
        *(f32 *)(vars + 0xF4) = speed;
        *(s32 *)(vars + 0xF0) = 0;
        return;
    }
    step = 6.2831855f / count;
    angle = 0.0f;
    for (q = (u16 *)moby_group_lists[moby[0x21]];
         moby[0x21] != 0xFF && moby_group_last_index >= moby[0x21] && q != 0 &&
         ((s16)q[-1] >= 0 || q == (u16 *)moby_group_lists[moby[0x21]]);
         q++) {
        m = (u8 *)(moby_array + ((*q & 0x7FFF) << 8));
        if (m == 0) {
            break;
        }
        {
            u8 *own = *(u8 **)(m + 0xAC);

            *(f32 *)(own + 0xF0) = angle;
            *(f32 *)(own + 0xF4) = speed;
        }
        angle = angle_add(angle, step);
    }
}
