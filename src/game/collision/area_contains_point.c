#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef int u128 __attribute__((mode(TI)));

s32 cuboid_contains_point(void *arg0, s32 arg1, s32 arg2);
s32 point_in_polygon_xy(void *, void *, s32);
s32 cylinder_contains_point(u128 arg0, s32 arg1, s32 arg2);
s32 sphere_volume_contains_point(u128 arg0, s32 arg1, s32 arg2);
s32 point_in_sphere(u128 arg0, void *arg1);

extern u8 *level_areas;
extern s32 *level_splines[];

typedef struct {
    u8 pad0[0x10];
    s16 n10;
    s16 n12;
    s16 n14;
    s16 n16;
    s32 pad18;
    s32 *l1C;
    s32 *l20;
    s32 *l24;
    s32 *l28;
} Area;

/* Tells whether a point lies in an area: inside the area's bounds and then inside any of its
   cuboids, spheres, cylinders or spline polygons. */
s32 area_contains_point(u128 point, s32 area_index) {
    Area *e;
    s32 off;
    s32 i;
    s32 *p;

    if (area_index < 0 || area_index >= *(s32 *)level_areas) {
        return 0;
    }
    off = area_index * 0x30 + 0x20;
    if (point_in_sphere(point, level_areas + off) == 0) {
        return 0;
    }
    e = (Area *)(level_areas + off);
    for (i = 0; i < e->n12; i++) {
        if (cuboid_contains_point(&point, e->l20[i], 0)) {
            return 1;
        }
    }
    for (i = 0; i < e->n14; i++) {
        if (sphere_volume_contains_point(point, e->l24[i], 0)) {
            return 1;
        }
    }
    for (i = 0; i < e->n16; i++) {
        if (cylinder_contains_point(point, e->l28[i], 0)) {
            return 1;
        }
    }
    for (i = 0; i < e->n10; i++) {
        p = level_splines[e->l1C[i]];
        if (point_in_polygon_xy(&point, p + 4, *p)) {
            return 1;
        }
    }
    return 0;
}
