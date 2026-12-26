/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    f32 heights[16][16];
    f32 s[16];
    f32 e[16];
    f32 n[16];
    f32 w[16];
    f32 n2[16];
    f32 w2[16];
    f32 c[6];
    u8 pad598[0x28];
} WaterHeightLayer;

typedef struct {
    f32 x, y, z;
    u8 nb[8];
    u8 pad14[0x3C];
    WaterHeightLayer b[3];
} WaterTile;

typedef struct {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 cellW;
    f32 cellH;
} Grid;

extern Grid water_tile_grid;
s32 D_00220720[1] = { 0 };
s32 D_00220728[1] = { 2 };

/* Disturbs the height grids of the water tiles within radius (in cells) of (x, y), by strength
   divided by the distance. With add set the value is added to the current layer; otherwise it is
   written to the other layer only where it is the larger wave. Edge cells are copied into the
   borders of the neighbouring tiles (255 means no neighbour). */
void water_disturb_surface(WaterTile *tile, s32 count, s32 add, f32 x, f32 y, f32 radius, f32 strength) {
    WaterTile *tiles = tile;
    s32 row, col;
    s32 tile_index;

    for (tile_index = 0; tile_index < count; tile_index++, tile++) {
        f32 oy;
        f32 cy = (y - (tile->y + water_tile_grid.y)) / water_tile_grid.cellH;
        f32 cx = (x - (tile->x + water_tile_grid.x)) / water_tile_grid.cellW;
        s32 ymin = (s32)(cy - radius);
        s32 ymax = (s32)(cy + radius);
        s32 xmin = (s32)(cx - radius);
        s32 xmax = (s32)(cx + radius);
        if (ymin < 0) ymin = 0;
        if (ymax > 15) ymax = 15;
        if (xmax > 15) xmax = 15;
        if (xmin < 0) xmin = 0;
        oy = tile->y + water_tile_grid.y + water_tile_grid.cellH * ymin;
        for (row = ymin; row <= ymax; row++) {
            f32 first = xmin;
            f32 ox = tile->x + water_tile_grid.x + water_tile_grid.cellW * first;
            for (col = xmin; col <= xmax; col++) {
                f32 dist_sq = (x - ox) * (x - ox) + (y - oy) * (y - oy);
                f32 value;
                if (dist_sq < 1.0f) value = strength;
                else value = strength / sqrt_asm(dist_sq);
                if (add == 0) {
                    f32 old = tile->b[D_00220720[0]].heights[row][col];
                    if (fabs_asm(value) < fabs_asm(old)) value = old;
                } else {
                    value += tile->b[D_00220728[0]].heights[row][col];
                }
                tile->b[D_00220720[0]].heights[row][col] = value;
                if (row < 2 && tile->nb[0] != 255) {
                    if (row == 0) tiles[tile->nb[0]].b[D_00220720[0]].n[col] = tile->b[D_00220720[0]].heights[0][col];
                    else tiles[tile->nb[0]].b[D_00220720[0]].n2[col] = tile->b[D_00220720[0]].heights[row][col];
                }
                if (col < 2 && tile->nb[1] != 255) {
                    if (col == 0) tiles[tile->nb[1]].b[D_00220720[0]].w[row] = tile->b[D_00220720[0]].heights[row][0];
                    else tiles[tile->nb[1]].b[D_00220720[0]].w2[row] = tile->b[D_00220720[0]].heights[row][col];
                }
                if (row == 15 && tile->nb[2] != 255) tiles[tile->nb[2]].b[D_00220720[0]].s[col] = tile->b[D_00220720[0]].heights[row][col];
                if (col == 15 && tile->nb[3] != 255) tiles[tile->nb[3]].b[D_00220720[0]].e[row] = tile->b[D_00220720[0]].heights[row][col];
                if (tile->nb[4] != 255) {
                    if (col == 0 && row == 0) tiles[tile->nb[4]].b[D_00220720[0]].c[3] = tile->b[D_00220720[0]].heights[0][0];
                    if (col == 1 && row == 0) tiles[tile->nb[4]].b[D_00220720[0]].c[4] = tile->b[D_00220720[0]].heights[0][1];
                    if (col == 0 && row == 1) tiles[tile->nb[4]].b[D_00220720[0]].c[5] = tile->b[D_00220720[0]].heights[1][0];
                }
                if (tile->nb[5] != 255 && col == 15 && row == 0) tiles[tile->nb[5]].b[D_00220720[0]].c[2] = tile->b[D_00220720[0]].heights[0][15];
                if (tile->nb[6] != 255 && col == 0 && row == 15) tiles[tile->nb[6]].b[D_00220720[0]].c[1] = tile->b[D_00220720[0]].heights[15][0];
                if (tile->nb[7] != 255 && col == 15 && row == 15) tiles[tile->nb[7]].b[D_00220720[0]].c[0] = tile->b[D_00220720[0]].heights[15][15];
                ox += water_tile_grid.cellW;
            }
            oy += water_tile_grid.cellH;
        }
    }
}
