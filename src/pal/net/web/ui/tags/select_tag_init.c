/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_registration.h"
#include "network_diagnostic.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct SelectTag SelectTag;
struct SelectTag {
    s32 element;
    char _p4[0xC];
    s32 selectable;
    char _p14[0x18];
    s32 line_color;
    s32 fill_color;
    char _p34[0x6C];
    s32 style_class;
    char _pA4[0xC];
    void *vtable;
    s32 font_size;
    s32 alignment;
    f32 display_length;
    char _pC0[0x14];
    s32 group_selection;
    s32 text_color;
    s32 highlight_text_color;
    s32 highlight_line_color;
    s32 highlight_fill_color;
    s32 submit_as_encrypted;
    s32 required_for_post;
    NetworkRegistry *registry;
};

void ui_widget_init(void *, s32, s32);
struct NetworkDefaults73;
void select_tag_set_defaults(struct NetworkDefaults73 *);
s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
s32 ui_read_float_attribute(void *arg0, const u8 *arg1, f32 *arg2);
s32 ui_read_mode_attribute(s32 arg0, s32 arg1, s32 *arg2);
s32 ui_read_color_attribute(s32 arg0, s32 arg1, s32 *arg2);
s32 ui_read_bool_attribute(s32 arg0, s32 arg1, s32 *arg2);
s32 ui_read_string_attribute(s32 a, void *b, void *out);
/* The PAL caller forwards its context word in a1. The list builder ignores it. */
/* PAL passes the saved second argument in a1. The list helper uses only a0. */
s32 select_tag_load_items(u8 *, s32);
s32 xml_node_parent(s32 *arg0);
void select_tag_join_form(NetworkRegistrantC8 *, s32 *, void **);
extern s32 select_tag_vtable[];
extern u8 str_font_size_3[];
extern u8 str_display_length_3[];
extern u8 str_align_3[];
extern u8 str_highlight_color_2[];
extern u8 str_font_color_2[];
extern u8 str_text_color_3[];
extern u8 str_highlight_text_color_2[];
extern u8 str_fill_color_3[];
extern u8 str_highlight_fill_color_2[];
extern u8 str_line_color_4[];
extern u8 str_highlight_line_color_2[];
extern u8 str_enable_group_selection[];
extern u8 str_selectable_3[];
extern u8 str_class_5[];
extern u8 str_submit_as_encrypted[];
extern u8 str_required_for_post[];

/* Constructor of the list widget: builds the base widget, reads its colors and options from the
   element, collects its items and registers it. */
void select_tag_init(void *object, s32 element, s32 registry, s32 context) {
    SelectTag *arg0 = object;

    ui_widget_init(arg0, element, context);
    arg0->vtable = select_tag_vtable;
    select_tag_set_defaults((struct NetworkDefaults73 *)arg0);
    ui_read_int_attribute(arg0->element, (s32)str_font_size_3, &arg0->font_size);
    ui_read_float_attribute((void *)arg0->element, str_display_length_3, &arg0->display_length);
    ui_read_mode_attribute(arg0->element, (s32)str_align_3, &arg0->alignment);
    ui_read_color_attribute(arg0->element, (s32)str_highlight_color_2, &arg0->fill_color);
    ui_read_color_attribute(arg0->element, (s32)str_font_color_2, &arg0->line_color);
    ui_read_color_attribute(arg0->element, (s32)str_text_color_3, &arg0->text_color);
    ui_read_color_attribute(arg0->element, (s32)str_highlight_text_color_2, &arg0->highlight_text_color);
    ui_read_color_attribute(arg0->element, (s32)str_fill_color_3, &arg0->fill_color);
    ui_read_color_attribute(arg0->element, (s32)str_highlight_fill_color_2, &arg0->highlight_fill_color);
    ui_read_color_attribute(arg0->element, (s32)str_line_color_4, &arg0->line_color);
    ui_read_color_attribute(arg0->element, (s32)str_highlight_line_color_2, &arg0->highlight_line_color);
    ui_read_bool_attribute(arg0->element, (s32)str_enable_group_selection, &arg0->group_selection);
    if (ui_read_bool_attribute(arg0->element, (s32)str_selectable_3, &arg0->selectable) == 0) {
        arg0->selectable = 1;
    }
    ui_read_string_attribute(arg0->element, str_class_5, &arg0->style_class);
    select_tag_load_items((u8 *)arg0, element);
    if (ui_read_bool_attribute(arg0->element, (s32)str_submit_as_encrypted, &arg0->submit_as_encrypted) == 0) {
        arg0->submit_as_encrypted = 0;
    }
    if (ui_read_bool_attribute(arg0->element, (s32)str_required_for_post, &arg0->required_for_post) == 0) {
        arg0->required_for_post = 0;
    }
    select_tag_join_form((NetworkRegistrantC8 *)arg0, (s32 *)xml_node_parent((s32 *)arg0->element), (void **)registry);
}
