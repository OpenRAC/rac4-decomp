#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern u8 vendor_menu_exit_needs_confirm[];
extern char *text_get(s32);
extern void vendor_menu_exit_confirmed(s32);
extern void ui_menu_back(s32);
extern void ui_message_box_open(s32, char *, void (*)(s32), s32,
                          s32, s32, s32, f32);

/* Opens the confirmation view or restores state depending on the flag. */
void vendor_menu_exit(void)
{
    if (vendor_menu_exit_needs_confirm[0])
        ui_message_box_open(0, text_get(0x3515), vendor_menu_exit_confirmed,
                      3, 0, 0, 0, -1.0f);
    else
        ui_menu_back(0);
}
