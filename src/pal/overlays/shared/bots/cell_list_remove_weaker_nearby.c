#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    f32 x[8];
    f32 y[8];
    u8 pad40[0x20];
    f32 scores[8];
    u16 cells[8];
    u8 capacity;
    u8 count;
} CellList;

extern s32 cell_list_remove(CellList *entries, s32 index);

/* Removes every entry within 3 units (x, y) of the point; returns 0 without removing anything when
 * one of them is above z. */
s32 cell_list_remove_weaker_nearby(CellList *entries, f32 x, f32 y, f32 z)
{
    s32 mask = 0;
    s32 i;
    f32 dx;
    f32 dy;

    if (entries->count == 0)
        return 1;
    for (i = 0; i < entries->count; i++) {
        dx = x - entries->x[i];
        dy = y - entries->y[i];
        if (dx * dx + dy * dy < 9.0f) {
            if (z < entries->scores[i])
                return 0;
            mask |= 1 << i;
        }
    }
    for (i = entries->count - 1; i >= 0; i--) {
        if ((mask >> i) & 1)
            cell_list_remove(entries, i);
    }
    return 1;
}
