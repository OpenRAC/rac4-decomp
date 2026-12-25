#include "pal/sector_ranges.h"
#include "names/pal/game_data.h"

/* Starts reading the second sector range of the current row into the space below the buffer's
   end pointer. Returns 1, or 0 when the row has no such range. */
s32 func_00464300(void) {
    PalSectorTable *table;
    u8 *base = D_001C20C0;
    s32 start, count, size;
    level_load_state.second = NULL;
    table = (PalSectorTable *)(base + 0x8000);
    count = table->rows[level_load_state.index].second.count;
    start = table->rows[level_load_state.index].second.start;
    size = count << 11;
    if (count > 0) {
        start += table->sectorBase;
        level_load_state.second = level_load_state.end - size;
        palReadSectorRange(&level_load_state.second, start, count);
        return 1;
    }
    return 0;
}
