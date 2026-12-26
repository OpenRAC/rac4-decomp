/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

s32 http_connection_register_schemes(s32 arg0) {
    struct Pair { u32 words[2]; };
    extern struct Pair D_0016E420;
    extern s32 urischeme_register(s32, struct Pair *);
    struct Pair copy;

    copy = D_0016E420;
    return urischeme_register(arg0, &copy);
}
