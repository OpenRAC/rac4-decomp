/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/resident_data.h"

extern s32 web_manager[];

// Returns the word stored at `web_manager`.
s32 func_01EEE12C(void) {
    return web_manager[0];
}
