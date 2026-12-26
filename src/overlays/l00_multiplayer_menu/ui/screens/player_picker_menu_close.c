#include "common.h"
#include "names/levels.h"

// While +0x260 is set: call `mp_menu_play_sound`(0xBC) and the three updates, then clear it.

typedef struct PlayerPickerMenu {
    char _p0[0x260];
    u8 widgets_open;
} PlayerPickerMenu;

extern void mp_menu_play_sound(s32 arg0);
extern void mp_screen_close_widgets(PlayerPickerMenu *arg0);
extern void mp_screen_close_frame(PlayerPickerMenu *arg0);
extern void mp_screen_pop_layer(PlayerPickerMenu *arg0);

/* While the flag at +0x260 is set, plays sound 0xBC, runs the three page release routines and
   clears the flag. */
void player_picker_menu_close(PlayerPickerMenu *menu) {
    if (menu->widgets_open != 0) {
        mp_menu_play_sound(0xBC);
        mp_screen_close_widgets(menu);
        mp_screen_close_frame(menu);
        mp_screen_pop_layer(menu);
        menu->widgets_open = 0;
    }
}
