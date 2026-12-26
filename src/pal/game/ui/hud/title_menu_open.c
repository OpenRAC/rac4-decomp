#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef void (*Callback)(s32);
typedef struct {
    u8 enabled;
    u8 unknown1[3];
    const char *text;
    Callback callback;
} MenuEntry;

u8 D_0021F700 = 0;
s32 D_0021F704 = 1;
extern MenuEntry title_menu_entries[];
extern void savegame_load_default(void);
extern s32 sound_play_by_index(s32, s32, s32);
extern char *text_get(s32);
extern void ui_list_set_geometry(s32, f32, f32, f32, f32);
extern void ui_list_set_header_image(s32, s32);
extern void ui_list_set_items(s32, s32, MenuEntry *);
extern void ui_list_open(s32, Callback);
extern void *title_menu_screen_get(void);
extern void gui_id_base_reset(void *);
extern s32 gui_queue_screen(void *);

/* Builds a five-entry menu in the given screen from text ids and opens it, running two one-time
   setup calls first when their flags are set. */
void title_menu_open(s32 index)
{
    if (D_0021F700) {
        savegame_load_default();
        D_0021F700 = 0;
    }
    if (D_0021F704) {
        sound_play_by_index(5, 0, 0);
        D_0021F704 = 0;
    }
    title_menu_entries[0].text = text_get(0x23A2);
    title_menu_entries[1].text = text_get(0x23A3);
    title_menu_entries[2].text = text_get(0x23A4);
    title_menu_entries[3].text = text_get(0x2F25);
    title_menu_entries[4].text = text_get(0x14F);
    ui_list_set_geometry(index, 0.685f, 0.28f, 0.37109375f, 0.048076923936605453f);
    ui_list_set_header_image(index, 0);
    ui_list_set_items(index, 5, title_menu_entries);
    ui_list_open(index, NULL);
    gui_id_base_reset(title_menu_screen_get());
    gui_queue_screen(title_menu_screen_get());
}
