#include "weapon_scale.h"

extern int func_00547BB0(int a, int b);

const WeaponStatSlot *func_00548D68(s32 arg0, s32 arg1)
{
    if (arg1 >= 0xA) {
        arg1 = 9;
        return &D_003DE2A8[func_00547BB0(arg0, arg1)];
    }
    return &D_003DE2A8[func_00547BB0(arg0, arg1)];
}
