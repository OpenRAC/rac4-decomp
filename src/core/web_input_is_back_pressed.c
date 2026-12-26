/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern u32 web_input_get_action(s32, s32, s32);

/* Returns 1 if `web_input_get_action`(x, 17, 17) is nonzero, else 0. */
s32 web_input_is_back_pressed(s32 x) {
    return web_input_get_action(x, 0x11, 0x11) != 0;
}
