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
    f32 position[4];
} GroupCenter;

typedef struct Encounter {
    u8 pad0[0x180];
    GroupCenter group_centers[4];
    u8 group_count;
} Encounter;

typedef struct TacticalCell {
    u8 pad0[0x8];
    u16 kind_0_value;
    u8 padA[2];
    u16 kind_4_value;
    u16 kind_5_value;
    u8 pad10[8];
    u16 kind_6_value;
    u8 pad1A[6];
    u32 packed_position;
    u8 pad24[0xC];
} TacticalCell;

extern TacticalCell tactical_cells_short[];

s32 tactical_cell_get_mark_level(u16 id, f32 *out, GroupCenter *ref, s32 arg3);
s32 cell_list_remove_weaker_nearby(CellList *entries, f32 x, f32 y, f32 z);
s32 cell_list_insert(CellList *o, u16 id, f32 key, f32 a, f32 b, f32 c);

/* Scores each listed entry against the references of arg1 and the entry's own weights, and
 * inserts the ones with a positive score into the list at arg0 at their packed position. */
void func_L01_0056AD80(CellList *list, Encounter *src, u16 *ids, s32 count)
{
    s32 i;
    s32 j;
    u16 id;
    f32 score;
    f32 x;
    f32 y;
    f32 value;

    if (list == NULL || src == NULL) {
        return;
    }
    for (i = 0; i < count; i++) {
        id = ids[i];
        if (id == 0x801) {
            continue;
        }
        score = 0.0f;
        for (j = 0; j < src->group_count; j++) {
            tactical_cell_get_mark_level(id, &value, &src->group_centers[j], 0);
            score += value * 0.00781f;
        }
        score += tactical_cells_short[id].kind_5_value * -0.00195f;
        score += tactical_cells_short[id].kind_6_value * -0.00195f;
        score += tactical_cells_short[id].kind_0_value * -0.000488f;
        score += tactical_cells_short[id].kind_4_value * -0.00097f;
        if (score <= 0.0f) {
            continue;
        }
        x = ((f32)(tactical_cells_short[id].packed_position & 0x1FF) - 0.5f) * 2.0f;
        y = ((f32)(tactical_cells_short[id].packed_position >> 9) - 0.5f) * 2.0f;
        if (cell_list_remove_weaker_nearby(list, x, y, score) != 0) {
            cell_list_insert(list, id, score, x, y, 0.0f);
        }
    }
}
