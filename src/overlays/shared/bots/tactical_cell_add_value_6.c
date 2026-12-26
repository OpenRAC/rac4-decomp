#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u32 f0;
    u32 f4;
    u16 kind_0_value;
    u16 kind_3_value;
    u32 kind_4_value;
    u32 f10;
    u32 f14;
    u32 kind_6_value;
    u32 height;
    u32 packed_position;
    u32 f24;
    u32 next;
    u32 f2C;
} TacticalCell;

typedef struct {
    u32 f0;
    u32 f4;
    f32 weight;
    u32 fC;
    u32 f10;
    u16 cell_id;
    u16 f16;
    u32 f18;
    u32 f1C;
} BrushHit;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    u32 f14;
    f32 amount;
} TacticalBrush;

extern TacticalCell tactical_cells[];

/* Brush handler of kind 6: adds the brush amount times the hit weight to the cell's counter at
   +0x18, capped at 0x400. Returns the amount added. */
f32 tactical_cell_add_value_6(TacticalBrush *brush, BrushHit *hit) {
    TacticalCell *cell;
    f32 amount;
    s32 v;

    amount = brush->amount * hit->weight;
    cell = &tactical_cells[hit->cell_id];
    v = *(u16 *)((u8 *)cell + 0x18) + (s32)amount;
    if (v >= 0x401) {
        v = 0x400;
    }
    *(u16 *)((u8 *)cell + 0x18) = v;
    return amount;
}
