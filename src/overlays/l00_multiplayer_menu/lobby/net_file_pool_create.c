/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/levels.h"

extern void net_file_pool_init(u32 *);

/* Sets up a buffer header: stores the amount and the aligned data address behind it, then initialises it. */
u32 *net_file_pool_create(u32 *s, s32 unused, s32 amount)
{
    register u32 p __asm__("$4"); /* FAKEMATCH: a pin; local-alloc serves p last and gives it $v1, the disc gives that to the 4. */
    u32 align;
    u32 rem;

    align = 4;
    s[0] = amount;
    p = (u32)s + 0x10;
    rem = p % align;
    if (rem != 0) {
        p += align - rem;
    }
    s[1] = p;
    net_file_pool_init(s);
    return s;
}
