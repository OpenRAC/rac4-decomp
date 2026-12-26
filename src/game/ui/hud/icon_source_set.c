/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct Icon Icon;
struct Icon {
    char _p0[0x8];
    s32 source;
};

s32 hud_group_find_element(s32, s32);

/* Looks up the icon source for the two keys, stores it and returns whether one was found. */
s32 icon_source_set(Icon *icon, s32 arg1, s32 arg2) {
    s32 source;

    source = hud_group_find_element(arg1, arg2);
    icon->source = source;
    return source != 0;
}
