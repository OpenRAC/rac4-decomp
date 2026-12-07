/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Type1 {
    s32 f0;
    s32 f4;
    char _p8[0x1C];
    u32 f24;
} Type1;

extern s32 func_L00_00514EC0(Type1 *);
extern s32 func_L00_00514FB0(s32, s32, Type1 *);
extern s32 func_L00_004F0820(s32 *);
extern s32 func_L00_00515110(Type1 *);
u32 func_L00_004F1710(u32 value);

/* Checks and reads the record p for a request of the given kind: sets *fresh when the read returned 0,
 * runs the kind 5 handler on p->f4 or validates p otherwise, then stores the converted p->f24 in *out. */
s32 func_L00_00515200(s32 kind, s32 arg1, u32 *out, Type1 *p, s32 *fresh)
{
    s32 r;

    if (func_L00_00514EC0(p) < 0) {
        return -0x6A;
    }
    r = func_L00_00514FB0(kind, arg1, p);
    if (r < 0) {
        return -0x6A;
    }
    if (r == 0) {
        *fresh = 1;
    }
    if (kind == 5) {
        func_L00_004F0820(&p->f4);
    } else if (func_L00_00515110(p) < 0) {
        return -0x6A;
    }
    *out = func_L00_004F1710(p->f24);
    return 0x28;
}
