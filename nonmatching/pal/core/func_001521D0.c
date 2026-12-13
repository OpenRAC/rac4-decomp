/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 23/372 (7 words differ).
 * First differing words at +0x10C, +0x110, +0x114, +0x118.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_001521D0__pal nonmatching/pal/core/func_001521D0.c --diff
 */
#include "common.h"

extern s32 func_0011D5D8(const char *, ...);
extern void func_00126BE0(s32);
extern s32 func_0012A918(void *);
extern void func_00152E58(void *);
extern s32 func_0012A718(void *, s32, s32, void *, s32, void *, s32, void (*)(void *), void *);
extern s32 D_0016F954[], *D_0016F95C[], D_0016F964[];
extern char D_001A4280[], D_001A42A8[], D_001A42D8[], D_001A4318[];
extern s32 D_001B9380[];
typedef struct {
    u8 *dst;
    s32 *len;
} Context;
extern Context D_001B9530;

s32 func_001521D0__pal(s32 id, s32 mode, u8 *dst, s32 *len) {
    s32 *p, *buffer;
    s32 size;
    if (D_0016F964[0] == -1)
        return 0x8000000A;
    if (dst == NULL) {
        func_0011D5D8(D_001A4280);
        return 0x80000004;
    }
    if (len == NULL || D_0016F954[0] < *len) {
        func_0011D5D8(D_001A42A8);
        return 0x80000004;
    }
    if (func_0012A918(D_001B9380)) {
        func_0011D5D8(D_001A42D8);
        return 0x80000008;
    }
    func_00126BE0(D_0016F964[0]);
    p = D_0016F95C[0];
    p[3] = id;
    p[8] = *len;
    ((u8 *)p)[0x12] = mode;
    size = ((*len + 63) >> 4) << 4;
    buffer = D_0016F95C[0];
    D_001B9530.dst = dst;
    D_001B9530.len = len;
    if (func_0012A718(D_001B9380, 8, 1, buffer, 0x30, buffer, size, func_00152E58, &D_001B9530) == 0)
        return 0;
    *len = 0;
    func_0011D5D8(D_001A4318);
    return 0x80000000;
}
