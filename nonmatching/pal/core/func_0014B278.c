/* cflags: -fno-opt-stack */
/* Not matched: PAL SCES_532.85.
 * BYTES 4/260 (2 words differ).
 * Only the order of two loads before the func_0014B380 call differs: retail loads $f13 (pair[1]) before
 * $f12 (arg1->f30), ours the other way round.
 * Reproduce: python3 tools/check_func.py --version pal func_0014B278 nonmatching/pal/core/func_0014B278.c --diff
 */
#include "common.h"

typedef struct Type1 {
    s32 f0;
    u8 pad4[0x18];
    f32 f1C;
    u8 pad20[0x10];
    f32 f30;
    f32 f34;
} Type1;

typedef struct Type2 {
    f32 f0;
    f32 f4;
    f32 f8[2];
} Type2;

extern f32 func_0014B500(f32 first, f32 second, f32 third, f32 fourth);
extern void func_0014B490(s32 arg0, f32 *arg1, s32 *arg2, s32 arg3, f32 arg4);
extern f32 func_0014B5D8(f32 *arg0, s32 arg1, f32 *arg2, f32 arg3, f32 arg4);
extern f32 func_0014B380(f32 *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);

void func_0014B278(Type1 *arg1, Type2 *arg2, s32 arg3, s16 arg4, f32 arg6, s32 arg5) {
    f32 buf[264];
    s32 count;
    f32 level;
    f32 scale;
    f32 result;
    f32 *pair;

    pair = arg2->f8;
    scale = func_0014B500(arg1->f34, pair[0], arg1->f30, pair[1]);
    if (arg5 == 1) {
        scale += scale;
    }
    func_0014B490(arg1->f0, buf, &count, arg3, scale);
    result = func_0014B5D8(buf, count, &level, scale, 0.1f);
    arg2->f0 = result;
    if (arg5 == 1) {
        arg2->f0 = result * 0.5f;
    }
    arg2->f4 = func_0014B380(&arg1->f1C, arg1->f30, pair[1], arg6, level);
}
