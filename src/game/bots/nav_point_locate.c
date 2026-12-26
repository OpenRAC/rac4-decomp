#include "common.h"
#include "names/game.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 nav_graph_find_area(void *, s32);

/* Copies a point and stores in its fourth word the node that `nav_graph_find_area` finds for it. */
void nav_point_locate(u8 *out, u8 *point) {
    u128 tmp;
    s32 node;

    *(u128 *)out = *(u128 *)point;
    node = nav_graph_find_area(point, 0);
    tmp = *(u128 *)out;
    *(s32 *)((u8 *)&tmp + 0xC) = node;
    *(u128 *)out = tmp;
}
