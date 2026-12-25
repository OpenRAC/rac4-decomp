#include "common.h"
#include "names/game.h"

void nav_point_locate(s32);                               /* extern */

/* Calls nav_point_locate with the address 0x10 bytes into its argument. */
void func_L00_00603EC8(s32 object) {
    nav_point_locate(object + 0x10);
}
