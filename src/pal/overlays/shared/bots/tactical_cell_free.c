#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x28];
    u16 next;
    u8 flags;
    u8 pad2B[5];
} Cell;

extern u8 tactical_cells[];
extern s32 tactical_used_cells;
extern s32 tactical_free_cells;

static inline Cell *cell_at(u16 index)
{
    Cell *cells = (Cell *)tactical_cells;
    return cells + index;
}

/* Moves a tactical map cell from the used list to the free list and marks it free. Returns 1,
   also for the reserved index or a cell already free. The second argument is not used. */
s32 tactical_cell_free(u16 index, s32 unused)
{
    u16 i;

    if (index == 0x801 || (cell_at(index)->flags & 0x80))
        return 1;
    if (index == tactical_used_cells) {
        tactical_used_cells = cell_at(index)->next;
    } else {
        for (i = tactical_used_cells; i != 0x801; i = cell_at(i)->next) {
            if (cell_at(i)->next == index)
                cell_at(i)->next = cell_at(index)->next;
        }
    }
    cell_at(index)->next = tactical_free_cells;
    tactical_free_cells = index;
    cell_at(index)->flags |= 0x80;
    return 1;
}
