/* cflags: @divpad -mvu0-use-vf0-vf6 */
/* PAL near miss. BYTES 36/528 (12 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_00640820 nonmatching/pal/shared/func_L01_00640820.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[0xBC - 0x21];
    s16 fBC;
} Moby;

typedef struct {
    u8 pad00[8];
    Moby *moby;
} Hit;

extern Hit D_00239858;
extern s32 func_004416B0(vu0_q *from, vu0_q *to, s32 flags, void *skip, s32 arg4);

/* One and a half times a vector. */
static __inline__ vu0_q half_more(const vu0_q *v)
{
    return vu0_scale_xyz(*v, vu0_const_x(0x3FC00000));
}

/* A quarter of a vector. */
static __inline__ vu0_q quarter(const vu0_q *v)
{
    return vu0_scale_xyz(*v, vu0_const_x(0x3E800000));
}

s32 func_L01_00640820(vu0_q point, vu0_q direction, s32 unused, u8 *hero)
{
    vu0_q from, to, ones, later, step;
    s32 acc;

    ones = vu0_ones();
    later = vu0_copy(ones);
    vu0_normalize_sum(&direction, vu0_sum_acc(vu0_mul(direction, direction), ones, acc));
    step = half_more((vu0_q *)(hero + 0x40));
    from = vu0_add_xyz(*(vu0_q *)(hero + 0xA0), step);
    step = half_more(&direction);
    to = vu0_add_xyz(from, step);
    if (*(s32 *)(hero + 0x1AE0) != 0) {
        vu0_q *target = *(vu0_q **)(hero + 0x2EFC);
        vu0_q way;

        way = vu0_sub_xyz(vu0_add_xyz(target[0], vu0_scale_xyz(target[0x39], vu0_scalar(0x41A00000))), from);
        vu0_normalize_sum(&way, vu0_sum_acc(vu0_mul(way, way), later, acc));
        step = half_more(&way);
        to = vu0_add_xyz(from, step);
    }
    if (func_004416B0(&from, &to, 2, 0, 0) && hero[0x2660]) {
        return 1;
    }
    from = vu0_sub_xyz(point, half_more(&direction));
    to = vu0_add_xyz(point, quarter(&direction));
    if (func_004416B0(&from, &to, 0, *(void **)(hero + 0x2EF0), 0)) {
        Moby *moby = D_00239858.moby;

        if (moby && moby->f20 != 0xFE && moby->f20 != 0xFD && moby->fBC == 0x24F3) {
            return 1;
        }
    }
    return 0;
}
