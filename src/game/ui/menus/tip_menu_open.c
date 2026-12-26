#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s8 f0;
    s32 f4;
    s32 tip_index;
} TipRow;

extern s32 game_is_challenge_mode(void);
extern u32 asset_cache_request(void *descriptor, s32 sectorBase);
extern void ui_box_attach_before(s32 slot, s32 offset, s32 param_a, s32 param_b, s32 mode);
extern void ui_window_set_rect_from_element(s32 param_a, s32 param_b, s32 source);
extern void ui_windows_set_count(s32 player, s32 count);
extern void ui_anim_set_visible(void *arg0, s8 arg1);
extern void ui_anim_set_rect_from_element(void *param_a, s32 source, s32 param_b);
extern void ui_list_init_with_callback(void *arg0, void *arg1, s32 arg2, void *arg3, s32 arg4, s32 arg5);
extern void ui_list_clear_rows(void *arg0);
extern void ui_list_set_selected(void *, s32);
extern void ui_list_insert_row(void *, void *, s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void tip_menu_init_widgets(void);
extern u32 tip_get_popup_id(s32 i);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_context_current(void);
extern s32 gui_group_append_element(u32 id, s32 amount);
extern s32 gui_image_set_source(u32 id, u32 value);
extern void tip_menu_draw_row(void);

extern unsigned int tip_seen_bits[];
extern u8 tip_menu_image_asset[];
extern s32 tip_menu_gui;
extern u8 tip_menu_screens[];
extern TipRow tip_menu_rows[];

/* Builds the tip list of the current player: title widgets and a row for each of 21 tips that
   has been seen (or all, when `game_is_challenge_mode` says so), plus the pictures. */
void tip_menu_open(void) {
    s32 i;
    s32 index;
    s32 *state;
    u8 *obj;
    u8 *p;
    unsigned int *bits;
    TipRow *e;
    s32 hit;
    s32 key;
    u32 tip_id;

    i = 0;
    index = gui_context_current();
    state = (s32 *)(tip_menu_screens + index * 0x280);
    tip_menu_init_widgets();
    obj = (u8 *)state + 0x210;
    state[0] = 1;
    state[1] = 0;
    ui_list_init_with_callback(obj, state + 6, 0x15, tip_menu_draw_row, 0x1E, 1);
    hit = *(s32 *)(obj + 0x2C);
    gui_group_append_element(tip_menu_gui, hit);
    ui_anim_set_rect_from_element(obj, ui_id_offset(&tip_menu_gui, 9), 1);
    ui_anim_set_visible(obj, 1);
    ui_window_set_rect_from_element(index, 0, ui_id_offset(&tip_menu_gui, 0xA));
    ui_windows_set_count(index, 1);
    key = tip_menu_gui;
    ui_box_attach_before(index, 0, key, ui_id_offset(&tip_menu_gui, 0xA), 0);
    ui_list_clear_rows(obj);
    bits = tip_seen_bits;
    e = tip_menu_rows;
    do {
        hit = 0;
        tip_id = tip_get_popup_id(i);
        if ((bits[tip_id >> 5] & (1 << (tip_id & 0x1F))) || game_is_challenge_mode() != 0) {
            hit = 1;
        }
        p = (u8 *)state + 0x210;
        if (hit) {
            ui_list_insert_row(p, e, -1);
            e->tip_index = i;
            e->f4 = i;
            e->f0 = 0;
        }
        i++;
        e++;
    } while (i < 0x15);
    if (*(s32 *)(p + 0x50) > 0) {
        ui_list_set_selected(p, 0);
    }
    gui_element_set_image_index(ui_id_offset(&tip_menu_gui, 3), 1);
    state[4] = asset_cache_request(tip_menu_image_asset, -1);
    gui_element_set_image_index(ui_id_offset(&tip_menu_gui, 7), 1);
    gui_image_set_source(ui_id_offset(&tip_menu_gui, 7), state[4]);
    state[5] = asset_cache_request(tip_menu_image_asset - 0x30, -1);
    gui_element_set_image_index(ui_id_offset(&tip_menu_gui, 1), 1);
    gui_image_set_source(ui_id_offset(&tip_menu_gui, 1), state[5]);
    state[2] = 7;
}
