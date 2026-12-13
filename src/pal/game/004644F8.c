#include "pal/sector_ranges.h"

s32 func_004644F8(void) {
    PalSectorTable *table;
    u8 *base = D_001C20C0;
    s32 start, count, size;
    D_00237100.first = NULL;
    table = (PalSectorTable *)(base + 0x8000);
    count = table->rows[D_00237100.index].first.count;
    start = table->rows[D_00237100.index].first.start;
    if (count > 0) {
        size = count << 11;
        start += table->sectorBase;
        D_00237100.first = D_00237100.end - size;
        D_00237100.end = D_00237100.first;
        palReadSectorRange(&D_00237100.first, start, count);
        return 1;
    }
    return 0;
}
