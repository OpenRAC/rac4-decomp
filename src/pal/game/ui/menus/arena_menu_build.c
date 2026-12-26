#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct ArenaMenu {
    u8 pad0[0x10];
    s32 first_image_handle;
    s32 second_image_handle;
    u8 pad18[0x51C];
} ArenaMenu;

typedef struct IconStyle {
    u8 pad0[0x8];
    s32 image_index;
    u32 color;
} IconStyle;

extern ArenaMenu arena_menus[];
extern s32 arena_menu_page_pal;
extern char arena_menu_prompt_text[];
extern u8 D_0021F9D9;
extern s32 current_level;
extern char D_0021F9A0[];
extern char arena_menu_prompt_format[];
extern u8 D_001CDB38[];
extern s32 gui_context_current_pal(void);
extern void gui_layout_instantiate(s32 *, s32, s32);
extern void gui_set_page_root(s32, s32);
extern char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 ui_id_offset_pal(s32 *, s32);
extern s32 gui_element_set_text(s32, char *);
extern void gui_element_set_color(s32, u32);
extern s32 gui_element_set_visible(s32, s32);
extern IconStyle *mission_rewards_get_by_index(s32);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 gui_text_box_set_options(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_shadow(s32, s32);
extern s32 gui_text_box_set_scroll_pal(s32, s32, s32, f32);
extern void arena_menu_show_totals(void);
extern s32 asset_cache_request_pal(void *, s32);
extern s32 gui_image_set_source_pal(s32, s32);

// Sets up a menu page (same layout as `challenge_menu_build_widgets`): title, labels and
// colours, four coloured icons and two images.
void arena_menu_build(void)
{
    s32 ctx = gui_context_current_pal();
    ArenaMenu *p = &arena_menus[ctx];
    IconStyle *c;

    gui_layout_instantiate(&arena_menu_page_pal, 0x2F, -1);
    gui_set_page_root(0xF, arena_menu_page_pal);
    gui_element_set_text(ui_id_offset_pal(&arena_menu_page_pal, 0x2C), arena_menu_prompt_text);
    if ((!D_0021F9D9 && current_level == 15) || current_level == 35) {
        libc_sprintf(arena_menu_prompt_text, D_0021F9A0, text_get(0x234F), text_get(0x2350));
    } else {
        libc_sprintf(arena_menu_prompt_text, arena_menu_prompt_format, text_get(0x2EE9), text_get(0x234F), text_get(0x2350));
    }
    gui_element_set_color(ui_id_offset_pal(&arena_menu_page_pal, 0x2C), 0x80808080);
    gui_element_set_text(ui_id_offset_pal(&arena_menu_page_pal, 0x21), text_get(0x3009));
    gui_element_set_text(ui_id_offset_pal(&arena_menu_page_pal, 0x1F), text_get(0x300A));
    gui_element_set_text(ui_id_offset_pal(&arena_menu_page_pal, 0x22), text_get(0x300B));
    gui_element_set_text(ui_id_offset_pal(&arena_menu_page_pal, 0x1D), text_get(0x305A));
    gui_element_set_color(ui_id_offset_pal(&arena_menu_page_pal, 0x22), 0x80808080);
    gui_element_set_color(ui_id_offset_pal(&arena_menu_page_pal, 0x1D), 0x80808080);
    gui_element_set_visible(ui_id_offset_pal(&arena_menu_page_pal, 0x10), 0);
    gui_element_set_visible(ui_id_offset_pal(&arena_menu_page_pal, 0x11), 0);
    gui_element_set_visible(ui_id_offset_pal(&arena_menu_page_pal, 0x12), 0);
    gui_element_set_text(ui_id_offset_pal(&arena_menu_page_pal, 0x2B), text_get(0x300C));
    gui_element_set_text(ui_id_offset_pal(&arena_menu_page_pal, 0x23), text_get(0x300D));
    gui_element_set_text(ui_id_offset_pal(&arena_menu_page_pal, 0x27), text_get(0x2F07));
    gui_element_set_text(ui_id_offset_pal(&arena_menu_page_pal, 0x25), text_get(0x2F08));
    gui_element_set_text(ui_id_offset_pal(&arena_menu_page_pal, 0x2E), text_get(0x174));
    gui_element_set_color(ui_id_offset_pal(&arena_menu_page_pal, 0x2B), 0x80808080);
    gui_element_set_color(ui_id_offset_pal(&arena_menu_page_pal, 0x27), 0x80808080);
    gui_element_set_color(ui_id_offset_pal(&arena_menu_page_pal, 0x25), 0x80808080);
    gui_element_set_color(ui_id_offset_pal(&arena_menu_page_pal, 0x23), 0x80808080);
    gui_element_set_color(ui_id_offset_pal(&arena_menu_page_pal, 0x2E), 0x80808080);
    c = mission_rewards_get_by_index(7);
    gui_element_set_image_index(ui_id_offset_pal(&arena_menu_page_pal, 0x13), c->image_index);
    gui_element_set_color(ui_id_offset_pal(&arena_menu_page_pal, 0x13), c->color);
    c = mission_rewards_get_by_index(8);
    gui_element_set_image_index(ui_id_offset_pal(&arena_menu_page_pal, 0x14), c->image_index);
    gui_element_set_color(ui_id_offset_pal(&arena_menu_page_pal, 0x14), c->color);
    c = mission_rewards_get_by_index(9);
    gui_element_set_image_index(ui_id_offset_pal(&arena_menu_page_pal, 0x15), c->image_index);
    gui_element_set_color(ui_id_offset_pal(&arena_menu_page_pal, 0x15), c->color);
    c = mission_rewards_get_by_index(10);
    gui_element_set_image_index(ui_id_offset_pal(&arena_menu_page_pal, 0x16), c->image_index);
    gui_element_set_color(ui_id_offset_pal(&arena_menu_page_pal, 0x16), c->color);
    gui_text_box_set_options(ui_id_offset_pal(&arena_menu_page_pal, 0x30), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset_pal(&arena_menu_page_pal, 0x30), 1);
    gui_text_box_set_scroll_pal(ui_id_offset_pal(&arena_menu_page_pal, 0x30), 0xB4, 10, 0.00031f);
    arena_menu_show_totals();
    gui_element_set_visible(ui_id_offset_pal(&arena_menu_page_pal, 0x30), 0);
    gui_element_set_visible(ui_id_offset_pal(&arena_menu_page_pal, 0x28), 0);
    gui_element_set_visible(ui_id_offset_pal(&arena_menu_page_pal, 0x20), 0);
    p->first_image_handle = asset_cache_request_pal(D_001CDB38 + 8, -1);
    gui_element_set_image_index(ui_id_offset_pal(&arena_menu_page_pal, 0xC), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&arena_menu_page_pal, 0xC), p->first_image_handle);
    p->second_image_handle = asset_cache_request_pal(D_001CDB38, -1);
    gui_element_set_image_index(ui_id_offset_pal(&arena_menu_page_pal, 0xD), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&arena_menu_page_pal, 0xD), p->second_image_handle);
    gui_element_set_text(ui_id_offset_pal(&arena_menu_page_pal, 0x34), text_get(0x350F));
    gui_element_set_text(ui_id_offset_pal(&arena_menu_page_pal, 0x35), text_get(0x350E));
}
