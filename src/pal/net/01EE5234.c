/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

s32 func_01EE5234(s32 arg0) {
    struct Pair { u32 words[2]; };
    extern struct Pair D_0016E3F8;
    extern s32 func_01F07094(s32, struct Pair *);
    struct Pair copy;

    copy = D_0016E3F8;
    return func_01F07094(arg0, &copy);
}
