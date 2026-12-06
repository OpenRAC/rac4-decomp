/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004F1498). */
typedef struct {
    s32 f0;
    s32 f4;
    u32 hi;
    u32 lo;
    s32 ns;
} Type2;

typedef struct {
    s32 hi;
    u32 lo;
    u32 ns;
} Type3;

extern void *func_L00_00517808(void);
extern long func_0012F7E0(long, long);
extern long func_0012EF00(long, long);

s32 func_L00_0052D298(Type2 *dst, Type2 *src, long ms) {
    s32 r = 0;
    s32 carry = 0;
    void *ctx = func_L00_00517808();
    Type3 *s;
    Type3 *d;
    s32 ns, sec;
    u32 n;
    u32 os;
    s32 adj;

    if (dst == 0) {
        r = 0x2721;
    } else {
        s = (src == 0) ? (Type3 *)((u8 *)ctx + 0x230) : (Type3 *)&src->hi;
        d = (Type3 *)&dst->hi;
        ns = func_0012F7E0(ms, 1000) * 1000000;
        sec = func_0012EF00(ms, 1000);
        if (s->hi < 0) {
            ns = -ns;
        }
        if (ns < 0 && s->ns < (u32)-ns) {
            sec--;
            adj = ns + 1000000000;
            d->ns = s->ns + adj;
        } else {
            n = s->ns + ns;
            d->ns = n;
            if (n > 999999999) {
                sec++;
                d->ns = n - 1000000000;
            }
        }
        os = s->lo;
        d->lo = os + sec;
        if (sec > 0 && d->lo < os) {
            carry = 1;
        } else if (sec < 0) {
            carry = (os < d->lo) ? -1 : 0;
        }
        d->hi = s->hi + carry;
    }
    return r;
}
