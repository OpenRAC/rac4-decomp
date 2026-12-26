#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Page {
    u8 pad0[0x10];
    f32 scale;
    u8 pad14[0x8];
    s32 x1C;
    s32 x20;
    u8 pad24[0x234];
} Page;

extern Page star_map_menus[];
extern s32 star_map_page;
extern char star_map_prompt_text[];
extern s32 current_challenge_index;
extern char star_map_two_prompt_format[];
extern char star_map_three_prompt_format[];
extern u8 D_001CDB38[];
extern s32 gui_context_current_pal(void);
extern void gui_layout_instantiate(s32 *, s32, s32);
extern void gui_set_page_root(s32, s32);
extern char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 ui_id_offset_pal(s32 *, s32);
extern s32 gui_element_set_text(s32, char *);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_image_index(s32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern s32 gui_element_get_size(s32, f32 *, f32 *);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 asset_cache_request_pal(void *, s32);
extern s32 gui_image_set_source_pal(s32, s32);

// Sets up a menu page: title and labels with their colours, four widgets
// scaled by the page scale, and two images.
void star_map_build(void)
{
    s32 ctx = gui_context_current_pal();
    Page *p = &star_map_menus[ctx];
    f32 x;
    f32 y;
    f32 s;

    gui_layout_instantiate(&star_map_page, 0x31, -1);
    gui_set_page_root(0xF, star_map_page);
    gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x11), star_map_prompt_text);
    if (current_challenge_index == -1) {
        libc_sprintf(star_map_prompt_text, star_map_two_prompt_format, text_get(0x2EE9), text_get(0x234F));
    } else {
        libc_sprintf(star_map_prompt_text, star_map_three_prompt_format, text_get(0x2EE9), text_get(0x234F), text_get(0x2350));
    }
    gui_element_set_color(ui_id_offset_pal(&star_map_page, 0x11), 0x80808080);
    gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x12), text_get(0x2EF1));
    gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x10), text_get(0x111));
    gui_element_set_color(ui_id_offset_pal(&star_map_page, 0x10), 0x80808080);
    gui_element_set_image_index(ui_id_offset_pal(&star_map_page, 0x9), 1);
    gui_element_set_image_index(ui_id_offset_pal(&star_map_page, 0xB), 1);
    gui_element_set_image_index(ui_id_offset_pal(&star_map_page, 0x1A), 0x754B);
    gui_element_set_color(ui_id_offset_pal(&star_map_page, 0x1A), 0x80808080);
    gui_element_set_position(ui_id_offset_pal(&star_map_page, 0x1B), 0.5f, 0.566f);
    gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x1B), text_get(0x2EEB));
    s = p->scale;
    y = x = 0.0f;
    gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x1C), text_get(0x2EEC));
    gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x20), text_get(0x2EED));
    gui_element_get_size(ui_id_offset_pal(&star_map_page, 0x1C), &x, &y);
    gui_element_set_size(ui_id_offset_pal(&star_map_page, 0x1C), s * x, s * y);
    gui_element_get_size(ui_id_offset_pal(&star_map_page, 0x1D), &x, &y);
    gui_element_set_size(ui_id_offset_pal(&star_map_page, 0x1D), s * x, s * y);
    gui_element_get_size(ui_id_offset_pal(&star_map_page, 0x20), &x, &y);
    gui_element_set_size(ui_id_offset_pal(&star_map_page, 0x20), s * x, s * y);
    gui_element_get_size(ui_id_offset_pal(&star_map_page, 0x21), &x, &y);
    gui_element_set_size(ui_id_offset_pal(&star_map_page, 0x21), s * x, s * y);
    gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x28), text_get(0x2EF8));
    gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x28), 0);
    p->x1C = asset_cache_request_pal(D_001CDB38 + 8, -1);
    gui_element_set_image_index(ui_id_offset_pal(&star_map_page, 7), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&star_map_page, 7), p->x1C);
    p->x20 = asset_cache_request_pal(D_001CDB38, -1);
    gui_element_set_image_index(ui_id_offset_pal(&star_map_page, 6), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&star_map_page, 6), p->x20);
    gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x17), 0);
}
