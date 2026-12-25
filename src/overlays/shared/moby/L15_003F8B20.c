#include "common.h"

/* Reset the object's state block field at 0x68 and notify the manager. */
extern s32 func_005F4F60(s32 arg0, s32 arg1, void *arg2);

/* Calls func_005F4F60(1, 0, object), probably starting a sound, and clears the word at
   pvars+0x68. */
void func_L15_003F8B20(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    func_005F4F60(1, 0, moby);
    *(s32 *)(vars + 0x68) = 0;
}
