/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 range_table_register(s32, s32, s32, s32);

// Calls `range_table_register` on each 16-byte entry of the table until an entry starting with zero.
s32 range_table_register_all(s32 *arg0) {
    s32 i;

    for (i = 0; arg0[i * 4] != 0; i++) {
        range_table_register(arg0[i * 4], arg0[i * 4 + 1], arg0[i * 4 + 2], arg0[i * 4 + 3]);
    }
    return 0;
}
