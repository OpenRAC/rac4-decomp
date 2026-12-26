/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

extern s32 web_page_dispatch_message(s32);

/* Passes its third argument to `web_page_dispatch_message`; same body as `svml_message_handler_handle_node`. */
s32 xml_message_handler_handle_node(s32 a0, s32 a1, s32 a2) {
    return web_page_dispatch_message(a2);
}
