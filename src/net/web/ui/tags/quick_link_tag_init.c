/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct QuickLinkTag QuickLinkTag;
struct QuickLinkTag {
    s32 element;
    char _p4[0xAC];
    void *vtable;
    char _pB4[0x4];
    s32 href;
    s32 link_option;
};

s32 xml_node_attribute(s32, void *);
void ui_read_enum_attribute(s32, void *, void *);
void ui_widget_init();
void quick_link_tag_set_defaults(void *);
void ui_read_pad_button_attribute(void *, s32, void *, void *);
void html_decode_in_place(s32);
extern s32 quick_link_tag_vtable[];
extern s32 str_button_2[];
extern s32 str_link_option_3[];
extern s32 str_href_3[];

/* Constructor of a widget class: builds the base widget and reads its attributes: an icon or
   name from a fixed table, an alignment and a string. */
void quick_link_tag_init(QuickLinkTag *widget) {
    s32 text;

    ui_widget_init();
    widget->vtable = quick_link_tag_vtable;
    quick_link_tag_set_defaults(widget);
    ui_read_pad_button_attribute(widget, widget->element, str_button_2, (void *)((u8 *)widget + 0xB4));
    widget->link_option = 0;
    ui_read_enum_attribute(widget->element, str_link_option_3, (void *)((u8 *)widget + 0xBC));
    text = xml_node_attribute(widget->element, str_href_3);
    widget->href = text;
    if (text != 0) {
        html_decode_in_place(text);
    }
}
