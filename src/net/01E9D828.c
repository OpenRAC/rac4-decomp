/* cflags: @ee296 -O2 -G0 -falign-loops=5 */
#include "common.h"

extern void func_0011A370(u8 *, u8 *, s32);
extern s32 func_01E9B2D0(s32, s32, s32 *, s32 *, s32 *, s32 *);
extern s32 func_01E9B460(s32, s32, s32);
extern s32 D_00167EF8;

typedef struct { u8 *p; s32 len; } Pair;
typedef struct { Pair data[8]; s32 f40; s32 f44; } Desc;

s32 func_01E9D828(u8 *srcp, s32 base, Desc *d) {
    s32 b0, b1, b2, b3;
    s32 rem;
    u8 *src;
    s32 avail;
    u8 *out;
    s32 n;
    s32 i;

    if (func_01E9B2D0(D_00167EF8, base + d->f40, &b0, &b1, &b2, &b3) != 0)
        return -0x222;

    src = srcp;
    rem = base;
    out = (u8 *)b0;
    avail = b1;
    if (src != 0 && rem > 0) {
        n = rem < avail ? rem : avail;
        if (n != 0) {
            func_0011A370(out, src, n);
            out += n;
            src += n;
            rem -= n;
            avail -= n;
        }
        if (avail == 0) {
            out = (u8 *)b2;
            avail = b3;
        }
        if (rem != 0) {
            func_0011A370(out, src, rem);
            out += rem;
            avail -= rem;
        }
    }

    i = 0;
    while (i < d->f44) {
        src = d->data[i].p;
        rem = d->data[i].len;
        if (src != 0) {
            if (rem > 0) {
                n = rem < avail ? rem : avail;
                if (n != 0) {
                    func_0011A370(out, src, n);
                    out += n;
                    src += n;
                    rem -= n;
                    avail -= n;
                }
                if (avail == 0) {
                    out = (u8 *)b2;
                    avail = b3;
                }
                if (rem != 0) {
                    func_0011A370(out, src, rem);
                    out += rem;
                    avail -= rem;
                }
            }
        }
        i++;
    }

    func_01E9B460(D_00167EF8, b0, b2);
    return 0;
}
