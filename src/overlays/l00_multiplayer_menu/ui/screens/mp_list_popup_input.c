#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_screen_input_selected_widget();
extern void mp_screen_set_hint(void *, u32);
extern void mp_list_popup_move();
extern void mp_profile_editor_set_preview_clip();
extern s32 mp_menu_play_sound(s32 identifier);
extern void *mp_menu_manager;

/* Handles input on the list popup: up and down move the selection, confirm picks it and switches
   to screen 0x2A, back marks it canceled; other buttons go to the base handler. Returns 1 when
   the event is used up. */
s32 mp_list_popup_input(void *menu, s32 button) {
    u8 *p = (u8 *)menu;
    mp_profile_editor_set_preview_clip(1, 0, 0x190, 0, 0x82);
    if (button == 1) {
        mp_list_popup_move(menu, -1);
        return 1;
    }
    if (button == 2) {
        mp_list_popup_move(menu, 1);
        return 1;
    }
    if (button == 7) {
        if (*(u8 *)(p + 0x674) != 0) {
            mp_menu_play_sound(0xBB);
        }
        *(s32 *)((u8 *)mp_menu_manager + 0x118) = 0x2A;
        return 1;
    }
    if (button == 5) {
        if (*(u8 *)(p + 0x674) != 0) {
            mp_menu_play_sound(0xBC);
        }
        *(u8 *)(p + 0x66C) = 1;
    }
    if (mp_screen_input_selected_widget(menu, button) != 0) {
        return 1;
    }
    if (*(s32 *)(p + 0x230) != -1) {
        void *o = *(void **)((u32)p + (*(s32 *)(p + 0x230) << 2) + 0xB0);
        mp_screen_set_hint(menu, (*(s32 (**)(void *))(*(u8 **)((u8 *)o + 0x58) + 0x44))(o));
    } else {
        mp_screen_set_hint(menu, 0xFFFFFFFF);
    }
    *(s32 *)(p + 0x670) = *(s32 *)(p + 0x230);
    return 0;
}
