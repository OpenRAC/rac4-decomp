#include "ee_color.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct {
    u8 pad[0x14];
    f32 x, y, w, h;
    u8 visible, p25[11];
    s32 row_count;
    u8 p34[16], has_image, p45[7];
    s32 flag;
    void *handle;
    u8 p54[0x1ac];
} UiList;
extern UiList ui_lists[];
extern u8 ui_list_header_image_asset[];
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_color(s32, u32);
extern void *asset_cache_request(void *, s32);
extern void asset_cache_release_handle_ntsc(void *);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 gui_image_set_source(s32, void *);
extern u32 ui_palette_get_color(s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_position(s32, f32, f32);

/* Lays out all GUI elements of a list: header (an image or a colored bar), rows, footer and
   corners. */
void ui_list_layout(s32 context) {
    UiList *list = &ui_lists[context];
    f32 h, total, y;
    s32 row;
    gui_element_set_visible(context * 64 + 20 * 65536 + 2, list->visible);
    if (list->has_image) {
        h = list->w * 0.48582998f;
        gui_element_set_color(context * 64 + 20 * 65536 + 4, (ee_rgb(128, 128, 128) | ee_alpha(128)));
        if (!list->handle) {
            list->handle = asset_cache_request(ui_list_header_image_asset, -1);
            gui_element_set_image_index(context * 64 + 20 * 65536 + 4, 1);
            gui_image_set_source(context * 64 + 20 * 65536 + 4, list->handle);
        }
    } else {
        h = 0.024038462f;
        if (list->handle) {
            asset_cache_release_handle_ntsc(list->handle);
            list->handle = NULL;
            gui_element_set_image_index(context * 64 + 20 * 65536 + 4, 0);
        }
        gui_element_set_color(context * 64 + 20 * 65536 + 4, ui_palette_get_color(1, 0));
    }
    gui_element_set_size(context * 64 + 20 * 65536 + 4, list->w, h);
    total = list->h * list->row_count;
    total += (list->row_count + 1) * 0.0072115385f;
    total += h + 0.024038462f;
    y = list->y - total * 0.5f;
    y += h * 0.5f;
    gui_element_set_position(context * 64 + 20 * 65536 + 4, list->x, y);
    gui_element_set_color(context * 64 + 20 * 65536 + 4,
                  list->has_image ? (ee_rgb(128, 128, 128) | ee_alpha(128)) : ui_palette_get_color(1, 0));
    y += h * 0.5f;
    if (list->flag && list->has_image) {
        gui_element_set_visible(context * 64 + 20 * 65536 + 12, 1);
        gui_element_set_position(context * 64 + 20 * 65536 + 12, list->x, y + -0.03f);
    } else {
        gui_element_set_visible(context * 64 + 20 * 65536 + 12, 0);
    }
    y += 0.0072115385f;
    y += list->h * 0.5f;
    for (row = 0; row < list->row_count; row++) {
        gui_element_set_position(context * 64 + 20 * 65536 + 14 + row * 2, list->x, y);
        gui_element_set_size(context * 64 + 20 * 65536 + 14 + row * 2, list->h * 20.800001f, list->h * 20.800001f);
        gui_element_set_position(context * 64 + 20 * 65536 + 13 + row * 2, list->x, y);
        gui_element_set_size(context * 64 + 20 * 65536 + 13 + row * 2, list->w, list->h);
        y += list->h + 0.0072115385f;
    }
    y -= list->h * 0.5f;
    gui_element_set_position(context * 64 + 20 * 65536 + 5, list->x, y + 0.012019231f);
    gui_element_set_size(context * 64 + 20 * 65536 + 5, list->w, 0.024038462f);
    gui_element_set_position(context * 64 + 20 * 65536 + 8, list->x - list->w * 0.5f, list->y - total * 0.5f);
    gui_element_set_position(context * 64 + 20 * 65536 + 9, list->x + list->w * 0.5f, list->y - total * 0.5f);
    gui_element_set_position(context * 64 + 20 * 65536 + 10, list->x - list->w * 0.5f, list->y + total * 0.5f);
    gui_element_set_position(context * 64 + 20 * 65536 + 11, list->x + list->w * 0.5f, list->y + total * 0.5f);
}
