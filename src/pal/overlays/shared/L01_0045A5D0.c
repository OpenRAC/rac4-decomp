/* cflags: -mno-split-addresses */
#include "common.h"
#include "vu0.h"

extern u8 D_0021DEC3[];
extern s64 func_L01_0045D380(void *);
extern s32 func_L01_0045C5A0(u8 *);
extern void func_L01_0045AC58(u8 *);
extern void func_L01_0045D240(void *);
extern s32 func_0045CEC8(s32);
extern s32 func_L01_005926C8(u8 *, s32, s32);
extern void func_L01_0056B7C8(void *);
extern s32 func_L01_005B2560(void *);
extern s32 func_004E1F90(s32, s32, void *);
extern f32 func_00488A58(void *);
extern s32 func_004765F0(void *);
extern void func_00473A88(void *, u8, s32);
extern void func_00477AD0(u8 *, u8 *);
extern void func_L01_005AC970(u8 *, s32, s32);
extern void func_L01_0045B258(u8 *);
extern void func_L00_005F15B8(s32);
extern void func_L01_0045AD40(u8 *);
extern u8 func_00483368(void *);
extern s32 func_00453D20(s16 *);

/* Update the paired objects and save the first active position. */
void func_L01_0045A5D0(u8 *obj)
{
    u8 *vars = *(u8 **)(obj + 0xAC);
    if (func_L01_0045D380(obj)) {
        if (vars[0x458] && vars[0x45A] && func_L01_0045C5A0(obj)) {
            func_L01_0045AC58(obj);
            func_L01_0045D240(obj);
        }
        return;
    }
    if (D_0021DEC3[0]) {
        if (*(s16 *)(obj + 0xBC) != 0x2727) {
            func_L01_005926C8(obj, 0x2727, func_0045CEC8(*(s16 *)(obj + 0xBC)));
            func_L01_005926C8(*(u8 **)(vars + 0xAC), 0x2726,
                              func_0045CEC8(*(s16 *)(*(u8 **)(vars + 0xAC) + 0xBC)));
        }
    } else if (*(s16 *)(obj + 0xBC) == 0x2727) {
        func_L01_005926C8(obj, 0x2130, func_0045CEC8(*(s16 *)(obj + 0xBC)));
        func_L01_005926C8(*(u8 **)(vars + 0xAC), 0x2133,
                          func_0045CEC8(*(s16 *)(*(u8 **)(vars + 0xAC) + 0xBC)));
        func_L01_0056B7C8(obj);
        func_L01_0056B7C8(*(u8 **)(vars + 0xAC));
    }
    if (func_L01_005B2560(obj)) func_004E1F90(8, 0, obj);
    if (func_00488A58(obj) <= 0.0f && func_004765F0(obj) &&
        !(*(s32 *)((u8 *)func_004765F0(obj) + 4) & 0x100)) {
        func_00473A88(obj, 2, 2);
    }
    func_00477AD0(obj, NULL);
    if (*(f32 *)(vars + 0x280) < *(s32 *)(vars + 0x284) * 0.5f) {
        if (*(u16 *)(*(u8 **)(vars + 0x5F0) + 0x74) & 6) {
            *(u16 *)(*(u8 **)(vars + 0x5F0) + 0x74) &= ~6;
            *(u16 *)(*(u8 **)(vars + 0x5F0) + 0x74) |= 0x18;
        }
    }
    if (obj[0x20] == 9 || obj[0x20] == 6) *(s32 *)(vars + 0x50) &= ~8;
    else *(s32 *)(vars + 0x50) |= 8;
    func_L01_005AC970(obj, 5, -1);
    func_L01_0045B258(obj);
    func_L00_005F15B8((s32)obj);
    func_L01_0045AD40(obj);
    vars[0x482] = 0;
    if (func_00483368(obj)) *(s16 *)(vars + 0x60E) = 0;
    else func_00453D20((s16 *)(vars + 0x60E));
    if (!vars[0x61A] && *(s32 *)(vars + 0x140)) {
        *(vu0_q *)(vars + 0x590) = *(vu0_q *)(obj + 0x10);
        vars[0x61A] = 1;
    }
}
