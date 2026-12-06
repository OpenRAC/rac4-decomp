/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
/* C adapted from rac3-decomp func_L39_004C3BB8 */

extern void func_L00_00516E40(void *arg0);

typedef struct Type1 {
    char _p0[0x24];
    struct Type1 *f24;
} Type1;

typedef struct {
    char _p0[0xC];
    Type1 *fC;
    Type1 *f10;
    Type1 *f14;
} Type2;

/* Replaces both request heads and releases the lists no longer used. */
void func_L00_004FF9B8(Type2 *arg0, Type1 *arg1, Type1 *arg2)
{
    if (arg0->f14 != NULL) {
        if (arg0->f10 == arg0->f14) {
            arg0->f10 = arg0->f10->f24;
            arg0->f14->f24 = NULL;
        }
    }
    if (arg0->fC != NULL && arg0->fC != arg1) {
        func_L00_00516E40(arg0->fC);
    }
    if (arg0->f10 != NULL && arg0->f10 != arg2 && arg0->fC != arg0->f10) {
        func_L00_00516E40(arg0->f10);
    }
    arg0->fC = arg1;
    arg0->f10 = arg2;
}
