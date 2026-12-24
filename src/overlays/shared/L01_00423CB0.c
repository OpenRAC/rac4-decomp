/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct { u8 pad0[0x10]; vu0_q pos; } Moby;
typedef struct { u8 pad0[0x2C]; u16 flags; } Info;
extern s32 func_L00_005A7230(vu0_q *, s32, Moby *, s32, f32);
extern Info *func_00476690(Moby *);
extern Moby *D_00247800[];

static __inline__ f32 dist2(vu0_q d) {
    vu0_q saved[1];
    vu0_q sum = vu0_reduce_xyz(vu0_square(d), vu0_ones());
    saved[0] = sum;
    return vu0_read_x(sum);
}
static __inline__ s32 near_(f32 d, f32 lim) { return d < lim; }

/* Returns the closest moby of the wanted kind within reach, or none. */
Moby *func_L01_00423CB0(Moby *self) {
    s32 i;
    s32 count;
    s32 best = -1;
    f32 nearest;

    count = func_L00_005A7230(&self->pos, 1, self, 0, 16.0f);
    nearest = 999999.0f;
    for (i = 0; i < count; i++) {
        if (D_00247800[i] != 0) {
            Info *info = func_00476690(D_00247800[i]);
            if (info != 0) {
                if (info->flags & 0x38) {
                    vu0_q d = vu0_sub_xyz(self->pos, D_00247800[i]->pos);

                    if (near_(dist2(d), nearest)) {
                        best = i;
                    }
                }
            }
        }
    }
    {
        Moby *result;
        if (best == -1) {
            result = 0;
        } else {
            result = D_00247800[best];
        }
        return result;
    }
}
