#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    f32 x;
    f32 y;
    f32 weight;
    f32 dist2;
    s32 key;
    u16 found;
    u16 bucket;
} TacticalHit;

typedef struct {
    u8 pad0[0x24];
    u16 frame_stamp;
    u8 pad26[0x30 - 0x26];
} TacticalCell;

typedef void (*Type1Func)(u8 *, TacticalHit *);

u16 D_0021E94C = 0;
extern TacticalCell tactical_cells_short[];

extern unsigned int tactical_brush_get_handler(unsigned char *p);
extern s32 tactical_cell_find(u16 bucket, s32 key, u16 *found);
extern s32 tactical_cell_alloc(u16 *found, s32 key, f32 arg);
extern s32 tactical_bucket_add_cell(u16 idx, u16 val);
extern int tactical_cell_clear(u16 index, long flag);

static inline TacticalCell *func_L01_005757E0_entry(u16 index) {
    return &tactical_cells_short[index];
}

/* For each 2-unit square inside the circle, finds or creates its tactical map cell, clears it
   first if its frame stamp is old (unless `keep`), and runs the brush's handler on it, fading
   towards the rim when the brush asks. Returns 1. */
s32 tactical_map_paint_circle(u8 *brush, s32 keep, f32 x, f32 y, f32 radius, f32 height) {
    TacticalHit cell;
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
    fn = (Type1Func)tactical_brush_get_handler(brush);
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
            if (tactical_cell_find(cell.bucket, cell.key, &cell.found) == 0) {
                if (tactical_cell_alloc(&cell.found, cell.key, height) == 0) {
                    continue;
                }
                if (tactical_bucket_add_cell(cell.bucket, cell.found) == 0) {
                    continue;
                }
                if (tactical_cell_find(cell.bucket, cell.key, &cell.found) == 0) {
                    continue;
                }
            }
            if (keep == 0 && D_0021E94C != func_L01_005757E0_entry(cell.found)->frame_stamp) {
                if (tactical_cell_clear(cell.found, 1) == 0) {
                    return 1;
                }
                func_L01_005757E0_entry(cell.found)->frame_stamp = D_0021E94C;
            }
            if (brush[0x10] != 0) {
                cell.weight = 1.0f - cell.dist2 / radius2;
            }
            fn(brush, &cell);
        }
    }
    return 1;
}
