#include "common.h"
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

s32 cell_list_contains(CellList *, u16);

/* Inserts a cell into a list sorted by score, highest first, holding at most its capacity; a
   cell already listed is left alone. */
s32 cell_list_insert(CellList *list, u16 cell, f32 score, f32 x, f32 y, f32 z) {
    s32 i;
    s32 slot;
    s32 m;

    slot = -1;
    if (list == 0) {
        return 1;
    }
    if (cell_list_contains(list, cell) != 0) {
        return 1;
    }
    for (i = list->count - 1; i >= 0; i--) {
        if (list->scores[i] < score) {
            slot = i;
        }
    }
    if (slot != -1) {
        m = (list->capacity - 1 < list->count) ? list->capacity - 1 : list->count;
        for (i = m; slot < i; i--) {
            list->x[i] = list->x[i - 1];
            list->y[i] = list->y[i - 1];
            list->z[i] = list->z[i - 1];
            list->scores[i] = list->scores[i - 1];
            list->cells[i] = list->cells[i - 1];
        }
        list->x[slot] = x;
        list->y[slot] = y;
        list->scores[slot] = score;
        list->cells[slot] = cell;
        list->count++;
        list->count = (list->count > list->capacity) ? list->capacity : list->count;
    } else if (list->count < list->capacity) {
        list->x[list->count] = x;
        list->y[list->count] = y;
        list->z[list->count] = z;
        list->scores[list->count] = score;
        list->cells[list->count] = cell;
        list->count++;
    }
    return 1;
}
