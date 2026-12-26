/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004F1498). */
typedef struct {
    s32 f0;
    s32 f4;
    u32 hi;
    u32 lo;
    s32 ns;
} CryptoTime;

typedef struct {
    s32 hi;
    u32 lo;
    u32 ns;
} TimeValue;

extern void *crypto_lib_state_get(void);
extern long func_0012F7E0(long, long);
extern long func_0012EF00(long, long);

/* Adds a number of milliseconds to a time value and stores the result. A null source means the
   base time of the globals. Returns 0 or an error code. */
s32 crypto_time_add_ms(CryptoTime *out, CryptoTime *time, long ms) {
    s32 result = 0;
    s32 carry = 0;
    void *ctx = crypto_lib_state_get();
    TimeValue *s;
    TimeValue *d;
    s32 ns, sec;
    u32 n;
    u32 os;
    s32 adj;

    if (out == 0) {
        result = 0x2721;
    } else {
        s = (time == 0) ? (TimeValue *)((u8 *)ctx + 0x230) : (TimeValue *)&time->hi;
        d = (TimeValue *)&out->hi;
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
    return result;
}
