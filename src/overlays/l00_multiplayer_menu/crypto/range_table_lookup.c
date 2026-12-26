/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* C adapted from rac3-decomp func_L39_004FE608 */

typedef struct RangeEntry {
    s32 result;
    s32 start;
    s32 end;
    s32 flags;
} RangeEntry;

extern s32 range_table_count;
extern RangeEntry range_table[];

/* Finds the value of the range that holds arg0 (scaled by 64 unless bit 1 of arg1 is set). */
s32 range_table_lookup(s32 arg0, s32 arg1) {
    s32 key = (arg1 & 2) ? arg0 : arg0 << 6;
    s32 found = -1;
    s32 i = 0;

    if (i < range_table_count) {
        do {
            if (range_table[i].end >= key) {
                if (key < range_table[i].start) {
                    break;
                }
                if (!(range_table[i].flags & 1)) {
                    return range_table[i].result;
                }
                found = i;
            }
            i++;
        } while (i < range_table_count);
    }
    if (found != -1) {
        return range_table[found].result;
    }
    return 0;
}
