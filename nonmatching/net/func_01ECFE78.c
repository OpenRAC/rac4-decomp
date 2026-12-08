/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
/*
 * Masked match, 148 bytes. NTSC-U relocations pass. PAL still needs
 * D_00167F3C mapped to 0x00167FBC; the tracked caller also has a void
 * callback declaration.
 * Check: python3 tools/check_func.py --version us func_01ECFE78 nonmatching/net/func_01ECFE78.c --diff
 */
#include "common.h"

typedef struct { char _p0[0x474]; s32 f474; } Sess;
typedef struct { void *f0; u32 f4; s32 f8; } Out;
typedef struct { char _p0[0x70]; s32 (*f70)(s32, u32, s32 *); } Api;
extern Api *D_00167F3C;
extern s32 func_01EA42D8(s32);
typedef struct Type1 Type1;
typedef struct Type2 Type2;
extern Type2 *func_01ED2458(Type1 *);

s32 func_01ECFE78(Sess *s, u32 v, Out *o) {
    s32 r = 0x17;
    s32 sp0;
    Type2 *channel;
    u32 m;

    sp0 = 0;
    if (o == 0) {
        return r;
    }
    o->f0 = s;
    o->f4 = v;
    o->f8 = 0;
    if (s == 0) {
        return r;
    }
    channel = func_01ED2458((Type1 *)s);
    m = v & 0xFF;
    if (channel == 0) {
        return 0x17;
    }
    r = func_01EA42D8(D_00167F3C->f70(s->f474, m, &sp0));
    o->f8 = sp0;
    return r;
}
