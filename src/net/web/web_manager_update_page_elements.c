/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

extern s32 web_page_tick_elements(s32);

/* Forwards the page argument to `web_page_tick_elements`. */
s32 web_manager_update_page_elements(s32 a0, s32 page) {
    return web_page_tick_elements(page);
}
