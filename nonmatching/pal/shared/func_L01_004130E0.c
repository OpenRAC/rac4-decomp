/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns */
/* PAL SCES_532.85 near miss. BYTES 3/248 (3 words differ).
 * First differing words at +0x54, +0x68, +0x6C.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_004130E0 nonmatching/pal/shared/func_L01_004130E0.c --diff
 */
#include "vu0.h"
typedef struct {
    u8 pad[0xA0];
    vu0_q pos;
} Player;
extern Player *func_00511CC0(s32);
extern int func_0047C6F8(vu0_q, f32, f32 *);
extern s32 *D_0021DE2C;

int func_L01_004130E0(u8 *obj, vu0_q *point) {
    vu0_q scratch[1];
    vu0_q delta, sum;
    s32 i;
    f32 radius;
    if (!obj[0x31])
        return 0;
    radius = 36.0f;
    i = func_0047C6F8(vu0_set_w(*point, vu0_w_const(0x3F00)), radius, NULL);
    if (!i)
        return 0;
    for (i = 0; i < *D_0021DE2C; i++) {
        delta = vu0_sub_xyz(func_00511CC0(i)->pos, *point);
        sum = vu0_reduce_xyz(vu0_mul(delta, delta), vu0_ones());
        scratch[0] = sum;
        if (vec_x(sum) < radius)
            return 1;
    }
    return 0;
}
