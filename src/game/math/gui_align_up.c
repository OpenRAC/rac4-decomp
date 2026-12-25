#include "common.h"
#include "names/game.h"

/* Rounds the value up to a multiple of the alignment, which must be a power of two. */
s32 gui_align_up(s32 value, s32 alignment) {
    s32 mask;

    mask = alignment - 1;
    return (value + mask) & ~mask;
}
