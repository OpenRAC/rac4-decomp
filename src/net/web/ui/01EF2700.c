/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memset(void *, s32, s32);
extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_attribute(s32, void *);
extern s32 xml_node_value(void *arg0);
extern s32 xml_node_has_children(void *arg0);
extern void *web_copy_string(void *, const void *, s32);
extern void func_01EF262C(u8 *p);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_float_attribute(s32 arg0, void *arg1, void *arg2);
extern s32 func_01EF31D0(s32 arg0, void *arg1, void *arg2);
extern s32 func_01EF328C(s32 arg0, void *arg1, void *arg2);
extern s32 func_01EF3318(s32 arg0, void *arg1, void *arg2);
extern s32 func_01EF339C(s32 a, void *b, void *out);
extern void func_01EF382C(void *);
extern void func_01F06988(void *);
extern void assert_fail(const char *, s32);
extern u8 D_0016FE98[];
extern u8 D_0019C5F8[];
extern u8 D_0019C608[];
extern u8 D_0019C618[];
extern u8 D_0019C620[];
extern u8 D_0019C630[];
extern u8 D_0019C640[];
extern u8 D_0019C650[];
extern u8 D_0019C658[];
extern u8 D_0019C668[];
extern u8 D_0019C670[];

/* Constructor of a widget class: builds the base widget, then reads its attributes from the
   markup element (number, scale, mode, colors, link and alignment among them) and the element's
   text. */
void func_01EF2700(u8 *widget) {
    s32 link;
    s32 text;
    u8 *field;
    s32 color;

    field = widget + 0xBC;
    func_01EF382C(widget);
    *(u32 *)(widget + 0xB0) = (u32)D_0016FE98;
    func_01EF262C(widget);
    ui_read_int_attribute(*(s32 *)widget, (s32)D_0019C5F8, (s32 *)(widget + 0xB4));
    ui_read_float_attribute(*(s32 *)widget, D_0019C608, widget + 0xC0);
    func_01EF31D0(*(s32 *)widget, D_0019C618, widget + 0xB8);
    *(s32 *)(widget + 0x30) = -0x100;
    *(s32 *)(widget + 0x2C) = -1;
    func_01EF328C(*(s32 *)widget, D_0019C620, widget + 0x30);
    func_01EF328C(*(s32 *)widget, D_0019C630, field);
    if (func_01EF328C(*(s32 *)widget, D_0019C640, &color) != 0) {
        *(s32 *)field = color;
    }
    link = xml_node_attribute(*(s32 *)widget, D_0019C650);
    *(s32 *)(widget + 0x144) = link;
    if (link != 0) {
        func_01F06988((void *)link);
    }
    *(s32 *)(widget + 0x148) = 0;
    func_01EF3318(*(s32 *)widget, D_0019C658, widget + 0x148);
    link = *(s32 *)(widget + 0x144);
    if (link != 0) {
        *(s32 *)(widget + 0x10) = 1;
    } else {
        *(s32 *)(widget + 0x10) = 0;
    }
    field = widget + 0xC4;
    func_01EF339C(*(s32 *)widget, D_0019C668, widget + 0xA0);
    libc_memset(field, 0, 0x80);
    if (xml_node_has_children((void *)*(s32 *)widget) != 0) {
        text = xml_node_value((void *)xml_node_first_child((void *)*(s32 *)widget));
        if (text == 0) {
            assert_fail((const char *)D_0019C670, 0x61);
        }
        web_copy_string(field, (const void *)text, 0x80);
    }
    func_01F06988(field);
}
