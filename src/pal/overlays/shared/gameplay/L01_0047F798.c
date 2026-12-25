#include "common.h"

extern void func_0046C6B0(void *);
extern void func_L01_0047F870(u8 *object);
extern s32 func_L01_0047F948(u8 *object);
extern void func_L01_0047FBF0(u8 *object, s32 flag);
extern void func_L01_005264B8(s32);
extern void func_00474368(u8 *object, s32 new_state, s32 param);

/* Updates a trigger object: in state 1 it counts frames until its test passes, then applies its
   switch to the linked objects and moves to state 2. */
void func_L01_0047F798(u8 *moby) {
    u8 *vars;

    if (moby[0x20] == 0) {
        func_L01_0047F870(moby);
    }
    vars = *(u8 **)(moby + 0xAC);
    switch (moby[0x20]) {
    case 1:
        (*(u16 *)(moby + 0x6A))++;
        if (func_L01_0047F948(moby) != 0) {
            if (*(u16 *)(moby + 0x6A) >= 4 && *(s32 *)(vars + 0x34) != -1) {
                func_L01_005264B8(*(s32 *)(vars + 0x34));
            }
            func_L01_0047FBF0(moby, vars[0x39] != 0);
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        func_0046C6B0(moby);
        break;
    }
}
