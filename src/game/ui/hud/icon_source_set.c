/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x8];
    s32 f8;
};

s32 func_0045EB60(s32, s32);

/* Looks up the icon source for the two keys, stores it and returns whether one was found. */
s32 icon_source_set(Type1 *icon, s32 arg1, s32 arg2) {
    s32 source;

    source = func_0045EB60(arg1, arg2);
    icon->f8 = source;
    return source != 0;
}
