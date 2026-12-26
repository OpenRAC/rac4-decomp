#include "common.h"
#include "names/pal/levels.h"

extern s32 mp_screen_destroy(void *, s32);
extern void mp_game_settings_destructor(void *, s32);
extern u8 D_004BEBB0[];

/* Destroys the screen that owns the object at +0x278: disposes of that object, restores the
   method table and runs the base destructor. */
s32 mp_main_menu_destroy(void *menu, s32 flags)
{
    *(void **)((u8 *)menu + 88) = D_004BEBB0;
    mp_game_settings_destructor((u8 *)menu + 632, 2);
    return mp_screen_destroy(menu, flags);
}