#include "common.h"
#include "pal/menu_context.h"
#include "ui_object.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 controls_page;

extern void gui_id_base_ensure(s32 *);
extern s32 gui_page_add_element(u32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_group_append_element(s32, s32);
extern s32 gui_page_add_text(s32);
extern s32 gui_element_set_shadow(s32, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_element_set_alignment_by_id(s32, s32, s32);
extern s32 gui_element_set_text(u32, const char *);
extern const char *text_get(s32);
extern void controls_page_add_labels(void);
extern s32 gui_set_page_root(s32, s32);

/* Creates the controls page and places its picture, title and footer elements, then sets their
   texts. */
void controls_page_build(void)
{
    s32 page;

    gui_id_base_ensure(&controls_page);
    gui_group_create(controls_page);

    gui_page_add_element(ui_id_offset(&controls_page, 1));
    gui_element_set_position(ui_id_offset(&controls_page, 1), 0.5f, 0.39f);
    gui_element_set_size(ui_id_offset(&controls_page, 1), 0.9f, 0.48f);
    page = controls_page;
    gui_group_append_element(page, ui_id_offset(&controls_page, 1));

    gui_page_add_text(ui_id_offset(&controls_page, 100));
    gui_element_set_position(ui_id_offset(&controls_page, 100), 0.5f, 0.18f);
    gui_element_set_size(ui_id_offset(&controls_page, 100), 1.2f, 1.2f);
    gui_element_set_shadow(ui_id_offset(&controls_page, 100), 1);
    gui_element_set_color(ui_id_offset(&controls_page, 100), 0x80D0D0D0);
    gui_element_set_alignment_by_id(ui_id_offset(&controls_page, 100), 3, 3);
    gui_element_set_text(ui_id_offset(&controls_page, 100), NULL);
    page = controls_page;
    gui_group_append_element(page, ui_id_offset(&controls_page, 100));

    gui_page_add_text(ui_id_offset(&controls_page, 19));
    gui_element_set_position(ui_id_offset(&controls_page, 19), 0.5f, 0.6f);
    gui_element_set_size(ui_id_offset(&controls_page, 19), 1.0f, 1.0f);
    gui_element_set_shadow(ui_id_offset(&controls_page, 19), 1);
    gui_element_set_color(ui_id_offset(&controls_page, 19), 0x80D0D0D0);
    gui_element_set_alignment_by_id(ui_id_offset(&controls_page, 19), 3, 3);
    gui_element_set_text(ui_id_offset(&controls_page, 19), text_get(0x2F12));
    page = controls_page;
    gui_group_append_element(page, ui_id_offset(&controls_page, 19));

    controls_page_add_labels();
    gui_set_page_root(15, controls_page);
}
