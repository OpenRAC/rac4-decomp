/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 web_manager[];

// Returns the word stored at `web_manager`.
s32 web_get_manager(void) {
    return web_manager[0];
}
