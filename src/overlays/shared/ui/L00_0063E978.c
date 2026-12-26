#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void ui_play_sound();                                 /* extern */
s32 ui_take_menu_button();                               /* extern */
void ui_menu_enter_pending_page(s32);                               /* extern */
void ui_list_close(s32);                               /* extern */
void menu_close_all_request();                              /* extern */

/* When menu button code 13 is pressed, sets the flag D_0021EEBF and probably plays menu sound 6.
   In every case closes the context's list and calls `ui_menu_enter_pending_page`. */
void func_L00_0063E978(s32 context) {
    if (ui_take_menu_button(6) == 0xD) {
        menu_close_all_request();
        ui_play_sound(6);
    }
    ui_list_close(context);
    ui_menu_enter_pending_page(context);
}
