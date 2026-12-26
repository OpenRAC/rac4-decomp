/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct RedirectTag {
    s32 xml_node;
    u8 pad4[0xC];
    s32 f10;
    u8 pad14[0x9C];
    s32 *vtable;
    s32 url;
} RedirectTag;

s32 xml_node_attribute(s32, s32 *);
void ui_widget_init(void);
void redirect_tag_set_defaults(RedirectTag *);
void html_decode_in_place(s32);
extern s32 redirect_tag_vtable[];
extern s32 str_href_8[];

/* Constructs a widget: sets its virtual table and reads an XML attribute into +0xB4,
   URL-decoding it and marking +0x10 when present. */
void redirect_tag_init(RedirectTag *self)
{
    ui_widget_init();
    self->vtable = redirect_tag_vtable;
    redirect_tag_set_defaults(self);
    self->url = xml_node_attribute(self->xml_node, str_href_8);
    if (self->url != 0) {
        self->f10 = 1;
        html_decode_in_place(self->url);
    } else {
        self->f10 = 0;
    }
}
