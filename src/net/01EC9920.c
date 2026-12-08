/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"

typedef struct { char _p0[0xA]; u8 fA; char _pB[5]; u32 f10; } StatusEntry;
extern s32 func_01EC98E8(u32 arg0);

// Counts the table entries matching the current object and stores the count in *arg0.
s32 func_01EC9920(u16 *arg0) {
    u32 var_s1;
    NetGroupIndexContext *temp_s2;
    StatusEntry *temp_v0;

    var_s1 = 0;
    if (arg0 == 0) {
        return 0x17;
    }
    *arg0 = 0;
    temp_s2 = D_001B7258.f138;
    if (temp_s2 == 0) {
        return 0;
    }
    if (temp_s2->f404 == 0x100) {
        return 8;
    }
    while (var_s1 < ((NetTransferRecordTable *)D_00167F38)->f100) {
        temp_v0 = (StatusEntry *) func_01EC98E8(var_s1);
        var_s1 += 1;
        if (temp_v0 != 0 && (u8) (temp_v0->fA + 0xFD) < 2) {
            if (temp_s2->f404 == temp_v0->f10) {
                *arg0 += 1;
            }
        }
    }
    return 0;
}
