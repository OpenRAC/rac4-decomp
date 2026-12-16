#include "pal/sector_ranges.h"

s32 func_00464300(void) {
    PalSectorTable *table;
    u8 *base = D_001C20C0;
    s32 start, count, size;
    D_00237100.second = NULL;
    table = (PalSectorTable *)(base + 0x8000);
    count = table->rows[D_00237100.index].second.count;
    start = table->rows[D_00237100.index].second.start;
    size = count << 11;
    if (count > 0) {
        start += table->sectorBase;
        D_00237100.second = D_00237100.end - size;
        palReadSectorRange(&D_00237100.second, start, count);
        return 1;
    }
    return 0;
}
