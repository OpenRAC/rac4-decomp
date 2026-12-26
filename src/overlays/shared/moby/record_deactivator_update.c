/* cflags:  -Wuninitialized */
#include "pal/decomp.h"
#include "names/levels.h"
typedef long long s128; typedef unsigned long long u128;
M2C_UNK func_0053C1C8(void *, M2C_UNK, M2C_UNK);    /* extern */
s32 level_record_find_index_l06(s32);                         /* extern */
M2C_UNK func_L06_00565628(s32);                     /* extern */

/* In state 0, deactivates the record named by the vars (unless it is -1) and enters state 1. */
void record_deactivator_update(void *moby) {
    s32 record;

    if (M2C_FIELD(moby, u8 *, 0x20) == 0) {
        record = *M2C_FIELD(moby, s32 **, 0xAC);
        if (record != -1) {
            func_L06_00565628(level_record_find_index_l06(record));
        }
        func_0053C1C8(moby, 1, -1);
    }
}
