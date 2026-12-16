/* cflags: */
/* C from the PAL source src/pal/game/00431278.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

s32 func_00506BB8(void);
s32 func_00506B70(s32 arg0);
s32 func_00507C40(s32 arg0);
s32 func_00506000(s32 arg0, s32 arg1);

/* Selects the given context, clears the 20 entries 0x1D0001.. if the group exists, then restores the context. */
void func_00430DF0(s32 arg0)
{
    s32 index;
    s32 i;

    index = func_00506BB8();
    func_00506B70(arg0);
    if (func_00507C40(0x1D0000) == 0) {
        func_00506B70(index);
        return;
    }
    for (i = 0; i < 0x14; i++) {
        func_00506000(0x1D0001 + i, 0);
    }
    func_00506B70(index);
}
