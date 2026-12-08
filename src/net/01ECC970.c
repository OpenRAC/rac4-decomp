/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"

extern s32 func_01EA47E8(s32 *table, u32 index);
extern s32 func_01EC90E0(void *, s32);

// Walks the net table for an idle entry; when none is busy, sets the flag and calls the callback in D_1B7258.
s32 func_01ECC970(void) {
    u8 *s0;
    s32 i;
    s32 loc[2];
    s32 r;
    s32 fn;
    u8 *e;

    i = 0;
    s0 = (u8 *)D_001B7258.f138;
    if (s0 == NULL) {
        return 0;
    }
    if (((NetTransferRecordTable *)D_00167F38)->f128 == 0) {
        if (*(u8 **)(s0 + 0x400) == NULL) {
            return 8;
        }
        if ((u32)(*(s32 *)(*(u8 **)(s0 + 0x400) + 0xC) - 4) >= 2U) {
            return 0;
        }
        do {
            if (i != *(s32 *)(s0 + 0x404)) {
                e = (u8 *)func_01EA47E8((s32 *)s0, i);
                if (e != NULL && *(s32 *)(e + 0x20) == 1 && *(s32 *)(e + 0xC) == 0) {
                    return 0;
                }
            }
            i += 1;
        } while (i < 0x100);
        r = func_01EC90E0(s0, -1);
        if (r != 0) {
            return r;
        }
        fn = D_001B7258.f140;
        ((NetTransferRecordTable *)D_00167F38)->f128 = 1;
        if (fn != 0) {
            loc[0] = 0;
            loc[1] = D_001B7258.f144;
            ((void (*)(s32 *))fn)(loc);
            D_001B7258.f140 = 0;
            D_001B7258.f144 = 0;
        }
    }
    return 0;
}
