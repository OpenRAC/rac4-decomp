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

extern s32 D_00221F68;
extern Area *D_00221F60;
extern Box *D_00221F64;
extern Grid D_003DB3C0;

s32 func_004E9200(f32 x, f32 y, f32 z) {
    s32 i;
    s32 iy = y * 1024.0f;
    s32 iz = z * 1024.0f;
    s32 ix = x * 1024.0f;
    s32 bit;
    f32 fx;
    f32 fy;
    Box *b = D_00221F64;
    Area *a;

    for (i = 0; i < D_00221F68; i++, b++) {
        if (ix >= b->x && iy >= b->y && iz >= b->z && ix < b->x + b->w && iy < b->y + b->h
            && iz < b->z + 0x800) {
            a = &D_00221F60[i];
            fx = (x - (a->x + D_003DB3C0.x)) / D_003DB3C0.cellW;
            fy = (y - (a->y + D_003DB3C0.y)) / D_003DB3C0.cellH;
            bit = 1 << ((((s32)fx >> 2) & 3) | ((s32)fy & 0xC));
            if (a->mask & bit) {
                return i;
            }
        }
    }
    return -1;
}
