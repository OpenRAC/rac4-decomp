#include "common.h"
#include "names/levels.h"

typedef struct CellList {
    f32 first[8];
    f32 second[8];
    f32 third[8];
    f32 fourth[8];
    u16 ids[8];
    u8 mode;
    u8 count;
} CellList;

/* Copies a cell list, with its capacity and count. */
s32 cell_list_copy(CellList *destination, const CellList *source)
{
    s32 i;
    if (!destination || !source)
        return 1;
    for (i = 0; i < 8; i++) {
        destination->first[i] = source->first[i];
        destination->second[i] = source->second[i];
        destination->third[i] = source->third[i];
        destination->fourth[i] = source->fourth[i];
        destination->ids[i] = source->ids[i];
    }
    destination->count = source->count;
    destination->mode = source->mode;
    return 1;
}
