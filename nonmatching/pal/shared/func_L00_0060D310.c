/* cflags: -mvu0-use-vf0-vf3 */
/* PAL SCES_532.85 near miss. BYTES 3/308 (3 words differ).
 * First differing words at +0xB0, +0xB4, +0xC0.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_0060D310 nonmatching/pal/shared/func_L00_0060D310.c --diff
 */
#include "ee_color.h"
#include "vu0.h"
extern s32 func_00453D20(s16 *);
extern void func_004915B0(u8 *);
void func_L00_0060D310(u8 *p) {
    f32 *s = (f32 *)(p + 32);
    vu0_q v, t;
    u32 color;
    s[7] += -.048f;
    if (s[7] <= 0.f || func_00453D20((s16 *)(p + 10))) {
        func_004915B0(p);
        return;
    }
    *(f32 *)(p + 12) += 14400.001f;
    if (s[6] < .225f)
        s[6] += .058080003f;
    color = *(u16 *)(p + 4) | ee_rgb(0, 0, (int)(s[6] * 255.f)) | ee_alpha((int)(s[7] * 255.f));
    v = *(vu0_q *)(p + 32);
    *(vu0_q *)(p + 16) = vu0_add_xyz(*(vu0_q *)(p + 16), v);
    *(vu0_q *)(p + 32) = vu0_scale_xyz(v, vu0_scalar(0x3F6147AE));
    *(u32 *)(p + 4) = color;
    p[8]--;
}
