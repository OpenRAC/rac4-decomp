#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef struct { u8 pad0[0x10]; u8 col[2][4]; u8 pad[0x18]; } Ent;
typedef struct { u8 pad[0x14]; f32 a; f32 pad2; } TacticalBrush;
typedef struct { f32 x, y, w, h; u8 pad[0x4]; u16 id; } BrushHit;
extern Ent tactical_cells[];
/* Brush handler of kind 2: writes the source's offset from the cell, the mark radius and the
   level into the first of the two marks at +0x10 that is weaker, when the hit is off the cell's
   center. */
void tactical_cell_add_mark_b(TacticalBrush *brush, BrushHit *hit)
{
    s32 i;
    f32 level;
    for (i = 0; i < 2; i++) {
        u8 *mark = tactical_cells[hit->id].col[i];
        level = *(f32 *)((u8 *)brush + 0x18) * *(f32 *)((u8 *)hit + 8);
        if (*(f32 *)((u8 *)hit + 0xC) > 0.0f) {
            if ((f32)mark[3] < level) {
                mark[0] = (hit->x + 32.0f) * 3.96f;
                mark[1] = (hit->y + 32.0f) * 3.96f;
                mark[2] = *(f32 *)((u8 *)brush + 0x14) * 31.875f;
                mark[3] = level;
                return;
            }
        }
    }
}
