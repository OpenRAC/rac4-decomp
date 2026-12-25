/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_add_handler(s32, s32, s32);

/* Registers a handler in application class 2 and writes its ID. */
s32 dme_add_app_handler(s32 id, s32 handler) {
    return dme_add_handler(id, 2, handler);
}
