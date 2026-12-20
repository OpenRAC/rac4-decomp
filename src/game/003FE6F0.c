/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

/* PAL donor: src/pal/game/003FE6F0.c at 62550176. */

typedef struct { s32 f0; s32 f4; } Pair;
typedef struct { char _p0[0xC]; s32 fC; Pair *f10; } Type1;
extern s32 func_003FEB00(Type1 *, Pair **, s32);

// Grows the pair array by one slot and appends (a, b) when the growth succeeds.
s32 func_003FE6F0(Type1 *o, s32 a, s32 b) {
    Pair **p = &o->f10;
    s32 r = func_003FEB00(o, p, o->fC * 8 + 8);
    if (r == 0) {
        (*p)[o->fC].f0 = a;
        (*p)[o->fC].f4 = b;
        o->fC++;
    }
    return r;
}
