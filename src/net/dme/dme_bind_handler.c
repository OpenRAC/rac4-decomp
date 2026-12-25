/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef s32 (*Handler)();

extern s32 dme_set_handler(u32, u32, s32);

/* Installs a handler at a fixed ID and class. Returns 0, or 0x1E on failure. */
s32 dme_bind_handler(u32 id, u32 kind, Handler handler) {
    return (dme_set_handler(id, kind, (s32)handler) == 0) ? 0 : 0x1E;
}
