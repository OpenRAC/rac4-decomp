/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strlen(u8 *);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern void *web_copy_string(void *, const void *, s32);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_string_attribute(s32 a, void *b, void *out);
extern void ui_widget_init(void *);
extern void static_image_tag_set_defaults(u8 *p);
extern void html_decode_in_place(s8 *arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern u8 static_image_tag_vtable[];
extern u8 str_index[];
extern u8 str_width_4[];
extern u8 str_height_4[];
extern u8 static_image_x_attribute_name[];
extern u8 static_image_y_attribute_name[];
extern u8 str_href_5[];
extern u8 str_image_name[];
extern char str_static_image_tag_cpp[];

typedef struct { u8 b[0x80]; } HrefBuffer;
typedef struct {
    s32 node;
    u8 pad4[0xC];
    s32 is_selectable;
    u8 pad14[0x9C];
    u8 *methods;
    HrefBuffer blk;
    u8 pad134[0x28];
    s32 image_width;
    s32 image_height;
    s32 image_x;
    s32 image_y;
    s32 image_index;
} StaticImageTag;

/* Builds a static image tag from a node: reads index, width, height, x, y, href and imageName; a
   non-empty href makes it selectable. */
void static_image_tag_init(StaticImageTag *tag, s32 node)
{
    s32 index;
    HrefBuffer *href;
    s32 image_name;

    ui_widget_init(tag);
    tag->methods = static_image_tag_vtable;
    static_image_tag_set_defaults((u8 *)tag);
    ui_read_int_attribute(node, (s32)str_index, &index);
    ui_read_int_attribute(node, (s32)str_width_4, &tag->image_width);
    ui_read_int_attribute(node, (s32)str_height_4, &tag->image_height);
    ui_read_int_attribute(node, (s32)static_image_x_attribute_name, &tag->image_x);
    ui_read_int_attribute(node, (s32)static_image_y_attribute_name, &tag->image_y);
    ui_read_string_attribute(node, str_href_5, &href);
    image_name = xml_node_attribute((void *)tag->node, str_image_name);
    if (image_name == 0) {
        assert_fail(str_static_image_tag_cpp, 0x3D);
    }
    web_copy_string((u8 *)tag + 0x134, (void *)image_name, 0x20);
    tag->blk = *href;
    if (libc_strlen((u8 *)tag + 0x134) == 0) {
        assert_fail(str_static_image_tag_cpp, 0x41);
    }
    tag->image_index = index;
    if (&tag->blk != 0 && libc_strlen((u8 *)&tag->blk) != 0) {
        tag->is_selectable = 1;
        html_decode_in_place((s8 *)&tag->blk);
        return;
    }
    tag->is_selectable = 0;
}
