/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"

/* C adapted from rac3-decomp func_L39_004FE608 */

typedef struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Type1;

extern s32 range_table_count;
extern Type1 range_table[];

/* Finds the value of the range that holds arg0 (scaled by 64 unless bit 1 of arg1 is set). */
s32 func_L00_0053A418(s32 arg0, s32 arg1) {
    s32 key = (arg1 & 2) ? arg0 : arg0 << 6;
    s32 found = -1;
    s32 i = 0;

    if (i < range_table_count) {
        do {
            if (range_table[i].f8 >= key) {
                if (key < range_table[i].f4) {
                    break;
                }
                if (!(range_table[i].fC & 1)) {
                    return range_table[i].f0;
                }
                found = i;
            }
            i++;
        } while (i < range_table_count);
    }
    if (found != -1) {
        return range_table[found].f0;
    }
    return 0;
}
