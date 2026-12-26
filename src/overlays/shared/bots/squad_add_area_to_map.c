#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void box_matrix_get_corners(void *, f32 *, f32 *, f32 *, f32 *, s32, s32);
extern s32 tactical_query_add_shape(s32 arg0, void *arg1);
extern s32 tactical_shape_set_rect(u8 *a0, f32 x, f32 y, f32 z, f32 w);
extern u8 *level_areas_short;
extern u8 *level_cuboids_short;
extern u8 tactical_paint_shape_short[];

/* Adds the positions of every node in path n to the owner's list. */
void squad_add_area_to_map(u8 *a0, s32 n) {
    f32 v[4];
    u8 *path;
    s32 i;

    i = 0;
    path = level_areas_short + (n * 0x30 + 0x20);
    for (; i < *(s16 *)(path + 0x12); i++) {
        box_matrix_get_corners(level_cuboids_short + ((*(s32 **)(path + 0x20))[i] << 7), &v[0], &v[1], &v[2], &v[3], 0, 0);
        tactical_shape_set_rect(tactical_paint_shape_short, v[0], v[1], v[2], v[3]);
        tactical_query_add_shape(*(s32 *)(a0 + 0x3F8), tactical_paint_shape_short);
    }
}
