/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct CookieJar CookieJar;
struct CookieJar {
    char _p0[0x7F0];
    s32 heap;
};

s32 heap_free(s32, s32);
s32 assert_fail(void *, s32);
extern s32 cookie_jar[];
extern s32 str_ccookie_cpp[];

/* Frees the cookie store to its heap and clears the global pointer. */
void cookie_jar_destroy(CookieJar *jar) {
    if (cookie_jar[0] == 0) {
        assert_fail(str_ccookie_cpp, 0x122);
    }
    heap_free(jar->heap, cookie_jar[0]);
    cookie_jar[0] = 0;
}
