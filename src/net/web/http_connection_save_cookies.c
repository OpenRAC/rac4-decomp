/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 w[0x1FC]; } Blk;
extern void *cookie_jar_get_instance(s32);
extern void assert_fail(char *arg0, s32 arg1);
extern u8 str_chttp_cpp[];

// Copies a 0x7F0-byte block returned by `cookie_jar_get_instance` into arg0 + 0x1388 and returns 1.
s32 http_connection_save_cookies(u8 *arg0, u8 *arg1) {
    Blk *src;
    Blk *dst;

    dst = (Blk *)(arg1 + 0x1388);
    src = cookie_jar_get_instance(*(s32 *)(arg0 + 0x138));
    if (src == 0) {
        assert_fail((char *)str_chttp_cpp, 0x454);
    }
    *dst = *src;
    return 1;
}
