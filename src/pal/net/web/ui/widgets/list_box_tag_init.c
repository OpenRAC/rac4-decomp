/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct ListBoxTag ListBoxTag;
struct ListBoxTag {
    s32 element;
    char pad4[0x28];
    u32 line_color;
    s32 fill_color;
    char pad34[0x6C];
    s32 style_class;
    char padA4[0xC];
    void *vtable;
    s32 font_size;
    s32 alignment;
    f32 display_length;
    char padC0[0x190];
    s32 max_items;
    s32 max_visible_items;
    char pad258[0xC];
    s32 populated;
    u32 highlight_color;
    u32 default_color;
    f32 line_spacing;
    f32 button_height;
    char pad278[4];
    void *f27C;
};

extern void ui_widget_init(void *);
extern void ui_list_init_defaults(ListBoxTag *a0);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_float_attribute(void *arg0, const u8 *arg1, f32 *arg2);
extern s32 ui_read_mode_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_color_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_string_attribute(s32 a, void *b, void *out);
extern void assert_fail(char *arg0, s32 arg1);
extern void ui_list_parse_items(ListBoxTag *arg0);
extern s32 web_get_manager(void);
extern void web_manager_dispatch_event(void *arg0, s32 arg1, s32 arg2);
extern s32 timer_alloc(s32 arg0);
extern void *timer_construct(void *arg0, s32 arg1);
extern void timer_start(void *arg0);
extern void *list_box_tag_vtable[];
extern u8 str_font_size_10[];
extern u8 str_display_length_5[];
extern u8 str_align_6[];
extern u8 str_fill_color_8[];
extern u8 str_line_color_9[];
extern u8 str_default_color[];
extern u8 str_highlight_color_5[];
extern u8 str_max_items[];
extern char str_list_box_tag_cpp[];
extern u8 str_max_visible_items[];
extern u8 str_populated[];
extern u8 str_class_13[];
extern u8 str_line_spacing_2[];
extern u8 str_button_height[];

/* Runs the base init, sets the vtable and defaults, reads attributes from element a0->f0, then builds a new object stored at a0->f27C. */
void list_box_tag_init(ListBoxTag *a0) {
    void *list;

    ui_widget_init(a0);
    a0->vtable = list_box_tag_vtable;
    ui_list_init_defaults(a0);
    ui_read_int_attribute(a0->element, (s32)str_font_size_10, &a0->font_size);
    ui_read_float_attribute((void *)a0->element, str_display_length_5, &a0->display_length);
    ui_read_mode_attribute(a0->element, (s32)str_align_6, &a0->alignment);
    ui_read_color_attribute(a0->element, (s32)str_fill_color_8, &a0->fill_color);
    ui_read_color_attribute(a0->element, (s32)str_line_color_9, (s32 *)&a0->line_color);
    ui_read_color_attribute(a0->element, (s32)str_default_color, (s32 *)&a0->default_color);
    ui_read_color_attribute(a0->element, (s32)str_highlight_color_5, (s32 *)&a0->highlight_color);
    ui_read_int_attribute(a0->element, (s32)str_max_items, &a0->max_items);
    if (a0->max_items < 0) {
        assert_fail(str_list_box_tag_cpp, 0x50);
    }
    if (a0->max_items > 100) {
        assert_fail(str_list_box_tag_cpp, 0x51);
    }
    ui_read_int_attribute(a0->element, (s32)str_max_visible_items, &a0->max_visible_items);
    if (a0->max_visible_items < 0) {
        assert_fail(str_list_box_tag_cpp, 0x53);
    }
    ui_read_int_attribute(a0->element, (s32)str_populated, &a0->populated);
    ui_read_string_attribute(a0->element, str_class_13, &a0->style_class);
    if (a0->populated != 0) {
        ui_list_parse_items(a0);
    } else {
        web_manager_dispatch_event((void *)web_get_manager(), 0xC, (s32)a0);
    }
    ui_read_float_attribute((void *)a0->element, str_line_spacing_2, &a0->line_spacing);
    ui_read_float_attribute((void *)a0->element, str_button_height, &a0->button_height);
    list = (void *)timer_alloc(0x10);
    timer_construct(list, 0);
    a0->f27C = list;
    timer_start(list);
}
