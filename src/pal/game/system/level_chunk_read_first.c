#include "pal/sector_ranges.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

/* Starts reading the first sector range of the current row just below the buffer's end pointer
   and moves that pointer down. Returns 1, or 0 when the row has none. */
s32 level_chunk_read_first(void) {
    PalSectorTable *table;
    u8 *base = disc_file_table_pal;
    s32 start, count, size;
    level_load_state.first = NULL;
    table = (PalSectorTable *)(base + 0x8000);
    count = table->rows[level_load_state.index].first.count;
    start = table->rows[level_load_state.index].first.start;
    if (count > 0) {
        size = count << 11;
        start += table->sectorBase;
        level_load_state.first = level_load_state.end - size;
        level_load_state.end = level_load_state.first;
        palReadSectorRange(&level_load_state.first, start, count);
        return 1;
    }
    return 0;
}
