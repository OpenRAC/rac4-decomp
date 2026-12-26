/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

extern s32 web_copy_string(u8*, s32, s32);

/* Copies a string into the member at +0x224, limited to 32 bytes. */
s32 web_request_set_user_name_field(u8 *a0, s32 a1) {
    return web_copy_string(a0 + 0x224, a1, 0x20);
}
