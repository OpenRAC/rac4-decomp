#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 pad0, pad4;
    s32 flags;
    s32 padC, tab;
    char pad14[0x50];
    f32 scroll;
    char tail[0xC];
} State;
extern State weapon_mod_menus[];
extern s32 D_00221888;
extern s32 gui_context_current(void);
extern f32 math_approach_fraction(f32 *, f32, f32, f32);
extern s32 gui_element_set_position(s32, f32, f32);
/* Eases the scroll offset toward the position of the current tab and moves the widget with it;
   clears flag bit 3 once the offset has arrived. */
void weapon_mod_menu_scroll_tabs(void)
{
    State *menu = weapon_mod_menus + gui_context_current();
    if (math_approach_fraction(&menu->scroll, (f32)menu->tab * -0.22596153616905212f, 0.2f, 0.01f) != 0.0f)
        gui_element_set_position(D_00221888, 0.5f, menu->scroll + 0.5f);
    else
        menu->flags &= ~8;
}
