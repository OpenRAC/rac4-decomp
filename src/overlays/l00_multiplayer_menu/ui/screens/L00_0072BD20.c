#include "common.h"
#include "names/levels.h"

extern s32 mp_screen_destroy(void *, s32);
extern void func_L00_0070C3E0(void *, s32);
extern u8 D_004BBD20[];

/* Destructor of the create game screen: restores its method table, destroys the settings object
   at offset 0x2A4 and runs the base screen destructor with the given flags. */
s32 func_L00_0072BD20(void *menu, s32 destroy_flags)
{
    *(void **)((u8 *)menu + 88) = D_004BBD20;
    func_L00_0070C3E0((u8 *)menu + 676, 2);
    return mp_screen_destroy(menu, destroy_flags);
}
