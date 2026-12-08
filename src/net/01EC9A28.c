/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"

extern s32 func_01EA0668(u32);
Ent *func_01EC9A28(u32 i) {
    if (i < ((NetTransferRecordTable *)D_00167F38)->f10C) {
        if (D_001B7258.f130 == 0) {
            u32 j;
            D_001B7258.f130 = (Ent *)func_01EA0668(((NetTransferRecordTable *)D_00167F38)->f10C * sizeof(Ent));
            if (D_001B7258.f130 == 0) {
                return 0;
            }
            for (j = 0; j < ((NetTransferRecordTable *)D_00167F38)->f10C; j++) {
                D_001B7258.f130[j].f0 = 0;
            }
        }
        return &D_001B7258.f130[i];
    }
    return 0;
}
