#include "common.h"
#include "names/levels.h"

typedef struct CellList {
    f32 f0[8];
    f32 f20[8];
    f32 f40[8];
    f32 f60[8];
    u16 f80[8];
    u8 f90;
    u8 f91;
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
    for (i = list->f91 - 1; i >= 0; i--) {
        if (list->f60[i] < score) {
            slot = i;
        }
    }
    if (slot != -1) {
        m = (list->f90 - 1 < list->f91) ? list->f90 - 1 : list->f91;
        for (i = m; slot < i; i--) {
            list->f0[i] = list->f0[i - 1];
            list->f20[i] = list->f20[i - 1];
            list->f40[i] = list->f40[i - 1];
            list->f60[i] = list->f60[i - 1];
            list->f80[i] = list->f80[i - 1];
        }
        list->f0[slot] = x;
        list->f20[slot] = y;
        list->f60[slot] = score;
        list->f80[slot] = cell;
        list->f91++;
        list->f91 = (list->f91 > list->f90) ? list->f90 : list->f91;
    } else if (list->f91 < list->f90) {
        list->f0[list->f91] = x;
        list->f20[list->f91] = y;
        list->f40[list->f91] = z;
        list->f60[list->f91] = score;
        list->f80[list->f91] = cell;
        list->f91++;
    }
    return 1;
}
