/* cflags: -mno-split-addresses */
#include "pal/spawn_slot.h"

extern u8 *D_00222E14[];

extern s32 func_004730F8(u8 *);
extern void func_L01_0056E360(u8 *, SpawnSlot *);
extern void func_L01_0056FE58(u8 *, s32, SpawnSlot *, u8 *, u8 *);
extern s32 func_L01_00570200(u8 *, u8 *);
extern u8 *func_L01_0058CEA0(s32);
extern s32 func_L01_0059C740(vu0_q value);

// PAL version of func_L01_0056C6C0: spawn (or reuse) the object of a spawn point; the
// count copied from +0x1A0 to +0x1A2 is converted to 50 Hz ((n * 5 + 2) / 6).
u8 *func_L01_0056F280(vu0_q arg0, SpawnRotation arg1, SpawnSlot *arg2, u8 *arg3, u8 *arg4) {
    u8 *obj;
    s32 id;

    if (arg2->f4 != -1) {
        obj = D_00222E14[0] + (arg2->f4 << 8);
        if (func_004730F8(obj) == 0) {
            func_L01_00570200(arg4 + 0xD0, obj);
        }
    } else {
        id = arg2->f0;
        if (id == 0x253B) {
            id = 0x99C;
        }
        obj = func_L01_0058CEA0(id);
        if (obj != 0) {
        *(vu0_q *)(obj + 0x10) = arg0;
        *(SpawnRotation *)(obj + 0xF0) = arg1;
        if (func_L01_0059C740(arg0) != 0) {
            *(u16 *)(obj + 0x34) &= 0xFF7F;
        } else {
            *(u16 *)(obj + 0x34) |= 0x80;
        }
        arg2->f18 = obj;
        func_L01_00570200(arg4 + 0xD0, obj);
        }
    }
    if (obj != 0) {
        func_L01_0056FE58(obj, arg2->f4 != -1, arg2, arg3, arg4);
        func_L01_0056E360(arg3, arg2);
        *(u16 *)(arg3 + 0x1A2) = (*(s16 *)(arg3 + 0x1A0) * 5 + 2) / 6;
    }
    return obj;
}
