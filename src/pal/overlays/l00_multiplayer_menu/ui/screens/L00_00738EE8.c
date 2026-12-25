#include "common.h"
#include "names/pal/levels.h"

extern s32 mp_screen_destroy(void *, s32);
extern void func_L00_00710200(void *, s32);
extern u8 D_004BC998[];

/* Destructor of the game list screen: restores its method table, destroys the settings object at
   offset 0x260 and runs the base screen destructor with the given flags. */
s32 func_L00_00738EE8(void *menu, s32 destroy_flags)
{
    *(void **)((u8 *)menu + 88) = D_004BC998;
    func_L00_00710200((u8 *)menu + 608, 2);
    return mp_screen_destroy(menu, destroy_flags);
}
