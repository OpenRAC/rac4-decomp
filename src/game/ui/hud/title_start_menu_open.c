#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct CardJob {
    char p[0x10];
    s32 card_status;
    char p14[4];
    s16 save_slot;
    char q[0x1C4 - 0x1A];
    s32 state, step, queued_state, queued_port;
} CardJob;

typedef struct TitleStartMenuItems {
    s32 f0;
    s32 first_text;
    s32 f8;
    s32 fC;
    s32 second_text;
} TitleStartMenuItems;

extern CardJob memcard_state[];
extern TitleStartMenuItems title_start_menu_entries[];

extern s32 text_get(s32);
extern void memcard_update(void);
extern void ui_list_open(s32 arg0, void (*arg1)());
extern void ui_list_set_geometry(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
extern void ui_list_set_items(s32 slot, s32 count, void *items);
extern void ui_list_set_header_image(s32 arg0, s8 arg1);
extern void ui_list_set_selection(s32 arg0, s32 arg1);
extern void sound_update(void);
extern s32 sound_play_by_index(u32 index, s32 param_a, s32 param_b);
extern void ui_menu_back_with_sound(void *a0);

/* Waits for the memory card to go idle, then builds a two-entry menu whose initial entry depends
   on the card's status word. */
void title_start_menu_open(s32 screen) {
    memcard_state[0].card_status = 0;
    if (memcard_state[0].queued_state < 0) {
        memcard_state[0].queued_port = 0;
        memcard_state[0].queued_state = 7;
    }
    while (memcard_state[0].state != 2 || memcard_state[0].queued_state >= 0) {
        memcard_update();
    }
    if (memcard_state[0].save_slot >= -1) {
        ui_list_set_selection(screen, 1);
    } else {
        ui_list_set_selection(screen, 0);
    }
    title_start_menu_entries[0].first_text = text_get(0x23B5);
    title_start_menu_entries[0].second_text = text_get(0x144);
    ui_list_set_geometry(screen, 0.685f, 0.28f, 0.37109375f, 0.048076924f);
    ui_list_set_header_image(screen, 0);
    ui_list_set_items(screen, 2, title_start_menu_entries);
    ui_list_open(screen, ui_menu_back_with_sound);
    sound_play_by_index(7, 0, 0);
    sound_update();
}
