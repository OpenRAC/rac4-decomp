#include "common.h"

extern void func_0055CD48(u8 *object);
extern void *func_L00_005DEBD0(s32, s32, s32);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern u8 *D_222B14;
extern u8 *D_222B2C;

// Collect the table entries whose callback accepts them into the object's list, then run the follow-up.
void func_L05_004DD368(u8 *arg0) {
    u8 *linked;
    u8 *s0;
    u8 **list;
    void *r;
    s32 idx;

    linked = *(u8 **)(arg0 + 0xAC);
    *(s32 *)(linked + 0xEC) = 0;
    list = (u8 **)(linked + 0x6C);
    for (s0 = D_222B14; s0 < D_222B2C; s0 += 0x100) {
        r = func_L00_005DEBD0(*(s16 *)(s0 + 0xBC), 0xC, 0x28);
        if (r != 0 && (*(s32 (**)(u8 *))((u8 *)r + 0x20))(s0) != 0) {
            idx = *(s32 *)(linked + 0xEC);
            *(u8 **)((u32)list + (idx << 2)) = s0;
            *(s32 *)(linked + 0xEC) = idx + 1;
        }
    }
    func_0055CD48(arg0);
    func_L01_00591BD8(arg0, 1, -1);
}
