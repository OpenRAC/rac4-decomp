#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    char pad0[4];
    s32 object;
    s32 limit;
    s32 firstText;
    char pad10[4];
    s32 secondText;
} Record;

typedef struct {
    char pad0[0x34];
    char *entries;
    char pad38[0x18];
    s32 active;
    s32 index;
    char pad58[0x3C];
    s32 alternate;
} MenuState;

typedef struct {
    s32 id;
    s32 flags;
} GlobalState;

extern MenuState skin_menu_list[];
extern GlobalState D_00321B98[];
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 skin_menu_widgets;
extern const char skin_menu_blank_text[];

extern s32 mission_points_earned(s32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern const char *text_get(s32);
extern s32 gui_element_set_text(u32, const char *);
extern void ui_list_get_selected_rect_pal(void *, f32 *, f32 *, f32 *, f32 *);
extern void ui_box_set_rect(s32, s32, s32, f32, f32, f32, f32);
extern void streamed_texture_bank_switch(s32);
extern void streamed_class_request(s32);
extern void skin_menu_place_views(s32);

/* Shows the description of the highlighted entry, moves the highlight box, previews its skin on
   the matching character and clears dirty bit 2. */
void skin_menu_show_selected(void)
{
    MenuState *state;
    Record *record;
    f32 x, y, z, w;

    if (skin_menu_list[0].active != 0) {
        s32 index = skin_menu_list[0].index;
        char *entry = NULL;
        if (index >= 0) {
            entry = skin_menu_list[0].entries + index * 24;
        }
        record = *(Record **)(entry + 8);
        if (mission_points_earned(index) >= record->limit) {
            gui_element_set_text(ui_id_offset_pal(&skin_menu_widgets, 0x17), text_get(record->firstText));
            gui_element_set_text(ui_id_offset_pal(&skin_menu_widgets, 0x12), text_get(record->secondText));
        } else {
            gui_element_set_text(ui_id_offset_pal(&skin_menu_widgets, 0x17), text_get(0x16F));
            gui_element_set_text(ui_id_offset_pal(&skin_menu_widgets, 0x12), text_get(0x16F));
        }
        state = skin_menu_list;
        ui_list_get_selected_rect_pal(state, &x, &y, &z, &w);
        ui_box_set_rect(0, 0, 0, x, y, z, w);
        if (is_online_game == 0 && D_0021EE58 == 1) {
            if (state->alternate == 0) {
                streamed_texture_bank_switch(record->object);
            } else {
                streamed_class_request(record->object);
            }
        } else {
            streamed_texture_bank_switch(record->object);
        }
        skin_menu_place_views(record->object);
    } else {
        gui_element_set_text(ui_id_offset_pal(&skin_menu_widgets, 0x12), text_get(0x2F29));
        gui_element_set_text(ui_id_offset_pal(&skin_menu_widgets, 0x17), skin_menu_blank_text);
    }
    D_00321B98[0].flags &= ~2;
}
