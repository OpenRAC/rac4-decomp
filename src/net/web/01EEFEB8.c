/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x7F0]; s32 f7F0; } Type1;
extern void *func_01EF04A4(s32, s32, s32, s32, void *);
extern void assert_fail(void *, s32);
extern void *libc_memset(void *, s32, u32);
extern Type1 *cookie_jar;
extern char D_0019C500[];

/* Returns the cookie store, allocating it from the given heap and clearing its 16 entries on
   first use. */
Type1 *func_01EEFEB8(s32 heap)
{
    if (cookie_jar == NULL) {
        cookie_jar = (Type1 *)func_01EF04A4(heap, 0x7F4, 0, 0x18, D_0019C500);
        if (cookie_jar == NULL) {
            assert_fail(D_0019C500, 0x19);
        }
        libc_memset(cookie_jar, 0, 0x7F0);
        cookie_jar->f7F0 = heap;
    }
    return cookie_jar;
}
