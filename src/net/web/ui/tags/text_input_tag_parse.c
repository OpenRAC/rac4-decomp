/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(void *, const u8 *);
extern s32 libc_strlen(u8 *);
extern s32 libc_strncmp(char *, char *, s32);
extern s32 xml_node_parent(s32 *arg0);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_bool_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_color_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_string_attribute(s32 a, void *b, void *out);
extern void text_input_tag_set_text(void *arg0, s32 arg1, s32 arg2);
extern void assert_fail(char *arg0, s32 arg1);
extern s32 str_max_length_2[];
extern s32 str_text_input_tag_cpp[];
extern s32 str_fill_color_5[];
extern s32 str_line_color_6[];
extern s32 str_text_color_5[];
extern s32 str_highlight_fill_color_4[];
extern s32 str_highlight_line_color_4[];
extern s32 str_highlight_text_color_4[];
extern s32 str_font_size_5[];
extern s32 str_class_7[];
extern s32 str_value_2[];
extern s32 str_optional[];
extern s32 str_yes[];
extern s32 str_blink_cursor_2[];
extern s32 str_true_5[];
extern s32 str_readonly_2[];
extern s32 str_editable_2[];
extern s32 str_false_5[];
extern s32 str_selectable_4[];
extern s32 str_default_text_entry_2[];
extern s32 str_submit_as_encrypted_3[];
extern s32 str_required_for_post_3[];

/* Reads a text input tag's attributes (length, colors, size, value, flags such as optional,
   readonly and editable) and then joins its form. */
void text_input_tag_parse(s32 *tag, s32 node, s32 forms, s32 context) {
    u8 buf[16];
    s32 sp10 = (s32)buf;
    s32 *p;
    s32 temp_v0_2;
    s32 temp_v0_3;

    p = tag + 182;
    ((void (*)(s32 *, s32, s32, s32))((s32 *)tag[44])[29])(tag, node, forms, context);
    ui_read_int_attribute(tag[0], (s32)str_max_length_2, p);
    if (*p >= 0x201) {
        assert_fail((char *)str_text_input_tag_cpp, 0x5C);
    }
    if (*p <= 0) {
        assert_fail((char *)str_text_input_tag_cpp, 0x60);
        *p = 0;
    }
    ui_read_color_attribute(tag[0], (s32)str_fill_color_5, tag + 12);
    ui_read_color_attribute(tag[0], (s32)str_line_color_6, tag + 11);
    ui_read_color_attribute(tag[0], (s32)str_text_color_5, tag + 319);
    ui_read_color_attribute(tag[0], (s32)str_highlight_fill_color_4, tag + 320);
    ui_read_color_attribute(tag[0], (s32)str_highlight_line_color_4, tag + 321);
    ui_read_color_attribute(tag[0], (s32)str_highlight_text_color_4, tag + 322);
    ui_read_int_attribute(tag[0], (s32)str_font_size_5, tag + 177);
    ui_read_string_attribute(tag[0], str_class_7, tag + 40);
    p = (s32 *)xml_node_attribute((void *)tag[0], (const u8 *)str_value_2);
    if (p != 0) {
        text_input_tag_set_text(tag, (s32)p, libc_strlen((u8 *)p));
    }
    p = str_optional;
    if (xml_node_attribute((void *)tag[0], (const u8 *)p) != 0) {
        ui_read_string_attribute(tag[0], p, &sp10);
        if (libc_strncmp((char *)sp10, (char *)str_yes, 4) == 0) {
            tag[5] = 1;
        }
    }
    temp_v0_2 = xml_node_attribute((void *)tag[0], (const u8 *)str_blink_cursor_2);
    if (temp_v0_2 != 0) {
        if (libc_strcmp((void *)temp_v0_2, (const u8 *)str_true_5) == 0) {
            tag[317] = 1;
        } else {
            tag[317] = 0;
        }
    }
    p = (s32 *)xml_node_attribute((void *)node, (const u8 *)str_readonly_2);
    temp_v0_3 = xml_node_attribute((void *)node, (const u8 *)str_editable_2);
    if (p != 0) {
        if (temp_v0_3 != 0) {
            assert_fail((char *)str_text_input_tag_cpp, 0x9E);
        }
        if (libc_strcmp((void *)p, (const u8 *)str_false_5) == 0) {
            tag[174] = 1;
            tag[4] = 1;
        } else {
            tag[174] = 0;
        }
    } else if (temp_v0_3 != 0) {
        if (libc_strcmp((void *)temp_v0_3, (const u8 *)str_true_5) == 0) {
            tag[174] = 1;
            tag[4] = 1;
        } else {
            tag[174] = 0;
        }
    }
    ui_read_bool_attribute(tag[0], (s32)str_selectable_4, tag + 4);
    p = tag + 323;
    ui_read_bool_attribute(tag[0], (s32)str_default_text_entry_2, tag + 38);
    if (ui_read_bool_attribute(tag[0], (s32)str_submit_as_encrypted_3, p) == 0) {
        *p = 0;
    }
    p = tag + 324;
    if (ui_read_bool_attribute(tag[0], (s32)str_required_for_post_3, p) == 0) {
        *p = 0;
    }
    ((void (*)(void *, s32, s32))((s32 *)tag[44])[30])(tag, xml_node_parent((s32 *)tag[0]), forms);
}
