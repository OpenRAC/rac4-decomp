/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Moby;

typedef struct {
    s32 pad0[2];
    s32 kind;
} Info;

extern Info *func_0048F440(Moby *);
extern Moby *D_0028D220[];

/* The square of the distance between two points. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q sum[1];
    s32 acc;

    sum[0] = vu0_sum_acc(vu0_square(vu0_sub_xyz(a, b)), vu0_ones(), acc);
    return vu0_read_x(sum[0]);
}

/* The object of kind 1 in the list that is closest to a point, or 0. */
Moby *func_L01_005A8B48(vu0_q point) {
    Moby *best = 0;
    f32 least = 1e+08f;
    s32 i;

    for (i = 0; i < 0x200 && D_0028D220[i] != 0; i++) {
        Moby *moby = D_0028D220[i];
        Info *info = func_0048F440(moby);

        if (info != 0 && info->kind == 1) {
            f32 distance = distance2(moby->position, point);

            if (distance < least) {
                best = moby;
                least = distance;
            }
        }
    }
    return best;
}
