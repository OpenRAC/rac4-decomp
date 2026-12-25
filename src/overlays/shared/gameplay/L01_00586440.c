#include "common.h"
#include "names/level_01.h"

extern void *func_L00_006F0C48(int a);
extern s32 D_26A518[];
s32 moby_value_count = 0;

/* Stores a value for a moby in the key and value table, adding an entry when the moby has none.
   The table size is not checked. */
void func_L01_00586440(s32 moby, s32 value) {
    s32 *entry = func_L00_006F0C48(moby);
    if (entry == 0) {
        s32 n = moby_value_count;
        moby_value_count = n + 1;
        entry = D_26A518 + n * 2;
    }
    entry[0] = moby;
    entry[1] = value;
}
