/* cflags: @ee296 -O2 -G0 -falign-loops=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void ui_widget_init(void *);
extern void rectangle_tag_set_defaults(void *);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_float_attribute(s32, void *, void *);
extern s32 ui_read_color_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern s32 rectangle_gradient_attribute_names[];
extern s32 rectangle_tag_vtable[];
extern s32 str_line_thickness[];
extern s32 str_corner_radius[];
extern s32 str_z_value[];
extern s32 str_class_3[];

/* Sets up the record at arg0 (the `rectangle_tag_vtable` pointer and four lookups), then fills up to four entries from `rectangle_gradient_attribute_names`. */
s32 rectangle_tag_init(s32 *arg0) {
    s32 i;

    ui_widget_init(arg0);
    arg0[0xB0 / 4] = (s32)rectangle_tag_vtable;
    rectangle_tag_set_defaults(arg0);
    ui_read_int_attribute(arg0[0], (s32)str_line_thickness, &arg0[0xB8 / 4]);
    ui_read_int_attribute(arg0[0], (s32)str_corner_radius, &arg0[0xBC / 4]);
    ui_read_float_attribute(arg0[0], str_z_value, &arg0[0xB4 / 4]);
    arg0[0xA0 / 4] = xml_node_attribute((void *)arg0[0], (const u8 *)str_class_3);
    for (i = 0; i < 4; i++) {
        if (ui_read_color_attribute(arg0[0], rectangle_gradient_attribute_names[i], &arg0[0xC0 / 4 + i]) == 0) {
            break;
        }
    }
}
