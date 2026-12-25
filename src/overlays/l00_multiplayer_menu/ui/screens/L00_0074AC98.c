#include "common.h"
#include "names/levels.h"

extern s32 mp_screen_destroy(void *, s32);
extern void func_L00_0070C3E0(void *, s32);
extern u8 D_004BEAB0[];

/* Destroys the screen that owns the object at +0x278: disposes of that object, restores the
   method table and runs the base destructor. */
s32 func_L00_0074AC98(void *menu, s32 flags)
{
    *(void **)((u8 *)menu + 88) = D_004BEAB0;
    func_L00_0070C3E0((u8 *)menu + 0x278, 2);
    return mp_screen_destroy(menu, flags);
}
