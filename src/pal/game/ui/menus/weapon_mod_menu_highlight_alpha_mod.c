#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad00[0x18];
    s32 selected;
    u8 pad1C[0x3C];
    s8 slots[10];
    u8 pad62[0x12];
} State;

typedef struct {
    s32 id;
    s32 frame_element;
} ModSlotWidget;

typedef struct {
    u8 pad00[0x2A];
    s16 name;
} Entry;

extern State weapon_mod_menus[];
extern s32 D_00221988;
extern ModSlotWidget weapon_mod_menu_weapon_mod_icons[];
extern ModSlotWidget weapon_mod_menu_alpha_widgets[];
extern s32 weapon_mod_menu_alpha_count_widgets[];

extern s32 gui_context_current(void);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern void ui_box_set_rect_from_element(s32 param_a, s32 param_b, s32 source, s32 mode);
extern void ui_box_show(s32 kind, s32 index);
extern void ui_box_hide(s32 a, s32 b);
extern s32 gui_element_get_position(s32 handle, f32 *a, f32 *b);
extern s32 gui_element_get_size(s32 handle, f32 *a, f32 *b);
extern void ui_box_set_rect(s32, s32, s32, f32, f32, f32, f32);
extern void *alpha_mod_def_get(s32 arg0);
extern const char *text_get(s32 id);
extern s32 gui_element_set_text(u32, const char *);

// Colours the three captions of the selected entry 0x80D0D0D0, colours every
// slot row whose byte is selected + 1, frames the lowest..highest such row with
// `ui_box_set_rect` (or hides the frame with `ui_box_hide`), then prints the name
// text of entry selected + 1.
void weapon_mod_menu_highlight_alpha_mod(void)
{
    f32 left, top, right, width, height;
    f32 x, w, h;
    s32 i;
    s32 lo = 10;
    s32 hi = -1;
    s32 index = gui_context_current();
    State *p = &weapon_mod_menus[index];
    s32 text;

    gui_element_set_color(ui_id_offset(&D_00221988, weapon_mod_menu_alpha_widgets[p->selected].id), 0x80D0D0D0);
    gui_element_set_color(ui_id_offset(&D_00221988, weapon_mod_menu_alpha_count_widgets[p->selected]), 0x80D0D0D0);
    ui_box_set_rect_from_element(index, 3, ui_id_offset(&D_00221988, weapon_mod_menu_alpha_widgets[p->selected].frame_element), 0);
    ui_box_show(index, 3);
    for (i = 0; i < 10; i++) {
        if (p->slots[i] == p->selected + 1) {
            gui_element_set_color(ui_id_offset(&D_00221988, weapon_mod_menu_weapon_mod_icons[i].id), 0x80D0D0D0);
            if (i < lo) {
                lo = i;
            }
            if (hi < i) {
                hi = i;
            }
        }
    }
    if (lo <= hi) {
        gui_element_get_position(ui_id_offset(&D_00221988, weapon_mod_menu_weapon_mod_icons[lo].id), &left, &top);
        gui_element_get_position(ui_id_offset(&D_00221988, weapon_mod_menu_weapon_mod_icons[hi].id), &right, &top);
        gui_element_get_size(ui_id_offset(&D_00221988, weapon_mod_menu_weapon_mod_icons[lo].id), &width, &height);
        x = (right + left) * 0.5f;
        w = width + (right - left) + 0.01171875f;
        h = height + 0.014423077f;
        left = x;
        height = h;
        width = w;
        ui_box_set_rect(index, 2, 0, x, top, w, h);
        ui_box_show(index, 2);
    } else {
        ui_box_hide(index, 2);
    }
    text = ui_id_offset(&D_00221988, 0x50);
    gui_element_set_text(text, text_get(((Entry *)alpha_mod_def_get(p->selected + 1))->name));
}
