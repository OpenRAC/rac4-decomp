#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    char pad0[0x8];
    char name1[0x10];
    char name2[0x14];
    s32 v2C;
    s32 v30;
    s32 v34;
    char pad38[0x8];
    f32 v40;
    char pad44[0x4];
    char title[0x8];
} State;

extern State hud_counter_states[];
extern s32 D_00221690;
extern void text_format_signed_number(void *, s32, s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_layout_instantiate(s32 *group, s32 type, s32 owner);
extern s32 gui_element_set_shadow(u32 id, s32 enabled);
extern s32 gui_element_set_text(u32, void *);
extern void gui_element_set_color(s32, s32);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_element_set_size(u32 id, f32 a, f32 b);
extern s32 gui_context_current(void);
extern s32 gui_set_page_root(s32 index, s32 handle);

/* Builds the current player's counter layout (gui context slot 5) and fills its texts, icon and
   multiplier readout from the player's record. */
void hud_counter_create(void)
{
    State *counter = &hud_counter_states[gui_context_current()];

    gui_layout_instantiate(&D_00221690, 6, -1);
    gui_set_page_root(5, D_00221690);
    gui_element_set_text(ui_id_offset(&D_00221690, 5), counter->title);
    gui_element_set_alpha(ui_id_offset(&D_00221690, 5), counter->v40);
    gui_element_set_color(ui_id_offset(&D_00221690, 5), 0x8020F0F0);
    gui_element_set_size(ui_id_offset(&D_00221690, 5), 0.9f, 1.19999695f);
    gui_element_set_text(ui_id_offset(&D_00221690, 3), counter->name1);
    text_format_signed_number(counter->name1, counter->v2C, 0);
    gui_element_set_text(ui_id_offset(&D_00221690, 4), counter->name2);
    gui_element_set_alpha(ui_id_offset(&D_00221690, 4), (f32)counter->v34 / 5.0f);
    text_format_signed_number(counter->name2, counter->v30, 1);
    gui_element_set_image_index(ui_id_offset(&D_00221690, 2), 0x7534);
    gui_element_set_shadow(ui_id_offset(&D_00221690, 2), 1);
}
