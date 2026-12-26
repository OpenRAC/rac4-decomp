/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char b[2032]; } Blob1;
extern void *cookie_jar_get_instance();
extern void assert_fail(char *arg0, s32 arg1);
extern u8 str_chttp_cpp[];

/* copies a 2032-byte block from arg1 into the object looked up from arg0 */
s32 http_connection_restore_cookies(char *arg0, char *arg1) {
    Blob1 *src = (Blob1 *)(arg1 + 0x1388);
    Blob1 *dst = cookie_jar_get_instance(*(s32 *)(arg0 + 0x138));
    if (dst == 0) {
        assert_fail(str_chttp_cpp, 0x44A);
    }
    *dst = *src;
    return 1;
}
