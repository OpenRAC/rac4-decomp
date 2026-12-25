/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern void nav_point_locate(u8 *, u8 *);

/* Copies the point into the path's start position and stores there the node that holds it. */
void nav_path_set_start(u8 *path, u8 *point) {
    nav_point_locate(path + 0x10, point);
}
