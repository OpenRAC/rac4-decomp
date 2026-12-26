#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 text_get(s32);
extern void savegame_load_default(void);
extern void ui_list_open(s32 arg0, void (*arg1)());
extern void ui_list_set_geometry(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
extern void ui_list_set_items(s32 slot, s32 count, void *items);
extern void ui_list_set_header_image(s32 arg0, s8 arg1);
extern void *title_menu_screen_get(void);
extern s32 sound_play_by_index(u32 index, s32 param_a, s32 param_b);
extern void gui_id_base_reset(void *arg0);
extern s32 gui_queue_screen(void *arg0);

u8 D_0021F660 = 0;
s32 title_menu_open_sound_pending = 1;
extern s32 title_menu_entries[];

/* Builds a five-entry menu in the given screen from text ids and opens it, running two one-time
   setup calls first when their flags are set. */
void title_menu_open(s32 screen) {
    if (D_0021F660 != 0) {
        savegame_load_default();
        D_0021F660 = 0;
    }
    if (title_menu_open_sound_pending != 0) {
        sound_play_by_index(5, 0, 0);
        title_menu_open_sound_pending = 0;
    }
    title_menu_entries[1] = text_get(0x23A2);
    title_menu_entries[4] = text_get(0x23A3);
    title_menu_entries[7] = text_get(0x23A4);
    title_menu_entries[10] = text_get(0x2F25);
    title_menu_entries[13] = text_get(0x14F);
    ui_list_set_geometry(screen, 0.685f, 0.28f, 0.37109375f, 0.048076924f);
    ui_list_set_header_image(screen, 0);
    ui_list_set_items(screen, 5, title_menu_entries);
    ui_list_open(screen, 0);
    gui_id_base_reset(title_menu_screen_get());
    gui_queue_screen(title_menu_screen_get());
}
