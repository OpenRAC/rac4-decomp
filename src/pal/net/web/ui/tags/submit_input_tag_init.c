/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_diagnostic.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 node;
    char _p4[0x28];
    s32 line_color;
    s32 fill_color;
    char _p34[0x6C];
    s32 style_class;
    char _pA4[0xC];
    void *methods;
    s32 font_size;
    s32 alignment;
    char label[0x80];
    f32 display_length;
    char _p140[0x4];
    s32 text_color;
    s32 highlight_fill_color;
    s32 highlight_line_color;
    s32 highlight_text_color;
    void *registry;
} SubmitInputTag;

extern void ui_widget_init(void *, s32, s32);
extern void submit_input_tag_set_defaults(SubmitInputTag *);
extern s32 ui_read_int_attribute(s32, s32, s32 *);
extern s32 ui_read_float_attribute(void *, const u8 *, f32 *);
extern s32 ui_read_mode_attribute(s32, s32, s32 *);
extern s32 ui_read_color_attribute(s32, s32, s32 *);
extern s32 ui_read_string_attribute(s32, void *, void *);
extern s32 xml_node_attribute(void *, const u8 *);
extern s32 libc_strlen(char *);
extern char *web_copy_string(char *, char *, u32);
extern s32 xml_node_parent(s32 *);
/* The submit wrapper passes both the key and entries on to 01EFFF40. */
extern void submit_input_tag_join_form(SubmitInputTag *, s32, void **);
extern u8 submit_input_tag_vtable[];
extern char str_submit_input_tag_cpp[];
extern char str_font_size_8[];
extern u8 str_display_length_4[];
extern char str_align_4[];
extern char str_fill_color_6[];
extern char str_line_color_7[];
extern char str_text_color_8[];
extern char str_highlight_fill_color_5[];
extern char str_highlight_line_color_5[];
extern char str_highlight_text_color_5[];
extern char str_class_10[];
extern u8 str_value_5[];

/* Builds a submit button from a node: base setup and defaults, its attributes and label, then
   joins its form. */
void submit_input_tag_init(void *object, s32 node, s32 forms, s32 arg3) {
    SubmitInputTag *arg0 = object;
    char *label;

    ui_widget_init(arg0, node, arg3);
    arg0->methods = submit_input_tag_vtable;
    submit_input_tag_set_defaults(arg0);
    if (forms == 0 || node == 0) {
        assert_fail(str_submit_input_tag_cpp, 0x35);
    }
    ui_read_int_attribute(arg0->node, (s32)str_font_size_8, &arg0->font_size);
    ui_read_float_attribute((void *)arg0->node, str_display_length_4, &arg0->display_length);
    ui_read_mode_attribute(arg0->node, (s32)str_align_4, &arg0->alignment);
    ui_read_color_attribute(arg0->node, (s32)str_fill_color_6, &arg0->fill_color);
    ui_read_color_attribute(arg0->node, (s32)str_line_color_7, &arg0->line_color);
    ui_read_color_attribute(arg0->node, (s32)str_text_color_8, &arg0->text_color);
    ui_read_color_attribute(arg0->node, (s32)str_highlight_fill_color_5, &arg0->highlight_fill_color);
    ui_read_color_attribute(arg0->node, (s32)str_highlight_line_color_5, &arg0->highlight_line_color);
    ui_read_color_attribute(arg0->node, (s32)str_highlight_text_color_5, &arg0->highlight_text_color);
    ui_read_string_attribute(arg0->node, str_class_10, &arg0->style_class);
    label = (char *)xml_node_attribute((void *)arg0->node, str_value_5);
    if (label != 0) {
        web_copy_string(arg0->label, label, libc_strlen(label) + 1);
    }
    submit_input_tag_join_form(arg0, xml_node_parent((s32 *)arg0->node), (void **)forms);
}
