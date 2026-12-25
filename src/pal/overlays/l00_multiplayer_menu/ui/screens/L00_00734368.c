#include "common.h"
#include "names/pal/levels.h"

extern s32 mp_screen_destroy(void *, s32);
extern void func_L00_00710200(void *, s32);
extern u8 D_004BC070[];

/* Destructor of the lobby list screen: restores its method table, destroys the member at offset
   0xCC8 and runs the base screen destructor with the given flags. */
s32 func_L00_00734368(void *menu, s32 destroy_flags)
{
    *(void **)((u8 *)menu + 88) = D_004BC070;
    func_L00_00710200((u8 *)menu + 3272, 2);
    return mp_screen_destroy(menu, destroy_flags);
}
