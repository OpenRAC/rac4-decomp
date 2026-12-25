#include "common.h"
#include "names/levels.h"

typedef struct {
    u32 f0;
    u32 f4;
    u16 f8;
    u16 fA;
    u32 fC;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1C;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2C;
} L01_00573560_Entry;

typedef struct {
    u32 f0;
    u32 f4;
    f32 f8;
    u32 fC;
    u32 f10;
    u16 f14;
    u16 f16;
    u32 f18;
    u32 f1C;
} L01_00573560_Obj1;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    u32 f14;
    f32 f18;
} L01_00573560_Obj0;

extern L01_00573560_Entry D_0024F120[];

/* Brush handler of kind 0: adds the brush amount times the hit weight to the cell's counter at
   +8, capped at 0x400. Returns the amount added. */
f32 tactical_cell_add_value_0(L01_00573560_Obj0 *brush, L01_00573560_Obj1 *hit) {
    L01_00573560_Entry *cell;
    f32 amount;
    s32 v;

    amount = brush->f18 * hit->f8;
    cell = &D_0024F120[hit->f14];
    v = cell->f8 + (s32)amount;
    if (v >= 0x401) {
        v = 0x400;
    }
    cell->f8 = v;
    return amount;
}
