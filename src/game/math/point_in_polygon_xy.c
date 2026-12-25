#include "common.h"
#include "names/game.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec_004432C0;

/* from rac3-decomp's func_L01_004463F8 */
s32 point_in_polygon_xy(Vec_004432C0 *point, Vec_004432C0 *vertices, s32 count) {
    s32 i;
    s32 j = 0;
    s32 inside = 0;
    for (i = 0; i < count; i++) {
        j++;
        if (j == count) {
            j = 0;
        }
        if ((vertices[i].y < point->y && point->y <= vertices[j].y) || (vertices[j].y < point->y && point->y <= vertices[i].y)) {
            if (vertices[i].x + (point->y - vertices[i].y) / (vertices[j].y - vertices[i].y) * (vertices[j].x - vertices[i].x) < point->x) {
                inside = !inside;
            }
        }
    }
    return inside;
}
