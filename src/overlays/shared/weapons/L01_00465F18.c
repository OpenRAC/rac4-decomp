#include "common.h"

extern void func_L01_00465ED0(void *arg0, s32 arg1, s32 arg2, s16 arg3);
extern void func_L01_00465EF0(u8 *object, s32 slot);

/* Copies the values of pvar slot `slot` into another slot, then clears the source slot. */
void func_L01_00465F18(u8 *moby, s32 dest_slot, s32 slot) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    s32 *p32 = (s32 *)(pvars + slot * 4 + 0x20);
    s16 *p16 = (s16 *)(pvars + slot * 2 + 0x10);
    func_L01_00465ED0(moby, dest_slot, *p32, *p16);
    func_L01_00465EF0(moby, slot);
}
