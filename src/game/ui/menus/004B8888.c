#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct GameSettings {
    char p[0xBC];
    unsigned char fBC;
} GameSettings;
extern GameSettings game_settings[];
extern void ui_play_sound(int);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_text(s32, u32);
extern const char *text_get(s32);
extern int options_menu_page;
extern int D_003D93E0[];
int D_0021F880[2] = {
    0x14F1, 0x14F0};
/* Toggle the display option and refresh its resource label. */
void func_004B8888(int a)
{
    s32 p;
    if (a) {
        game_settings[0].fBC = !game_settings[0].fBC;
        ui_play_sound(16);
    }
    p = ui_id_offset(&options_menu_page, D_003D93E0[0]);
    gui_element_set_text(p, (u32)text_get(D_0021F880[game_settings[0].fBC]));
}
