#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Row {
    u8 bytes[24];
} Row;
typedef struct List {
    u8 prefix[0x2C];
    s32 handle;
    u8 rest[0x3C];
} List;
typedef struct State {
    s32 phase, dirty;
    u8 prefix[0xD04];
    Row rows[64];
    List list;
    char text[16];
    s32 value, resources[5];
    s32 field13A0;
    u8 flag13A4, flag13A5;
    u8 rest[10];
    s32 field13B0, selection, special;
    u8 flag13BC;
} State;
typedef struct Config {
    u8 prefix[0x12];
    s16 selection;
    u8 rest[0x20];
    s16 special;
} Config;
typedef void (*Renderer)(List *, Row *, s32);
typedef s32 (*Predicate)(s32);
extern State D_00321B98;
extern u8 skin_menu_list[];
extern Config player_progress;
extern s32 is_online_game, D_0021EE58;
extern s32 skin_menu_widgets;
extern u8 D_001CDB40[];
extern void skin_menu_init_gui(void);
extern void ui_list_init_with_callback(List *, Row *, s32, Renderer, s32, s32);
extern void skin_menu_draw_row(List *, Row *, s32);
extern void ui_list_set_validator(List *, Predicate);
extern s32 skin_menu_can_afford_row(s32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern void ui_anim_set_rect_from_element(List *, s32, s32);
extern void ui_anim_set_visible(List *, s32);
extern s32 gui_group_append_element(s32, s32);
extern void ui_window_set_rect_from_element_pal(s32, s32, s32);
extern void ui_windows_set_count(s32, s32);
extern void ui_box_attach_before(s32, s32, s32, s32, s32);
extern u32 asset_cache_request_pal(void *, s32);
extern s32 gui_element_set_image_index(s32, u32);
extern s32 gui_image_set_source_pal(u32, u32);

void skin_menu_init(void)
{
    State *state;
    List *list;
    s32 group;
    u32 descriptor;
    {
        State *state = &D_00321B98;
        state->phase = 0;
        state->flag13A5 = 1;
        state->selection = player_progress.selection;
        state->field13A0 = 0;
        state->flag13A4 = 0;
        state->field13B0 = 0;
        state->flag13BC = 0;
        if (is_online_game == 0 && D_0021EE58 == 1) {
            state->special = player_progress.special;
        }
    }
    skin_menu_init_gui();
    list = (List *)skin_menu_list;
    state = (State *)((u32)list - 0x130C);
    ui_list_init_with_callback(list, (Row *)((u32)list - 0x600), 64, skin_menu_draw_row, 46, 1);
    ui_list_set_validator(list, skin_menu_can_afford_row);
    ui_anim_set_rect_from_element(list, ui_id_offset_pal(&skin_menu_widgets, 15), 0);
    ui_anim_set_visible(list, 1);
    gui_group_append_element(skin_menu_widgets, list->handle);
    ui_window_set_rect_from_element_pal(0, 0, ui_id_offset_pal(&skin_menu_widgets, 16));
    ui_windows_set_count(0, 1);
    group = skin_menu_widgets;
    ui_box_attach_before(0, 0, group, ui_id_offset_pal(&skin_menu_widgets, 16), 0);
    descriptor = (u32)D_001CDB40;
    state->text[0] = '0';
    state->value = 0;
    state->text[1] = 0;
    state->resources[0] = asset_cache_request_pal((void *)descriptor, -1);
    gui_element_set_image_index(ui_id_offset_pal(&skin_menu_widgets, 2), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&skin_menu_widgets, 2), state->resources[0]);
    state->resources[1] = asset_cache_request_pal((void *)(descriptor - 8), -1);
    gui_element_set_image_index(ui_id_offset_pal(&skin_menu_widgets, 1), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&skin_menu_widgets, 1), state->resources[1]);
    state->resources[2] = asset_cache_request_pal((void *)(descriptor + 0x3E8), -1);
    gui_element_set_image_index(ui_id_offset_pal(&skin_menu_widgets, 9), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&skin_menu_widgets, 9), state->resources[2]);
    state->resources[4] = asset_cache_request_pal((void *)(descriptor + 0x70), -1);
    gui_element_set_image_index(ui_id_offset_pal(&skin_menu_widgets, 10), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&skin_menu_widgets, 10), state->resources[4]);
    state->dirty = 7;
}
