/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
/* C adapted from rac3-decomp func_L39_004C4D48 */

typedef struct {
    char _p0[0x10];
    void *f10;
    void *f14;
} Type1;

extern void func_L00_004F84C8(s32, s32, s32, s32, s32);
extern void *func_00515CD8(void);
extern void *func_L00_00516768(s32);
extern void *func_L00_00516DC0(void *);
extern void *func_L00_00516D40(void *, void *);
extern s32 func_L00_00516C48(void *, s32, s32, s32);
extern s32 func_L00_00516C28(void *, s32, s32, s32);

s32 func_L00_00500B48(Type1 *s, s32 arg1) {
    void *h;

    if (s->f14 == 0) {
        h = func_L00_00516768((s32)func_00515CD8());
        if (h == 0) {
            return 0;
        }
        s->f14 = h;
    } else {
        h = s->f14;
        if (h == s->f10) {
            s->f10 = func_L00_00516DC0(h);
        }
    }
    func_L00_00516C48(h, 1, 0, 0);
    if (func_L00_00516C28(h, 0x75, 0x800, 1) == 0 && func_L00_00516C28(h, 0x75, 1, 0) == 0) {
        func_L00_004F84C8(0x14, 0xB8, 0x807, 0, 0);
        return 0;
    }
    if (arg1 != 0) {
        if (s->f10 != h) {
            s->f10 = func_L00_00516D40(h, s->f10);
        }
    } else if (s->f10 == h) {
        s->f10 = func_L00_00516DC0(h);
    }
    return 1;
}
