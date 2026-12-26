/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { char _p0[0x7F0]; s32 heap; } CookieJar;
extern void *heap_alloc(s32, s32, s32, s32, void *);
extern void assert_fail(void *, s32);
extern void *libc_memset(void *, s32, u32);
extern CookieJar *cookie_jar;
extern char D_0019C580[];

/* Returns the singleton record, allocating and clearing it on first use and storing its owner. */
CookieJar *func_01EEFEB8__pal(s32 heap) {
    if (cookie_jar == 0) {
        cookie_jar = heap_alloc(heap, 0x7F4, 0, 0x18, D_0019C580);
        if (cookie_jar == 0) {
            assert_fail(D_0019C580, 0x19);
        }
        libc_memset(cookie_jar, 0, 0x7F0);
        cookie_jar->heap = heap;
    }
    return cookie_jar;
}
