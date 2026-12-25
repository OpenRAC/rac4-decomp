#include "pal/record_tables.h"
#include "names/game_data.h"
extern void *nav_graph;

/* Read the record field at offset 0x0A; use the low 16 handle bits. */
s32 func_0048EA40(s32 handle)
{
    s32 index = handle & 0xFFFF;
    if (nav_graph != NULL && ((PalRecordTables *)nav_graph)->record_limit >= index)
        goto found;
    return -1;
found:
    return *(u16 *)((index << 5) + (u32)((PalRecordTables *)nav_graph)->records + 10);
}
