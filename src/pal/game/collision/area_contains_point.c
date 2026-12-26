#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef unsigned int Quadword __attribute__((mode(TI)));
extern char *level_areas;
extern char *level_splines[];
extern s32 point_in_sphere(Quadword position, const void *sphere);
extern s32 cuboid_contains_point(const Quadword *position, s32 shape, void *output);
extern s32 sphere_volume_contains_point(Quadword position, s32 shape, void *output);
extern s32 cylinder_contains_point(Quadword position, s32 shape, void *output);
extern s32 point_in_polygon_xy(const Quadword *position, const void *vertices, s32 count);

/* Tests a point against each geometry list belonging to a region. */
s32 area_contains_point(Quadword position, s32 index)
{
    char *region;
    u32 offset;
    s32 i;
    if (index < 0 || index >= *(s32 *)level_areas)
        return 0;
    offset = (u32)index * 0x30u + 0x20u;
    if (!point_in_sphere(position, (void *)((u32)level_areas + offset)))
        return 0;
    region = (char *)((u32)level_areas + offset);
    for (i = 0; i < *(s16 *)(region + 0x12); i++) {
        if (cuboid_contains_point(&position, (*(s32 **)(region + 0x20))[i], 0))
            return 1;
    }
    for (i = 0; i < *(s16 *)(region + 0x14); i++) {
        if (sphere_volume_contains_point(position, (*(s32 **)(region + 0x24))[i], 0))
            return 1;
    }
    for (i = 0; i < *(s16 *)(region + 0x16); i++) {
        if (cylinder_contains_point(position, (*(s32 **)(region + 0x28))[i], 0))
            return 1;
    }
    for (i = 0; i < *(s16 *)(region + 0x10); i++) {
        s32 id = (*(s32 **)(region + 0x1C))[i];
        char *polygon = *(char **)((u32)level_splines + ((u32)id << 2));
        if (point_in_polygon_xy(&position, polygon + 0x10, *(s32 *)polygon))
            return 1;
    }
    return 0;
}
