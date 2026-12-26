/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char *next_argument; char *f4; } VarArgPointer;
extern char str_svostring_cpp[];
extern void libc_memset(void *, s32, s32);
extern s32 libc_vsprintf(u8 *str, s32 fmt, s32 ap);
extern void assert_fail(char *arg0, s32 arg1);

/* Formats into a buffer of limited size and logs when it did not fit. */
s32 web_format_string_bounded(u8 *buf, s32 size, s32 fmt, ...)
{
    VarArgPointer ap;
    s32 r;

    ap.next_argument = (char *)__builtin_next_arg(fmt) - 40;
    if (!buf) assert_fail(str_svostring_cpp, 0x71);
    libc_memset(buf, 0, size);
    r = libc_vsprintf(buf, fmt, (s32)ap.next_argument);
    if (r == -1 || r >= size) assert_fail(str_svostring_cpp, 0x76);
    return r;
}
