/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_registration.h"
#include "network_diagnostic.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct CheckboxInputTag CheckboxInputTag;
struct CheckboxInputTag {
    s32 node;
    char _p4[0xC];
    s32 is_selectable;
    char _p14[0x8C];
    s32 style_class;
    char _pA4[0xC];
    void *methods;
    s32 font_size;
    s32 is_checked;
    char label[0x64];
    char submit_value[0x64];
    s32 text_color;
    s32 highlight_color;
    NetworkRegistry *registry;
    s32 submit_as_encrypted;
};

extern void ui_widget_init(void *, s32, s32);
extern void checkbox_input_tag_set_defaults(u8 *arg0);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_color_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern char *libc_strcpy(char *, char *);
extern s32 ui_read_bool_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_string_attribute(s32 a, void *b, void *out);
extern s32 xml_node_has_children(void *arg0);
extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_value(void *arg0);
extern void html_decode_in_place(s8 *arg0);
extern s32 xml_node_parent(s32 *arg0);
extern void checkbox_input_tag_join_form(NetworkRegistrantB8 *, s32 *, void **);
extern u8 checkbox_input_tag_vtable[];
extern char str_font_size_7[];
extern char str_text_color_7[];
extern char str_highlight_color_4[];
extern u8 str_value_4[];
extern char str_checkbox_input_tag_cpp[];
extern u8 str_checked_2[];
extern char str_selectable_6[];
extern char str_class_9[];
extern char str_submit_as_encrypted_5[];

/* Builds a checkbox tag from a node: base setup and defaults, its attributes and label, then
   joins its form. */
void checkbox_input_tag_init(void *object, s32 node, s32 forms, s32 arg3) {
    CheckboxInputTag *arg0 = object;
    char *value;

    ui_widget_init(arg0, node, arg3);
    arg0->methods = checkbox_input_tag_vtable;
    checkbox_input_tag_set_defaults((u8 *)arg0);
    ui_read_int_attribute(arg0->node, (s32)str_font_size_7, &arg0->font_size);
    ui_read_color_attribute(arg0->node, (s32)str_text_color_7, &arg0->text_color);
    ui_read_color_attribute(arg0->node, (s32)str_highlight_color_4, &arg0->highlight_color);
    value = (char *)xml_node_attribute((void *)arg0->node, str_value_4);
    if (value != NULL) {
        libc_strcpy(arg0->submit_value, value);
    } else {
        assert_fail(str_checkbox_input_tag_cpp, 0x48);
    }
    if (xml_node_attribute((void *)arg0->node, str_checked_2) != 0) {
        arg0->is_checked = 1;
    }
    if (ui_read_bool_attribute(arg0->node, (s32)str_selectable_6, &arg0->is_selectable) == 0) {
        arg0->is_selectable = 1;
    }
    ui_read_string_attribute(arg0->node, str_class_9, &arg0->style_class);
    if (xml_node_has_children((void *)arg0->node) != 0) {
        libc_strcpy(arg0->label, (char *)xml_node_value((void *)xml_node_first_child((void *)arg0->node)));
    }
    if (ui_read_bool_attribute(arg0->node, (s32)str_submit_as_encrypted_5, &arg0->submit_as_encrypted) == 0) {
        arg0->submit_as_encrypted = 0;
    }
    if (arg0->label == NULL) {
        assert_fail(str_checkbox_input_tag_cpp, 0x69);
    }
    html_decode_in_place((s8 *)arg0->label);
    checkbox_input_tag_join_form((NetworkRegistrantB8 *)arg0, (s32 *)xml_node_parent((s32 *)arg0->node), (void **)forms);
}
