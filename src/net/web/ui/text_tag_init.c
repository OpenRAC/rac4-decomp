/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_attribute(s32, void *);
extern s32 xml_node_value(void *arg0);
extern s32 xml_node_has_children(void *arg0);
extern void *web_copy_string(void *, const void *, s32);
extern void text_tag_set_defaults(u8 *p);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_float_attribute(s32 arg0, void *arg1, void *arg2);
extern s32 ui_read_mode_attribute(s32 arg0, void *arg1, void *arg2);
extern s32 ui_read_color_attribute(s32 arg0, void *arg1, void *arg2);
extern s32 ui_read_enum_attribute(s32 arg0, void *arg1, void *arg2);
extern s32 ui_read_string_attribute(s32 a, void *b, void *out);
extern void ui_widget_init(void *);
extern void html_decode_in_place(void *);
extern void assert_fail(const char *, s32);
extern u8 text_tag_vtable[];
extern u8 str_font_size[];
extern u8 str_display_length[];
extern u8 str_align[];
extern u8 str_highlight_color[];
extern u8 str_text_color[];
extern u8 str_font_color[];
extern u8 str_href[];
extern u8 str_link_option[];
extern u8 str_class[];
extern u8 str_text_tag_cpp[];

/* Constructor of a widget class: builds the base widget, then reads its attributes from the
   markup element (number, scale, mode, colors, link and alignment among them) and the element's
   text. */
void text_tag_init(u8 *widget) {
    s32 link;
    s32 text;
    u8 *field;
    s32 color;

    field = widget + 0xBC;
    ui_widget_init(widget);
    *(u32 *)(widget + 0xB0) = (u32)text_tag_vtable;
    text_tag_set_defaults(widget);
    ui_read_int_attribute(*(s32 *)widget, (s32)str_font_size, (s32 *)(widget + 0xB4));
    ui_read_float_attribute(*(s32 *)widget, str_display_length, widget + 0xC0);
    ui_read_mode_attribute(*(s32 *)widget, str_align, widget + 0xB8);
    *(s32 *)(widget + 0x30) = -0x100;
    *(s32 *)(widget + 0x2C) = -1;
    ui_read_color_attribute(*(s32 *)widget, str_highlight_color, widget + 0x30);
    ui_read_color_attribute(*(s32 *)widget, str_text_color, field);
    if (ui_read_color_attribute(*(s32 *)widget, str_font_color, &color) != 0) {
        *(s32 *)field = color;
    }
    link = xml_node_attribute(*(s32 *)widget, str_href);
    *(s32 *)(widget + 0x144) = link;
    if (link != 0) {
        html_decode_in_place((void *)link);
    }
    *(s32 *)(widget + 0x148) = 0;
    ui_read_enum_attribute(*(s32 *)widget, str_link_option, widget + 0x148);
    link = *(s32 *)(widget + 0x144);
    if (link != 0) {
        *(s32 *)(widget + 0x10) = 1;
    } else {
        *(s32 *)(widget + 0x10) = 0;
    }
    field = widget + 0xC4;
    ui_read_string_attribute(*(s32 *)widget, str_class, widget + 0xA0);
    libc_memset(field, 0, 0x80);
    if (xml_node_has_children((void *)*(s32 *)widget) != 0) {
        text = xml_node_value((void *)xml_node_first_child((void *)*(s32 *)widget));
        if (text == 0) {
            assert_fail((const char *)str_text_tag_cpp, 0x61);
        }
        web_copy_string(field, (const void *)text, 0x80);
    }
    html_decode_in_place(field);
}
