#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
} Rec;

typedef struct {
    s32 x0;
    u8 pad4[0x1C];
} Slot;

typedef struct {
    u8 pad0[0x3C];
    Slot e[4];
} Slots;

s32 difficulty_menu_initial_choice = 0;
extern Rec difficulty_menu_screens[];
extern Slots memcard_state_pal;
extern s32 difficulty_menu_gui_pal;
extern s32 D_003D2AD4[];
extern s32 difficulty_menu_row_widgets_pal[5][5];
extern u8 D_001CDB40[];

extern s32 gui_context_current_pal(void);
extern void difficulty_menu_init_gui(void);
extern void ui_window_attach_pal(s32, s32, s32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern void ui_window_set_rect_from_element_pal(s32, s32, s32);
extern void ui_window_show(s32, s32);
extern void ui_box_attach_before(s32, s32, s32, s32, s32);
extern void ui_box_set_corners_pal(s32, s32, s32);
extern void ui_box_show_pal(s32, s32);
extern void difficulty_menu_gray_row(s32);
extern void difficulty_menu_highlight_row(s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 asset_cache_request_pal(const void *, s32);
extern s32 gui_element_set_image_index(s32, u32);
extern s32 gui_image_set_source_pal(s32, s32);
extern s32 gui_element_set_visible(s32, s32);

/* Builds the difficulty screen: clamps the starting row to 0..4, greys out the last row unless a
   save slot qualifies, loads pictures and shows one to five icons per row. */
void difficulty_menu_init(void) {
    s32 idx = gui_context_current_pal();
    Rec *r = &difficulty_menu_screens[idx];
    s32 i, j, k, n, m;
    u8 *icon;
    s32 g;

    if (difficulty_menu_initial_choice >= 5) {
        difficulty_menu_initial_choice = 4;
    }
    if (difficulty_menu_initial_choice < 0) {
        difficulty_menu_initial_choice = 0;
    }
    r->x4 = difficulty_menu_initial_choice;
    r->x0 = 1;
    r->xC = 0;
    for (k = 0; k < 4; k++) {
        if (memcard_state_pal.e[k].x0 > 0) {
            r->xC = 1;
            break;
        }
    }
    if (r->x4 >= 4) {
        r->xC = 1;
    }
    difficulty_menu_init_gui();
    ui_window_attach_pal(idx, 1, difficulty_menu_gui_pal);
    ui_window_set_rect_from_element_pal(idx, 1, ui_id_offset_pal(&difficulty_menu_gui_pal, 4));
    ui_window_show(idx, 1);
    g = difficulty_menu_gui_pal;
    ui_box_attach_before(idx, 3, g, ui_id_offset_pal(&difficulty_menu_gui_pal, 4), 0);
    ui_box_set_corners_pal(idx, 3, 1);
    ui_box_show_pal(idx, 3);
    for (n = 0; n < 5; n++) {
        difficulty_menu_gray_row(n);
    }
    difficulty_menu_highlight_row(r->x4);
    if (r->xC == 0) {
        gui_element_set_color(ui_id_offset_pal(&difficulty_menu_gui_pal, D_003D2AD4[0]), 0x80404040);
        for (m = 0; m < 5; m++) {
            gui_element_set_color(ui_id_offset_pal(&difficulty_menu_gui_pal, difficulty_menu_row_widgets_pal[4][m]), 0x80404040);
        }
    }
    icon = D_001CDB40;
    r->x14 = asset_cache_request_pal(icon, -1);
    gui_element_set_image_index(ui_id_offset_pal(&difficulty_menu_gui_pal, 3), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&difficulty_menu_gui_pal, 3), r->x14);
    r->x18 = asset_cache_request_pal(icon - 8, -1);
    gui_element_set_image_index(ui_id_offset_pal(&difficulty_menu_gui_pal, 2), 1);
    gui_image_set_source_pal(ui_id_offset_pal(&difficulty_menu_gui_pal, 0xE), r->x18);
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (j <= i) {
                gui_element_set_image_index(ui_id_offset_pal(&difficulty_menu_gui_pal, difficulty_menu_row_widgets_pal[i][j]), 0x7546);
            } else {
                gui_element_set_visible(ui_id_offset_pal(&difficulty_menu_gui_pal, difficulty_menu_row_widgets_pal[i][j]), 0);
            }
        }
    }
    r->x8 = 1;
}
