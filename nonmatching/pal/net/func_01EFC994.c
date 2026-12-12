/* cflags: @ee296 -Os -G0 -mno-split-addresses -Wa,-mips4 */
/* PAL SCES_532.85 near miss. BYTES 11/128 (4 words differ).
 * First differing words at +0x1C, +0x48, +0x50, +0x58.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01EFC994 nonmatching/pal/net/func_01EFC994.c --diff
 */
#include "common.h"
typedef struct Net Net;
typedef struct { u8 pad[0x7C]; f32 (*measure)(Net *, s32, s32); } Methods;
struct Net { u8 pad[0xB0]; Methods *v; s32 x; char text[0x208]; s32 end; u8 p[24]; s32 a,b; u8 q[0x200]; f32 width; };
extern s32 func_01EFCE48(char *, s32);
void func_01EFC994(Net *n) {
    f32 (*fn)(Net *,s32,s32) = n->v->measure;
    s32 a = n->a;
    goto test;
again:
    {
        char *p = n->text;
        n->a = func_01EFCE48(p, n->a);
        n->b = func_01EFCE48(p, n->b);
        fn = n->v->measure;
        a = n->a;
    }
test:
    if (fn(n, a, n->end) > n->width) goto again;
}
