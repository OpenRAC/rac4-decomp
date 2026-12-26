#include "pal/record_tables.h"
#include "names/game.h"
#include "names/game_data.h"
extern void *nav_graph;

/* Read the record field at offset 0x00; use the low 16 handle bits. */
s32 nav_link_get_type(s32 handle)
{
    s32 index = handle & 0xFFFF;
    if (nav_graph != NULL && ((PalRecordTables *)nav_graph)->small_limit >= index)
        goto found;
    return -1;
found:
    return *(u16 *)((index << 3) + (u32)((PalRecordTables *)nav_graph)->small_records + 0);
}
