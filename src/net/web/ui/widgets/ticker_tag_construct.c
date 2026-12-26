/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void ui_widget_init(void *);
extern void ticker_tag_set_defaults(u8 *p);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_float_attribute(s32 arg0, void *arg1, void *arg2);
extern s32 ui_read_mode_attribute(s32 arg0, void *arg1, void *arg2);
extern s32 ui_read_color_attribute(s32 arg0, void *arg1, void *arg2);
extern s32 ui_read_string_attribute(s32 a, void *b, void *out);
extern void ticker_tag_read_type(u8 *, s32, u8 *);
extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_value(void *arg0);
extern s32 xml_node_has_children(void *arg0);
extern void html_decode_in_place(void *);
extern u8 ticker_tag_vtable[];
extern u8 str_font_size_11[];
extern u8 str_display_length_6[];
extern u8 str_align_7[];
extern u8 str_highlight_color_6[];
extern u8 str_text_color_10[];
extern u8 str_class_15[];

/* Initializes a record: reads its tables and settings, then the optional name entry. */
void ticker_tag_construct(u8 *arg0) {
    s32 v;

    ui_widget_init(arg0);
    *(u32 *)(arg0 + 0xB0) = (u32)ticker_tag_vtable;
    ticker_tag_set_defaults(arg0);
    ui_read_int_attribute(*(s32 *)arg0, (s32)str_font_size_11, (s32 *)(arg0 + 0xB4));
    ui_read_float_attribute(*(s32 *)arg0, str_display_length_6, arg0 + 0xBC);
    ui_read_mode_attribute(*(s32 *)arg0, str_align_7, arg0 + 0xB8);
    *(s32 *)(arg0 + 0x30) = -0x100;
    *(s32 *)(arg0 + 0x2C) = -1;
    ui_read_color_attribute(*(s32 *)arg0, str_highlight_color_6, arg0 + 0x30);
    ui_read_color_attribute(*(s32 *)arg0, str_text_color_10, arg0 + 0x2C);
    ui_read_string_attribute(*(s32 *)arg0, str_class_15, arg0 + 0xA0);
    ticker_tag_read_type(arg0, *(s32 *)arg0, arg0 + 0xC4);
    if (xml_node_has_children((void *)*(s32 *)arg0) != 0) {
        v = xml_node_value((void *)xml_node_first_child((void *)*(s32 *)arg0));
        *(s32 *)(arg0 + 0xC0) = v;
        if (v != 0) {
            html_decode_in_place((void *)v);
        }
    }
}
