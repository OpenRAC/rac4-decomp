/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"

extern void func_01EA06A8(s32 *);
s32 func_01ECCA90(void) {
    u32 i;
    if (D_001B7258.f130 == 0) {
        return 0;
    }
    for (i = 0; i < ((NetTransferRecordTable *)D_00167F38)->f10C; i++) {
        if (D_001B7258.f130[i].f10 != 0) {
            func_01EA06A8(&D_001B7258.f130[i].f10);
        }
        if (&D_001B7258.f130[i].queue != 0) {
            func_01EA6D00(&D_001B7258.f130[i].queue);
        }
    }
    return 0;
}
