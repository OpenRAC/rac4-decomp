/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[8];
    vu0_q f10[1];
} Path;

extern Path *D_00297680[];

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q offset = vu0_sub_xyz(a, b);
    s32 acc;

    offset = vu0_mul(offset, offset);
    return vu0_read_x(vu0_sqrt(vu0_sum_acc(offset, vu0_ones(), acc), saved));
}

/* Stores the distance to the next point in the w of every point of a path, once unless told to do it again. */
void func_L01_005D62C8(s32 index, s32 again) {
    Path *path;
    f32 length;
    s32 i;

    if (index != -1) {
        path = D_00297680[index];
        if (path->f4 == 0 || again) {
            for (i = 0; i < path->f0 - 1; i++) {
                length = distance(path->f10[i], ((vu0_q *)path)[(i + 1) % path->f0 + 1]);
                path->f10[i] = vu0_set_w(path->f10[i], vu0_w_float(length));
            }
            path->f4 = 1;
        }
    }
}
