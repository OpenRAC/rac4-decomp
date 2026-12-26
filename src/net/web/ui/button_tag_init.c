/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void ui_widget_init(void *);
extern s32 libc_strcmp(void *, const u8 *);
extern s32 xml_node_first_child(void *arg0);
extern void *xml_node_attribute(s32, void *);
extern s32 xml_node_value(void *arg0);
extern s32 xml_node_has_children(void *arg0);
extern void *web_copy_string(void *, const void *, s32);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_float_attribute(s32, void *, void *);
extern void ui_read_mode_attribute(s32, void *, void *);
extern void ui_read_color_attribute(s32, void *, void *);
extern void ui_read_enum_attribute(s32, void *, void *);
extern s32 ui_read_string_attribute(s32 a,void *b,void *out);
extern void button_tag_set_defaults(void *);
extern void html_decode_in_place(void *);
extern void assert_fail(const char *, s32);
extern u8 button_tag_vtable[];
extern u8 str_font_size_2[];
extern u8 str_display_length_2[];
extern u8 str_align_2[];
extern u8 str_border[];
extern u8 str_false_3[];
extern u8 str_fill_color_2[];
extern u8 str_line_color_2[];
extern u8 str_text_color_2[];
extern u8 str_highlight_fill_color[];
extern u8 str_highlight_line_color[];
extern u8 str_highlight_text_color[];
extern u8 str_class_2[];
extern u8 str_href_2[];
extern u8 str_selectable_2[];
extern u8 str_true_3[];
extern u8 str_default_4[];
extern u8 str_link_option_2[];
extern char str_button_tag_cpp[];

/* Net object setup: stores its tables and flags, then calls the init helpers. */
void button_tag_init(u8 *obj) {
    void *sp0;
    s32 s1;
    void *name;
    void *temp;

    ui_widget_init(obj);
    *(u32 *)(obj + 0xB0) = (u32)button_tag_vtable;
    button_tag_set_defaults(obj);
    ui_read_int_attribute(*(s32 *)obj, (s32)str_font_size_2, (s32 *)(obj + 0xB4));
    ui_read_float_attribute(*(s32 *)obj, str_display_length_2, obj + 0xBC);
    ui_read_mode_attribute(*(s32 *)obj, str_align_2, obj + 0xB8);
    name = xml_node_attribute(*(s32 *)obj, str_border);
    if (name != 0 && libc_strcmp(name, str_false_3) == 0) {
        *(u32 *)(obj + 0xC4) = 0;
    }
    ui_read_color_attribute(*(s32 *)obj, str_fill_color_2, obj + 0x30);
    ui_read_color_attribute(*(s32 *)obj, str_line_color_2, obj + 0x2C);
    ui_read_color_attribute(*(s32 *)obj, str_text_color_2, obj + 0xCC);
    ui_read_color_attribute(*(s32 *)obj, str_highlight_fill_color, obj + 0xD0);
    ui_read_color_attribute(*(s32 *)obj, str_highlight_line_color, obj + 0xD4);
    ui_read_color_attribute(*(s32 *)obj, str_highlight_text_color, obj + 0xD8);
    ui_read_string_attribute(*(s32 *)obj, str_class_2, obj + 0xA0);
    temp = xml_node_attribute(*(s32 *)obj, str_href_2);
    *(void **)(obj + 0xC0) = temp;
    if (temp != 0) {
        *(u32 *)(obj + 0x10) = 1;
        html_decode_in_place((void *)temp);
    } else {
        *(u32 *)(obj + 0x10) = 0;
    }
    sp0 = 0;
    if (ui_read_string_attribute(*(s32 *)obj, str_selectable_2, &sp0) != 0) {
        s1 = 0;
        if (libc_strcmp(sp0, str_true_3) == 0 || libc_strcmp(sp0, str_default_4) == 0) {
            s1 = 1;
        }
        *(s32 *)(obj + 0x10) = s1;
    }
    *(u32 *)(obj + 0xC8) = 0;
    s1 = 0;
    ui_read_enum_attribute(*(s32 *)obj, str_link_option_2, obj + 0xC8);
    if (xml_node_has_children(*(void **)obj) != 0) {
        s1 = xml_node_value(xml_node_first_child(*(void **)obj));
    }
    if (s1 == 0) {
        assert_fail(str_button_tag_cpp, 0x7A);
    }
    obj += 0xDC;
    web_copy_string(obj, s1, 0x80);
    html_decode_in_place(obj);
}
