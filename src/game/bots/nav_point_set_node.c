#include "common.h"

#include "common.h"
#include "names/game.h"

typedef int u128 __attribute__((mode(TI)));

/* Copies a point and puts the node index in the low halfword of its fourth word. */
void nav_point_set_node(u8 *out, u8 *point, s32 node) {
    u128 tmp;

    tmp = *(u128 *)point;
    *(s32 *)((u8 *)&tmp + 0xC) = node & 0xFFFF;
    *(u128 *)out = tmp;
}
