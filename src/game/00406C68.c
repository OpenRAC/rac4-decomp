/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"

typedef struct {
    u8 f0[0x10];
    u8 f10[0x38];
    s32 f48;
    u8 f4C[0xC];
    s32 f58;
    u8 f5C[8];
    u32 f64;
    u8 f68[4];
    u32 f6C;
    u8 *f70;
    u32 f74;
} Type1;

extern s32 func_004074A8();
extern s32 func_004074F8(void *, s32, s32);

/* By state: pad the buffer and flush it (1), or check it is empty (0) / reset (2); then finish via func_004074F8 */
s32 func_00406C68(Type1 *o, s32 a1, s32 *a2, u32 a3, s32 a4, s32 a5) {
    u32 i;
    u32 n;
    s32 r;

    switch (o->f64) {
    case 0:
        if (o->f6C != 0) return 0x20D;
        *a2 = 0;
        break;
    case 1:
        if (a3 < o->f74) return 0x20D;
        n = o->f74 - o->f6C;
        for (i = o->f6C; i < o->f74; i++) {
            o->f70[i] = n;
        }
        r = func_004074A8(o->f10, o->f48, o->f58, a1, a2, o->f70, o->f74, a5);
        if (r != 0) return r;
        o->f6C = 0;
        break;
    case 2:
        *a2 = 0;
        break;
    default:
        return 0x217;
    }
    return func_004074F8(o->f10, o->f48, o->f58);
}
