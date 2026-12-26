#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct CellList {
    f32 x[8];
    f32 y[8];
    f32 z[8];
    f32 scores[8];
    u16 cells[8];
    u8 capacity;
    u8 count;
} CellList;

typedef struct GroupCenter {
    u8 position[0x10];
} GroupCenter;

typedef struct Encounter {
    u8 pad0[0x180];
    GroupCenter group_centers[4];
    u8 group_count;
} Encounter;

typedef struct TacticalCell {
    u8 pad0[0xA];
    u16 kind_3_value;
    u8 padC[2];
    u16 kind_5_value;
    u8 pad10[8];
    u16 kind_6_value;
    u8 pad1A[6];
    u32 packed_position;
    u8 pad24[0xC];
} TacticalCell;

extern TacticalCell tactical_cells_short[];
extern s32 tactical_cell_get_mark_level(s32, f32 *, void *, s32 *);
extern s32 cell_list_remove_weaker_nearby(CellList *, f32, f32, f32);
extern s32 cell_list_insert(CellList *, u16, f32, f32, f32, f32);

/* For each id of ids except 0x801, sums the `tactical_cell_get_mark_level` values over source->f180 minus the fA/fE/f18 fields of
 * record `tactical_cells_short`[id] (all scaled by 0.00195); if positive, inserts the unpacked record position into list when
 * `cell_list_remove_weaker_nearby` accepts it. */
void func_L01_0056AAF8(CellList *list, Encounter *source, u16 *ids, s32 count)
{
    s32 i;
    s32 j;
    u16 id;
    f32 weight;
    f32 value;
    f32 x;
    f32 y;

    if (list == NULL || source == NULL) {
        return;
    }
    for (i = 0; i < count; i++) {
        id = ids[i];
        if (id == 0x801) {
            continue;
        }
        weight = 0.0f;
        for (j = 0; j < source->group_count; j++) {
            tactical_cell_get_mark_level(id, &value, &source->group_centers[j], NULL);
            weight += value * 0.00195f;
        }
        weight += (f32)tactical_cells_short[id].kind_5_value * -0.00195f;
        weight += (f32)tactical_cells_short[id].kind_6_value * -0.00195f;
        weight += (f32)tactical_cells_short[id].kind_3_value * -0.00195f;
        if (weight <= 0.0f) {
            continue;
        }
        x = ((f32)(tactical_cells_short[id].packed_position & 0x1FF) - 0.5f) * 2.0f;
        y = ((f32)(tactical_cells_short[id].packed_position >> 9) - 0.5f) * 2.0f;
        if (cell_list_remove_weaker_nearby(list, x, y, weight)) {
            cell_list_insert(list, id, weight, x, y, 0.0f);
        }
    }
}
