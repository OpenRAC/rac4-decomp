#include "common.h"
#include "names/levels.h"

extern s32 mp_screen_destroy(void *, s32);
extern void func_L00_0070C3E0(void *, s32);
extern u8 D_004BBF70[];

/* Destructor of the lobby list screen: restores its method table, destroys the member at offset
   0xCC8 and runs the base screen destructor with the given flags. */
s32 func_L00_0072FDF0(void *menu, s32 destroy_flags)
{
    *(void **)((u8 *)menu + 88) = D_004BBF70;
    func_L00_0070C3E0((u8 *)menu + 0xCC8, 2);
    return mp_screen_destroy(menu, destroy_flags);
}
