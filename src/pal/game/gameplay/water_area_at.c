/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u16 w;
    u16 h;
} Box;

typedef struct {
    f32 x;
    f32 y;
    u8 pad8[0x16];
    u16 mask;
    u8 pad20[0x1170];
} Area;

typedef struct {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 cellW;
    f32 cellH;
} Grid;

extern s32 water_area_count;
extern Area *water_areas;
extern Box *water_area_boxes;
extern Grid water_tile_grid;

/* Returns the index of the water area containing the point and covering its grid cell, or -1. */
s32 water_area_at(f32 x, f32 y, f32 z) {
    s32 i;
    s32 iy = y * 1024.0f;
    s32 iz = z * 1024.0f;
    s32 ix = x * 1024.0f;
    s32 cell_bit;
    f32 fx;
    f32 fy;
    Box *box = water_area_boxes;
    Area *area;

    for (i = 0; i < water_area_count; i++, box++) {
        if (ix >= box->x && iy >= box->y && iz >= box->z && ix < box->x + box->w && iy < box->y + box->h
            && iz < box->z + 0x800) {
            area = &water_areas[i];
            fx = (x - (area->x + water_tile_grid.x)) / water_tile_grid.cellW;
            fy = (y - (area->y + water_tile_grid.y)) / water_tile_grid.cellH;
            cell_bit = 1 << ((((s32)fx >> 2) & 3) | ((s32)fy & 0xC));
            if (area->mask & cell_bit) {
                return i;
            }
        }
    }
    return -1;
}
