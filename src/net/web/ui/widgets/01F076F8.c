/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

extern s32 web_copy_string(u8*, s32, s32);

/* Copies a string into the member at +0x244, limited to 32 bytes. */
s32 func_01F076F8(u8 *a0, s32 a1) {
    return web_copy_string(a0 + 0x244, a1, 0x20);
}
