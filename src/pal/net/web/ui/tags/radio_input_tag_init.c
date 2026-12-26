/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct RadioInputTag {
    void *node;
    u8 _p4[0xC];
    s32 is_selectable;
    u8 _p14[0x8C];
    s32 style_class;
    u8 _pA4[0xC];
    u8 *methods;
    s32 font_size;
    s32 is_checked;
    char label[0x64];
    char submit_value[0x64];
    s32 text_color;
    s32 highlight_color;
    s32 form;
    s32 f190;
    s32 f194;
} RadioInputTag;

extern void ui_widget_init(void *, s32, s32);
extern void radio_input_tag_set_defaults(u8 *);
extern s32 ui_read_int_attribute(s32, s32, s32 *);
extern s32 ui_read_color_attribute(s32, s32, s32 *);
extern s32 ui_read_string_attribute(s32, void *, void *);
extern s32 xml_node_attribute(void *, const u8 *);
extern char *libc_strcpy(char *, char *);
extern void assert_fail(char *, s32);
extern s32 ui_read_bool_attribute(s32, s32, s32 *);
extern s32 xml_node_has_children(void *);
extern s32 xml_node_first_child(void *);
extern s32 xml_node_value(void *);
extern void html_decode_in_place(s8 *);
extern s32 xml_node_parent(s32 *);
extern void radio_input_tag_join_form();
extern u8 radio_input_tag_vtable[];
extern u8 str_font_size_6[];
extern u8 str_text_color_6[];
extern u8 str_highlight_color_3[];
extern u8 str_class_8[];
extern u8 str_value_3[];
extern char str_radio_input_tag_cpp[];
extern u8 str_checked[];
extern u8 str_selectable_5[];
extern u8 str_submit_as_encrypted_4[];
extern u8 str_required_for_post_4[];

/* Builds a radio input tag from a node: base setup and defaults, its attributes and label, then
   joins its form. */
void radio_input_tag_init(RadioInputTag *tag, s32 node, s32 forms, s32 arg3) {
    s32 value;
    s32 *p;

    ui_widget_init(tag, node, arg3);
    tag->methods = radio_input_tag_vtable;
    radio_input_tag_set_defaults((u8 *)tag);
    ui_read_int_attribute((s32)tag->node, (s32)str_font_size_6, &tag->font_size);
    ui_read_color_attribute((s32)tag->node, (s32)str_text_color_6, &tag->text_color);
    ui_read_color_attribute((s32)tag->node, (s32)str_highlight_color_3, &tag->highlight_color);
    ui_read_string_attribute((s32)tag->node, str_class_8, &tag->style_class);
    value = xml_node_attribute(tag->node, str_value_3);
    if (value != 0) {
        libc_strcpy(tag->submit_value, (char *)value);
    } else {
        assert_fail(str_radio_input_tag_cpp, 0x45);
    }
    if (xml_node_attribute(tag->node, str_checked) != 0) {
        tag->is_checked = 1;
    }
    p = &tag->is_selectable;
    if (ui_read_bool_attribute((s32)tag->node, (s32)str_selectable_5, p) == 0) {
        *p = 1;
    }
    if (xml_node_has_children(tag->node) != 0) {
        libc_strcpy(tag->label, (char *)xml_node_value((void *)xml_node_first_child(tag->node)));
    }
    if (tag->label == 0) {
        assert_fail(str_radio_input_tag_cpp, 0x5A);
    }
    html_decode_in_place((s8 *)tag->label);
    p = &tag->f190;
    if (ui_read_bool_attribute((s32)tag->node, (s32)str_submit_as_encrypted_4, p) == 0) {
        *p = 0;
    }
    p = &tag->f194;
    if (ui_read_bool_attribute((s32)tag->node, (s32)str_required_for_post_4, p) == 0) {
        *p = 0;
    }
    radio_input_tag_join_form(tag, xml_node_parent(tag->node), forms);
}
