#include "common.h"
#include "vu0.h"
#include "names/game.h"

/* Copies the point into the path's end position and returns 1. */
s32 nav_path_set_end(void *path, vu0_q *point) {
    *(vu0_q *)((u8 *)path + 0x20) = *point;
    return 1;
}
