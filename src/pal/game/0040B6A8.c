/* cflags: -O2 -G0 -fno-strict-aliasing @ee296 @eeas */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050DB28. */
#include "common.h"

extern char *func_00403330(char *, char *, s32);
typedef struct S { char *buf; s32 len; } S;
typedef struct T { s32 pad0; S *s; } T;
extern char *func_004033B0(s32);

s32 func_0040B6A8__pal(T *a, char *b, s32 c)
{
    S *s;
    char *m;
    if (a->s->buf != 0)
        return 0x804;
    m = func_004033B0(c);
    a->s->buf = m;
    if (m == 0)
        return 0x803;
    s = a->s;
    s->len = c;
    func_00403330(s->buf, b, c);
    return 0;
}
