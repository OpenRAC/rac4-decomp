/* cflags: @divpad -mvu0-use-vf0-vf4 -G64 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    f32 grid[16][16];
    u8 pad400[0x80];
    f32 edgeY[16];
    f32 edgeX[16];
    u8 pad500[0x8C];
    f32 corner;
    u8 pad590[0x30];
} Layer;

typedef struct {
    f32 x, y, z;
    u8 padC[0x50 - 0xC];
    Layer cells[3];
} Area;

typedef struct {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 cellW;
    f32 cellH;
} Grid;

extern Area *water_areas;
extern Grid water_tile_grid[]; /* one grid; without its size it stays out of $gp's reach under -G64 */
extern s32 water_area_at(f32, f32, f32);

/* The layers of the water: the last one is read here. */
s32 D_00220720 = 0;
s32 D_00220724 = 1;
s32 D_00220728 = 2;
f32 D_0022072C = 1.1f;

/* The colour and the VIF packets of the water's grid (STMASK, then an UNPACK for each block of its points). No function of
 * the disc reads them; they stand in front of this file's constants. */
s32 water_grid_color[4] __attribute__((aligned(16))) = {-1, -1, -1, -1};
u32 D_00220740[16] __attribute__((aligned(16))) = {
    0x20000000, 0xA0A0A0A0, 0, 0x742EC001,
    0, 0, 0, 0,
    0, 0, 0, 0x6E2EC002,
    0, 0, 0, 0,
};
u32 D_00220780[8] __attribute__((aligned(16))) = {
    0x20000000, 0x80808080, 0, 0x782EC003,
    0, 0, 0, 0,
};
u32 D_002207A0[15] __attribute__((aligned(16))) = {
    0x20000000, 0xA0A0A0A0, 0, 0x747CC001,
    0, 0, 0, 0,
    0, 0, 0, 0x6E7CC002,
    0, 0, 0,
};

/* Stores a vector, then the same vector at length 1; a zero vector stays zero. */
static __inline__ void set_unit(vu0_q *out, vu0_q v) {
    vu0_q saved[3];
    vu0_q weight, sum;
    s32 acc;
    vu0_q *unit;

    weight = vu0_ones();
    *out = v;
    sum = vu0_sum_acc(vu0_square(v), weight, acc);
    saved[2] = v;
    unit = &saved[2];
    if (vu0_begin_normalize(sum, &saved[0])) {
        *unit = vu0_apply_unit_xyz(unit);
    } else {
        saved[2] = saved[1] = vu0_clear_xyz(v);
    }
    *out = saved[2];
}

/* Finds the water surface over a point: its height, blended between the four corners of the grid cell, and its unit normal. */
s32 water_surface_at(f32 *height, vu0_q *normal, f32 x, f32 y, f32 z) {
    Area *area;
    u8 *grid;
    s32 offset;
    s32 index, ix, iy, layer;
    f32 localX, localY, u, v, h00, h10, h01, h11, bottom, top;

    index = water_area_at(x, y, z);
    if (index < 0) {
        return 0;
    }
    area = &water_areas[index];
    localX = x - (area->x + water_tile_grid->x);
    localY = y - (area->y + water_tile_grid->y);
    ix = (s32)(localX / water_tile_grid->cellW);
    iy = (s32)(localY / water_tile_grid->cellH);
    u = (localX - (f32)ix * water_tile_grid->cellW) / water_tile_grid->cellW;
    v = (localY - (f32)iy * water_tile_grid->cellH) / water_tile_grid->cellH;
    grid = (u8 *)area->cells[0].grid[0];
    offset = D_00220728 * 0x5C0;
    layer = D_00220728;
    h00 = *(f32 *)(grid + ((ix << 2) + (iy << 6) + offset));
    if (ix == 15) {
        h10 = *(f32 *)((u8 *)area + ((iy << 2) + offset) + 0x510);
    } else {
        h10 = *(f32 *)(grid + (((ix + 1) << 2) + (iy << 6) + offset));
    }
    if (iy == 15) {
        h01 = area->cells[layer].edgeY[ix];
    } else {
        h01 = area->cells[layer].grid[iy + 1][ix];
    }
    if (ix == 15) {
        if (iy == 15) {
            h11 = area->cells[layer].corner;
        } else {
            h11 = area->cells[layer].edgeX[iy + 1];
        }
    } else {
        if (iy == 15) {
            h11 = area->cells[layer].edgeY[ix + 1];
        } else {
            h11 = area->cells[layer].grid[iy + 1][ix + 1];
        }
    }
    if (height) {
        bottom = h00 + (h10 - h00) * u;
        top = h01 + (h11 - h01) * u;
        *height = bottom + (top - bottom) * v + area->z;
    }
    if (normal) {
        const Grid *g = water_tile_grid;
        vu0_q rise = vu0_pair_mixed(h10 - h00, 1.0f);
        vu0_q width = vu0_load_pair(g->cellW, 0);
        vu0_q depth = vu0_load_pair(0, g->cellH);
        vu0_q slopeY = vu0_join(depth, rise);
        vu0_q slopeX = vu0_join(width, rise);
        vu0_q cross = vu0_cross_xyz(slopeX, slopeY, slopeX);

        set_unit(normal, cross);
    }
    return 1;
}
