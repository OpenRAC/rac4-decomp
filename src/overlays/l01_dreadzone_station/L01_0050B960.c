/* cflags: @divpad -mvu0-use-vf0-vf3 -G16 */
#include "common.h"
#include "vu0.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad[0x18];
    u8 *entry;
} CollContext;

typedef struct {
    u8 pad0[0x310];
    vu0_q center;
    u8 *target;
    u8 pad324[0x720 - 0x324];
    vu0_q goal;
} Data;

extern f32 func_00453928(f32);
extern f32 func_00453940(f32);
extern void func_004EE000(s32);
extern void func_004EE150(void);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, u8 *, s32);
extern void func_00473A88(void *, s32, s32);

extern CollContext D_00242340;
extern vu0_q D_00223DB0;

static __inline__ vu0_q load_quad(vu0_q *p)
{
    return *p;
}

static __inline__ s32 hit_entry(CollContext *context)
{
    u8 *entry = context->entry;
    s32 valid = 0;

    if (entry != 0 && entry[0x20] != 0xFE && entry[0x20] != 0xFD &&
        (*(s16 *)(entry + 0xBC) == 0x186D || *(s16 *)(entry + 0xBC) == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

/* Pick the nearest of ten points on a circle round the object's centre that is in range
 * of the fixed point and not blocked; store it as the goal. Returns 1 when one was found. */
s32 func_L01_0050B960(u8 *object)
{
    vu0_q points[10];
    s32 free[10];
    vu0_q saved[2];
    Data *d = *(Data **)(object + 0xAC);
    s32 i;
    s32 best;
    f32 nearest;
    s32 wait;

    for (wait = 9; wait != -1; wait--) {
    }
    if (d->target != 0) {
        for (i = 0; i < 10; i++) {
            f32 angle = (f32)i * 6.2831855f / 10.0f;
            vu0_q diff;
            f32 c;
            vu0_q anchor;

            *(u128 *)&points[i] = *(u128 *)&d->center;
            c = func_00453928(angle) * 15.0f;
            points[i] = vu0_add_x(points[i], vu0_float_x(c));
            c = func_00453940(angle) * 15.0f;
            anchor = load_quad(&D_00223DB0);
            points[i] = vu0_add_y(points[i], vu0_float_x(c));
            points[i] = vu0_add_z(points[i], vu0_const_x(0));
            free[i] = 1;
            diff = vu0_sub_xyz(points[i], anchor);
            if (!(29.0f < vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(diff, diff)), saved)))) {
                u8 *target = d->target;
                s32 hit;

                func_004EE000(-1);
                hit = func_00441088(&d->center, &points[i], 0, target, 0);
                if (hit) {
                    if (hit_entry(&D_00242340)) {
                        u8 *entry = D_00242340.entry;
                        if ((u8)(entry[0x20] ^ 3) == 0)
                            func_00473A88(entry, 4, -1);
                    }
                }
                func_004EE150();
                if (!hit) {
                    continue;
                }
            }
            free[i] = 0;
        }
        best = -1;
        nearest = 100000.0f;
        for (i = 0; i < 10; i++) {
            if (free[i]) {
                vu0_q diff = vu0_sub_xyz(*(vu0_q *)(object + 0x10), points[i]);
                f32 distance = vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(diff, diff)), saved));

                if (distance < nearest) {
                    nearest = distance;
                    best = i;
                }
            }
        }
        if (best != -1) {
            d->goal = *(points + best);
            return 1;
        }
    }
    d->goal = *(vu0_q *)(object + 0x10);
    return 0;
}
