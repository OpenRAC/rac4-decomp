/* cflags: -mvu0-use-vf0-vf3 */
/* PAL SCES_532.85 near miss. BYTES 0/92 after relocation masking. Interface or input assumptions under review.
 * The five arguments passed to func_L01_005A7B30 disagree with its current three-argument declaration.
 * Reproduce with python3 tools/check_func.py --version pal func_L02_004D1318 nonmatching/pal/shared/func_L02_004D1318.c --diff
 */
#include "vu0.h"

extern void func_L01_005A7B30(u8 *, s32, s32, s32, s32);
extern void func_00473A88(u8 *, s32, s32);

void func_L02_004D1318(u8 *arg0) {
    vu0_q vec0;
    vu0_q vec1;
    vu0_q vec2;

    func_L01_005A7B30(arg0, 2, 1, 1, 0);
    vec0 = vu0_rotated_axis();
    vec1 = vu0_rotate_lanes(vec0);
    *(vu0_q *)(arg0 + 0xE0) = vec0;
    vec2 = vu0_rotate_lanes(vec1);
    *(vu0_q *)(arg0 + 0xD0) = vec1;
    *(vu0_q *)(arg0 + 0xC0) = vec2;
    func_00473A88(arg0, 1, -1);
}
