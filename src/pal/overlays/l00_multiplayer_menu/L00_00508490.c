/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct { s32 f0; void *f4; s32 f8; s32 fC; s32 f10; } Type1;
extern Type1 *func_L00_00508528__pal(s32);
extern void *func_L00_004FB200(void *, s32, s32);
extern void func_0011A370(void *, void *, s32);

/* Clones a word list: allocates a new header, resizes its buffer, copies the words and the remaining fields. */
Type1 *func_L00_00508490(Type1 *src) {
    Type1 *dst = func_L00_00508528__pal(src->f10);
    void *buf;

    if (dst != 0) {
        buf = func_L00_004FB200(dst->f4, src->fC << 2, 0);
        if (buf != 0) {
            dst->f4 = buf;
            dst->f0 = src->f0;
            func_0011A370(buf, src->f4, src->f0 << 2);
            dst->f8 = src->f8;
            dst->fC = src->fC;
            dst->f10 = src->f10;
            return dst;
        }
    }
    return 0;
}
