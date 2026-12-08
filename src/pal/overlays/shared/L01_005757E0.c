#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 weight;
    f32 dist2;
    s32 key;
    u16 found;
    u16 bucket;
} Type1;

typedef struct {
    u8 pad0[0x24];
    u16 f24;
    u8 pad26[0x30 - 0x26];
} Type2;

typedef void (*Type1Func)(u8 *, Type1 *);

u16 D_0021E9CC = 0;
extern Type2 D_24F120[];

extern unsigned int func_L01_00573898(unsigned char *p);
extern s32 func_L01_005747C8(u16 bucket, s32 key, u16 *found);
extern s32 func_L01_005748D8(u16 *found, s32 key, f32 arg);
extern s32 func_L01_00571B40(u16 idx, u16 val);
extern int func_L01_00572020(u16 index, long flag);

static inline Type2 *func_L01_005757E0_entry(u16 index) {
    return &D_24F120[index];
}

/* For each 2-unit cell of the 0..512 grid inside the circle (x, y, radius): find or add its entry, stamp it with D_0021E9CC unless keep, then call the handler that func_L01_00573898 picks for obj. Returns 1. */
s32 func_L01_005757E0(u8 *obj, s32 keep, f32 x, f32 y, f32 radius, f32 arg) {
    Type1 cell;
    Type1Func fn;
    f32 radius2;
    f32 dy;
    f32 dx;
    s32 rowMin;
    s32 rowMax;
    s32 colMin;
    s32 colMax;
    s32 row;
    s32 col;

    radius2 = radius * radius;
    fn = (Type1Func)func_L01_00573898(obj);
    if (fn == NULL) {
        return 1;
    }
    colMin = (s32)((x - radius) * 0.5f + 0.5f);
    if (colMin < 0) {
        colMin = 0;
    }
    colMax = (s32)((x + radius) * 0.5f + 0.5f);
    if (colMax > 512) {
        colMax = 512;
    }
    rowMin = (s32)((y - radius) * 0.5f + 0.5f);
    if (rowMin < 0) {
        rowMin = 0;
    }
    rowMax = (s32)((y + radius) * 0.5f + 0.5f);
    if (rowMax > 512) {
        rowMax = 512;
    }
    cell.weight = 1.0f;
    for (row = rowMin; row <= rowMax; row++) {
        for (col = colMin; col <= colMax; col++) {
            dy = y - ((f32)row - 0.5f) * 2.0f;
            dx = x - ((f32)col - 0.5f) * 2.0f;
            cell.key = col + (row << 9);
            cell.bucket = (col & 0x3F) + ((row & 0x3F) << 6);
            cell.y = dy;
            cell.x = dx;
            cell.dist2 = dx * dx + dy * dy;
            if (cell.dist2 >= radius2) {
                continue;
            }
            if (func_L01_005747C8(cell.bucket, cell.key, &cell.found) == 0) {
                if (func_L01_005748D8(&cell.found, cell.key, arg) == 0) {
                    continue;
                }
                if (func_L01_00571B40(cell.bucket, cell.found) == 0) {
                    continue;
                }
                if (func_L01_005747C8(cell.bucket, cell.key, &cell.found) == 0) {
                    continue;
                }
            }
            if (keep == 0 && D_0021E9CC != func_L01_005757E0_entry(cell.found)->f24) {
                if (func_L01_00572020(cell.found, 1) == 0) {
                    return 1;
                }
                func_L01_005757E0_entry(cell.found)->f24 = D_0021E9CC;
            }
            if (obj[0x10] != 0) {
                cell.weight = 1.0f - cell.dist2 / radius2;
            }
            fn(obj, &cell);
        }
    }
    return 1;
}
