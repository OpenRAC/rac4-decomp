/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

extern s32 web_copy_string(s32, s32, s32);

/* Copies a string with `web_copy_string`, limited to 257 bytes. */
s32 web_request_set_url(s32 a0, s32 a1) {
    return web_copy_string(a0, a1, 0x101);
}
