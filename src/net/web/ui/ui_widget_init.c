/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 element;
    s32 widget_id;
    s32 focused;
    s32 fC;
    s32 f10;
    s32 f14;
    f32 x;
    f32 y;
    f32 f20;
    f32 width;
    f32 height;
    s32 line_color;
    s32 fill_color;
    s32 name;
    u8 pad38[0x40];
    s32 f78;
    s32 f7C;
    s32 f80;
    s32 focus_links[4];
    s32 info;
    u8 pad98[0x10];
    s32 disabled;
    s32 fAC;
    u8 *vtable;
} UiWidget;

extern u8 ui_widget_base_vtable[];
extern s32 web_ui_next_element_id;
extern char str_svtag_cpp[];
extern u8 str_name[], str_info[], str_selectable[], str_default_3[], str_true_2[], str_never[];
extern u8 str_visible[], str_false_2[], str_line_color[], str_fill_color[], ui_widget_x_attribute_name[], ui_widget_y_attribute_name[];
extern u8 str_width[], ui_widget_width_attribute_name[], str_height[], ui_widget_height_attribute_name[], ui_widget_z_attribute_name[], str_tool_tip[], str_tool_tip_tag_name[];
extern void ui_focus_links_init(s32 *);
extern void ui_widget_reset(UiWidget *);
extern s32 xml_node_attribute(s32, u8 *);
extern void assert_fail(char *, s32);
/* strcmp: it only reads, and the compiler knows that. */
extern s32 libc_strcmp(s32, u8 *) __attribute__((pure));
extern void ui_widget_set_visible(UiWidget *, s32);
extern s32 ui_read_color_attribute(s32, u8 *, s32 *);
extern s32 ui_read_float_attribute(s32, u8 *, f32 *);
extern s32 ui_read_string_attribute(s32, u8 *, s32 *);
extern u8 *web_get_manager(void);
extern void ui_read_focus_links(UiWidget *, s32 *, s32);
extern void ui_widget_set_context(UiWidget *, s32);

/* Sets up the base part of a widget: its defaults, then the settings read by name from its
   markup element, each checked. */
void ui_widget_init(UiWidget *self, s32 table, s32 record) {
    s32 name, id;
    f32 *value;
    s32 *first, *second;

    self->vtable = ui_widget_base_vtable;
    ui_focus_links_init(self->focus_links);
    ui_widget_reset(self);
    self->element = table;
    self->name = xml_node_attribute(table, str_name);
    if (self->name == 0) {
        assert_fail(str_svtag_cpp, 0x55);
    }
    self->info = xml_node_attribute(table, str_info);
    id = web_ui_next_element_id++;
    self->widget_id = id;
    self->focused = 0;
    self->f10 = 0;
    name = xml_node_attribute(table, str_selectable);
    if (name != 0) {
        if (libc_strcmp(name, str_default_3) == 0) {
            self->focused = 1;
            self->f10 = 1;
        } else if (libc_strcmp(name, str_true_2) == 0) {
            self->f10 = 1;
        } else if (libc_strcmp(name, str_never) == 0) {
            self->f10 = 0;
            self->disabled = 1;
        } else {
            self->f10 = 0;
        }
    }
    name = xml_node_attribute(table, str_visible);
    if (name != 0) {
        if (libc_strcmp(name, str_false_2) == 0) {
            ui_widget_set_visible(self, 0);
        } else if (libc_strcmp(name, str_true_2) == 0) {
            ui_widget_set_visible(self, 1);
        } else {
            assert_fail(str_svtag_cpp, 0x88);
        }
    }
    ui_read_color_attribute(table, str_line_color, &self->line_color);
    ui_read_color_attribute(table, str_fill_color, &self->fill_color);
    ui_read_float_attribute(table, ui_widget_x_attribute_name, &self->x);
    ui_read_float_attribute(table, ui_widget_y_attribute_name, &self->y);
    value = &self->width;
    if (ui_read_float_attribute(table, str_width, value) == 0) {
        ui_read_float_attribute(table, ui_widget_width_attribute_name, value);
    }
    value = &self->height;
    if (ui_read_float_attribute(table, str_height, value) == 0) {
        ui_read_float_attribute(table, ui_widget_height_attribute_name, value);
    }
    value = &self->f20;
    ui_read_float_attribute(table, ui_widget_z_attribute_name, value);
    if (!(*value >= 0.0f && *value < 100000.0f)) {
        assert_fail(str_svtag_cpp, 0x9A);
    }
    if (*(s32 *)(*(u8 **)(web_get_manager() + 0xA8) + 0x3A30) != 0) {
        self->f20 = self->f20 + 200000.0f;
    } else {
        self->f20 = self->f20 + 100000.0f;
    }
    ui_read_focus_links(self, self->focus_links, self->element);
    first = &self->f78;
    ui_read_string_attribute(table, str_tool_tip, first);
    second = &self->f7C;
    if (ui_read_string_attribute(table, str_tool_tip_tag_name, second) != 0 && (*first == 0 || *second == 0)) {
        assert_fail(str_svtag_cpp, 0xB0);
    }
    ui_widget_set_context(self, record);
}
