#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_screen_destroy(void *, s32);
extern void mp_game_settings_destructor(void *, s32);
extern u8 game_list_menu_vtable[];

/* Destructor of the game list screen: restores its method table, destroys the settings object at
   offset 0x260 and runs the base screen destructor with the given flags. */
s32 game_list_menu_destroy(void *menu, s32 destroy_flags)
{
    *(void **)((u8 *)menu + 88) = game_list_menu_vtable;
    mp_game_settings_destructor((u8 *)menu + 0x260, 2);
    return mp_screen_destroy(menu, destroy_flags);
}
