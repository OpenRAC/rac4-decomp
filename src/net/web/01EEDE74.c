/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { char *f0; char *f4; } Type1;
extern char D_0019C3A8[];
extern void libc_memset(void *, s32, s32);
extern s32 libc_vsprintf(u8 *str, s32 fmt, s32 ap);
extern void assert_fail(char *arg0, s32 arg1);

/* Formats into a buffer of limited size and logs when it did not fit. */
s32 func_01EEDE74(u8 *buf, s32 size, s32 fmt, ...)
{
    Type1 ap;
    s32 r;

    ap.f0 = (char *)__builtin_next_arg(fmt) - 40;
    if (!buf) assert_fail(D_0019C3A8, 0x71);
    libc_memset(buf, 0, size);
    r = libc_vsprintf(buf, fmt, (s32)ap.f0);
    if (r == -1 || r >= size) assert_fail(D_0019C3A8, 0x76);
    return r;
}
