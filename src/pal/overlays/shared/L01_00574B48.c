#include "common.h"

typedef struct {
    u8 pad00[0x28];
    u16 next;
    u8 flags;
    u8 pad2B[5];
} Cell;

extern u8 D_0024F220[];
extern s32 D_00222D3C;
extern s32 D_00222D38;

static inline Cell *cell_at(u16 index)
{
    Cell *cells = (Cell *)D_0024F220;
    return cells + index;
}

s32 func_L01_00574B48(u16 index, s32 now)
{
    u16 i;

    if (index == 0x801 || (cell_at(index)->flags & 0x80))
        return 1;
    if (index == D_00222D3C) {
        D_00222D3C = cell_at(index)->next;
    } else {
        for (i = D_00222D3C; i != 0x801; i = cell_at(i)->next) {
            if (cell_at(i)->next == index)
                cell_at(i)->next = cell_at(index)->next;
        }
    }
    cell_at(index)->next = D_00222D38;
    D_00222D38 = index;
    cell_at(index)->flags |= 0x80;
    return 1;
}
