/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 a; s32 b; s32 c; s32 d; s32 e; s32 f; } Type1;
/* Returns a structure made of its six arguments; used as a message address. */
Type1 func_01EDB3E0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    Type1 s;
    s.a = a;
    s.b = b;
    s.c = c;
    s.d = d;
    s.e = e;
    s.f = f;
    return s;
}
