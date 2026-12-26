#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct Dialog {
    u8 pad00[0x10];
    s32 active;
    u8 pad14[4];
    s16 choice;
    u8 pad1A[0x1AA];
    s32 phase;
    u32 pad1C8;
    s32 index;
    s32 selection;
} Dialog;
typedef struct Item {
    u8 disabled;
    u8 pad01[3];
    const char *text;
    s32 value;
} Item;
extern Dialog memcard_state_pal;
extern Item title_start_menu_entries[];
extern void memcard_update(void);
extern void ui_list_set_selection(s32, s32);
extern const char *text_get(s32);
extern void ui_list_set_geometry(s32, f32, f32, f32, f32);
extern void ui_list_set_header_image(s32, s32);
extern void ui_list_set_items(s32, s32, const Item *);
extern void ui_list_open(s32, void (*)(void));
extern void ui_menu_back_with_sound(void);
extern s32 sound_play_by_index(s32, s32, void *);
extern s32 sound_update(void);
/* Waits for the memory card to go idle, then builds a two-entry menu whose initial entry depends
   on the card's status word. */
void title_start_menu_open(s32 context)
{
    Item *rows;
    memcard_state_pal.active = 0;
    if (memcard_state_pal.index < 0) {
        memcard_state_pal.selection = 0;
        memcard_state_pal.index = 7;
    }
    /* 4A2F08 BGEZ continues waiting while the index is nonnegative. */
    while (memcard_state_pal.phase != 2 || memcard_state_pal.index >= 0) {
        memcard_update();
    }
    if (memcard_state_pal.choice >= -1) {
        ui_list_set_selection(context, 1);
    } else {
        ui_list_set_selection(context, 0);
    }
    rows = title_start_menu_entries;
    rows[0].text = text_get(0x23B5);
    /* 4A2F84 stores this text result in A0398's call delay slot. */
    rows[1].text = text_get(0x144);
    ui_list_set_geometry(context, 0.685f, 0.28f, 0.37109375f, 0.0480769239f);
    ui_list_set_header_image(context, 0);
    ui_list_set_items(context, 2, rows);
    ui_list_open(context, ui_menu_back_with_sound);
    sound_play_by_index(7, 0, NULL);
    sound_update();
}
