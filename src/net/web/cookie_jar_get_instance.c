/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x7F0]; s32 heap; } CookieJar;
extern void *heap_alloc(s32, s32, s32, s32, void *);
extern void assert_fail(void *, s32);
extern void *libc_memset(void *, s32, u32);
extern CookieJar *cookie_jar;
extern char str_ccookie_cpp[];

/* Returns the cookie store, allocating it from the given heap and clearing its 16 entries on
   first use. */
CookieJar *cookie_jar_get_instance(s32 heap)
{
    if (cookie_jar == NULL) {
        cookie_jar = (CookieJar *)heap_alloc(heap, 0x7F4, 0, 0x18, str_ccookie_cpp);
        if (cookie_jar == NULL) {
            assert_fail(str_ccookie_cpp, 0x19);
        }
        libc_memset(cookie_jar, 0, 0x7F0);
        cookie_jar->heap = heap;
    }
    return cookie_jar;
}
