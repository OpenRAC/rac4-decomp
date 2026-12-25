/* cflags: @divpad */
#include "common.h"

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

extern s32 D_00221E68;
extern Area *D_00221E60;
extern Box *D_00221E64;
extern Grid D_003DB380;

/* Returns the index of the water area containing the point and covering its grid cell, or -1. */
s32 func_004E82D8(f32 x, f32 y, f32 z) {
    s32 i;
    s32 iy = y * 1024.0f;
    s32 iz = z * 1024.0f;
    s32 ix = x * 1024.0f;
    s32 cell_bit;
    f32 fx;
    f32 fy;
    Box *box = D_00221E64;
    Area *area;

    for (i = 0; i < D_00221E68; i++, box++) {
        if (ix >= box->x && iy >= box->y && iz >= box->z && ix < box->x + box->w && iy < box->y + box->h
            && iz < box->z + 0x800) {
            area = &D_00221E60[i];
            fx = (x - (area->x + D_003DB380.x)) / D_003DB380.cellW;
            fy = (y - (area->y + D_003DB380.y)) / D_003DB380.cellH;
            cell_bit = 1 << ((((s32)fx >> 2) & 3) | ((s32)fy & 0xC));
            if (area->mask & cell_bit) {
                return i;
            }
        }
    }
    return -1;
}
