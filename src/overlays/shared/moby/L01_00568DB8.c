#include "common.h"

extern s32 func_L00_005C8CF0(s16);
extern void *func_L00_005DEBD0(s32, s32, s32);
extern void func_L01_005926C8(void *, s32, s32);

typedef s32 (*Fn0)();

/* Unless the hook of class 0x20A3 returns non-zero, looks up the replacement class of the moby
   and, if it differs, applies it with func_L01_005926C8. */
void func_L01_00568DB8(u8 *moby) {
    void **hook;
    s32 new_class;

    hook = func_L00_005DEBD0(0x20A3, 0x10, 0x1C);
    if (hook != 0 && hook[5] != 0 && ((Fn0)hook[5])() != 0) {
        return;
    }
    new_class = func_L00_005C8CF0(*(s16 *)(moby + 0xBC));
    if (new_class != *(s16 *)(moby + 0xBC)) {
        func_L01_005926C8(moby, new_class, new_class);
    }
}
