#include "common.h"
#include "pal/menu_context.h"
#include "ui_object.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 controls_page;

extern void func_00501600(s32 *);
extern s32 func_00430E80(u32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_group_append_element(s32, s32);
extern s32 func_004A09E8(s32);
extern s32 gui_element_set_shadow(s32, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 func_00504E68(s32, s32, s32);
extern s32 gui_element_set_text(u32, const char *);
extern const char *text_get(s32);
extern void func_004B95A8(void);
extern s32 func_00505B70(s32, s32);

/* Creates the controls page and places its picture, title and footer elements, then sets their
   texts. */
void func_004B96A8(void)
{
    s32 page;

    func_00501600(&controls_page);
    func_00506B70(controls_page);

    func_00430E80(ui_id_offset(&controls_page, 1));
    gui_element_set_position(ui_id_offset(&controls_page, 1), 0.5f, 0.39f);
    gui_element_set_size(ui_id_offset(&controls_page, 1), 0.9f, 0.48f);
    page = controls_page;
    gui_group_append_element(page, ui_id_offset(&controls_page, 1));

    func_004A09E8(ui_id_offset(&controls_page, 100));
    gui_element_set_position(ui_id_offset(&controls_page, 100), 0.5f, 0.18f);
    gui_element_set_size(ui_id_offset(&controls_page, 100), 1.2f, 1.2f);
    gui_element_set_shadow(ui_id_offset(&controls_page, 100), 1);
    gui_element_set_color(ui_id_offset(&controls_page, 100), 0x80D0D0D0);
    func_00504E68(ui_id_offset(&controls_page, 100), 3, 3);
    gui_element_set_text(ui_id_offset(&controls_page, 100), NULL);
    page = controls_page;
    gui_group_append_element(page, ui_id_offset(&controls_page, 100));

    func_004A09E8(ui_id_offset(&controls_page, 19));
    gui_element_set_position(ui_id_offset(&controls_page, 19), 0.5f, 0.6f);
    gui_element_set_size(ui_id_offset(&controls_page, 19), 1.0f, 1.0f);
    gui_element_set_shadow(ui_id_offset(&controls_page, 19), 1);
    gui_element_set_color(ui_id_offset(&controls_page, 19), 0x80D0D0D0);
    func_00504E68(ui_id_offset(&controls_page, 19), 3, 3);
    gui_element_set_text(ui_id_offset(&controls_page, 19), text_get(0x2F12));
    page = controls_page;
    gui_group_append_element(page, ui_id_offset(&controls_page, 19));

    func_004B95A8();
    func_00505B70(15, controls_page);
}
