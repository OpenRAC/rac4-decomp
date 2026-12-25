/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern char D_0019DC20[];
extern void assert_fail(char *, s32);

typedef struct Type1 {
    char _p0[0xB8];
    s32 fB8;
    char _pB8[0x8];
    s32 fC4;
    char _pC4[0x4];
    s32 *fCC;
    char _pCC[0x14];
    s32 fE4;
    s32 fE8;
} Type1;

/* Returns through out the selected cell (null when no row is selected), and 0 when the table has
   no rows or the selection is out of range. */
s32 func_01F02B38(Type1 *table, s32 *out_cell) {
    if (table->fCC == 0) {
        assert_fail(D_0019DC20, 0x597);
    }
    if (table->fE8 < 0 || table->fE8 >= table->fB8) {
        assert_fail(D_0019DC20, 0x598);
    }
    if (table->fE4 < -1 || table->fE4 >= table->fC4) {
        assert_fail(D_0019DC20, 0x599);
    }
    if (table->fE4 != -1) {
        *out_cell = table->fCC[table->fE4] + table->fE8 * 0x18;
    } else {
        *out_cell = 0;
    }
    return 1;
}
