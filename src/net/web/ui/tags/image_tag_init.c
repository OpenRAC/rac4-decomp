/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void ui_widget_init(void *);
extern void image_tag_set_defaults(u8 *p);
extern s32 image_tag_parse_type(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_string_attribute(s32 a, void *b, void *out);
extern void html_decode_in_place(s8 *arg0);
extern char image_tag_vtable[];
extern char str_type[];
extern char image_tag_id_attribute_name[];
extern char str_width_3[];
extern char str_height_3[];
extern char image_tag_x_attribute_name[];
extern char image_tag_y_attribute_name[];
extern char str_href_4[];

typedef struct {
    u8 b[0x80];
} __attribute__((packed)) Blk80;

/* Builds an image tag from a node: base setup and defaults, then reads type, id, width, height,
   x, y and href; a non-empty href makes the image selectable. */
void image_tag_init(u8 *tag, s32 node) {
    s32 id;
    s32 href;

    ui_widget_init(tag);
    *(char **)(tag + 0xB0) = image_tag_vtable;
    image_tag_set_defaults(tag);
    image_tag_parse_type((s32)tag, *(s32 *)tag, (s32)str_type, (s32 *)(tag + 0x13C));
    ui_read_int_attribute(node, (s32)image_tag_id_attribute_name, &id);
    ui_read_int_attribute(node, (s32)str_width_3, (s32 *)(tag + 0x154));
    ui_read_int_attribute(node, (s32)str_height_3, (s32 *)(tag + 0x158));
    ui_read_int_attribute(node, (s32)image_tag_x_attribute_name, (s32 *)(tag + 0x15C));
    ui_read_int_attribute(node, (s32)image_tag_y_attribute_name, (s32 *)(tag + 0x160));
    ui_read_string_attribute(node, str_href_4, &href);
    if (href != 0) {
        *(Blk80 *)(tag + 0xBC) = *(Blk80 *)href;
    } else {
        *(s8 *)(tag + 0xBC) = 0;
    }
    *(s32 *)(tag + 0x4) = id;
    *(s32 *)(tag + 0x140) = id;
    if (*(s8 *)(tag + 0xBC) != 0) {
        *(s32 *)(tag + 0x10) = 1;
        html_decode_in_place((s8 *)(tag + 0xBC));
        return;
    }
    *(s32 *)(tag + 0x10) = 0;
}
