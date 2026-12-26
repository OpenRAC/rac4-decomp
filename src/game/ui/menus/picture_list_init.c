#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 title_text;
    s32 body_text;
    s32 picture_index;
} PictureListEntry;

extern s32 asset_cache_request(void *, s32);
extern void ui_boxes_set_count(s32, s32);
extern void ui_box_attach_before(s32, s32, s32, s32, s32);
extern void ui_windows_set_count(s32, s32);
extern void ui_anim_set_visible(void *, s8);
extern void ui_anim_set_rect_from_element(void *, s32, s32);
extern void ui_list_init_with_callback(void *, void *, s32, void *, s32, s32);
extern void ui_list_set_selected(void *, s32);
extern void ui_list_insert_row(void *, void *, s32);
extern s32 ui_id_offset(s32 *, s32);
extern void picture_list_draw_row(void);
extern void picture_list_init_widgets(void);
extern s32 gui_context_current(void);
extern s32 gui_group_append_element(s32, s32);
extern s32 gui_image_set_source(s32, s32);
extern void ui_window_set_rect_from_element(s32, s32, s32);
extern s32 picture_list_get_title_text_id(s32);
extern s32 picture_list_get_text_id(s32);
extern s32 picture_list_get_picture_index(s32);
extern s32 gui_element_set_image_index(s32, s32);

extern u8 picture_list_image_asset[];
extern s32 picture_list_gui;
extern u8 picture_list_screens[];
extern PictureListEntry picture_list_rows[];

/* Builds the nine-entry menu list of the current screen and caches the textures it draws. */
void picture_list_init(void)
{
    s32 i;
    s32 index;
    s32 *state;
    u8 *obj;
    PictureListEntry *e;
    s32 key;
    u8 *p;

    i = 0;
    index = gui_context_current();
    state = (s32 *)(picture_list_screens + index * 0x15C);
    picture_list_init_widgets();
    obj = (u8 *)state + 0xF0;
    state[0] = 1;
    state[1] = 0;
    ui_list_init_with_callback(obj, state + 6, 9, picture_list_draw_row, 0x27, 1);
    gui_group_append_element(picture_list_gui, *(s32 *)(obj + 0x2C));
    ui_anim_set_rect_from_element(obj, ui_id_offset(&picture_list_gui, 0xA), 1);
    ui_anim_set_visible(obj, 1);
    ui_window_set_rect_from_element(index, 0, ui_id_offset(&picture_list_gui, 0xD));
    ui_windows_set_count(index, 1);
    key = picture_list_gui;
    ui_box_attach_before(index, 0, key, ui_id_offset(&picture_list_gui, 0xD), 0);
    ui_boxes_set_count(index, 1);
    e = picture_list_rows;
    do {
        ui_list_insert_row((u8 *)state + 0xF0, e, -1);
        e->title_text = picture_list_get_title_text_id(i);
        e->body_text = picture_list_get_text_id(i);
        e->picture_index = picture_list_get_picture_index(i);
        i++;
        e++;
    } while (i < 9);
    p = (u8 *)state + 0xF0;
    if (*(s32 *)(p + 0x50) > 0) {
        ui_list_set_selected(p, 0);
    }
    state[3] = asset_cache_request(picture_list_image_asset, -1);
    gui_element_set_image_index(ui_id_offset(&picture_list_gui, 4), 1);
    gui_image_set_source(ui_id_offset(&picture_list_gui, 4), state[3]);
    gui_element_set_image_index(ui_id_offset(&picture_list_gui, 0xB), 1);
    state[5] = asset_cache_request(picture_list_image_asset - 0x40, -1);
    gui_element_set_image_index(ui_id_offset(&picture_list_gui, 1), 1);
    gui_image_set_source(ui_id_offset(&picture_list_gui, 1), state[5]);
    state[2] = 7;
}
