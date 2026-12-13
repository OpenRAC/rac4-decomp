/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss. BYTES 16/664 (16 words differ).
 * First differing words at +0x8, +0x20, +0x28, +0x30.
 * Review frame layout and saved registers.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_0068E180 nonmatching/pal/shared/func_L00_0068E180.c --diff
 */
#include "common.h"
typedef struct {
    s32 pad, frame, depth;
} Buffers;
extern Buffers D_001DFD70;
void func_L00_0068E180(u64 **p, s32 w, s32 h, s32 stride, s32 x, s32 y, s32 x2, s32 y2, s32 z) {
    *(*p)++ = 0x1000000000000002ULL;
    *(*p)++ = 14;
    *(*p)++ = 0;
    *(*p)++ = 63;
    *(*p)++ = (D_001DFD70.depth >> 13) | 0x31000000LL;
    *(*p)++ = 79;
    *(*p)++ = 0x1000000000000004ULL;
    *(*p)++ = 14;
    *(*p)++ = 0;
    *(*p)++ = 25;
    *(*p)++ = ((u64)(w - 1) << 16) | ((u64)(h - 1) << 48);
    *(*p)++ = 65;
    *(*p)++ = ((s64)D_001DFD70.frame >> 13) | ((u64)stride << 16) | 0xFFFFFF00000000ULL;
    *(*p)++ = 77;
    *(*p)++ = 0x70802;
    *(*p)++ = 72;
    *(*p)++ = 0x4400000000000001ULL;
    *(*p)++ = 0x5510;
    *(*p)++ = 0x306;
    *(*p)++ = ~0U >> 8;
    *(*p)++ = x | ((u64)y << 16) | ((u64)z << 32);
    *(*p)++ = x2 | ((u64)y2 << 16) | ((u64)z << 32);
    *(*p)++ = 0x1000000000008001ULL;
    *(*p)++ = 14;
    *(*p)++ = 0;
    *(*p)++ = 63;
    *(*p)++ = 0x1000000000008001ULL;
    *(*p)++ = 14;
    *(*p)++ = 0;
    *(*p)++ = 63;
}
