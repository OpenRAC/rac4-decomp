/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_allocator.h"
#include "network_diagnostic.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Timer {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Timer;

typedef struct ListBox {
    s32 element;
    u8 pad4[0x28];
    s32 line_color;
    s32 fill_color;
    u8 pad34[0x6C];
    s32 style_class;
    u8 padA4[0xC];
    void *vtable;
    u8 padB4[0xC];
    s32 *items;
    s32 max_items;
    s32 max_visible_rows;
    u8 padCC[0xC];
    Timer *timer;
    u8 padDC[0x4];
    s32 *row_ids;
} ListBox;

extern s32 ui_list_box_vtable[];
extern u32 web_ui_next_element_id[];
extern char str_fill_color_9[];
extern char str_line_color_10[];
extern char str_max_items_2[];
extern char ui_list_box_file_name[];
extern char str_max_visible_items_2[];
extern char str_class_14[];

extern void ui_widget_init(void *);
extern void ui_list_box_set_defaults(char *p);
extern s32 ui_read_color_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_string_attribute(s32 a, void *b, void *out);
extern s32 timer_alloc(s32 arg0);
extern Timer *timer_construct(Timer *arg0, s32 arg1);
extern void timer_start(Timer *arg0);

/* Read the list box's colours and item counts from its tag, allocate the
   item arrays and number the visible slots from a running counter. */
void ui_list_box_init(void *object, s32 arg1, s32 arg2)
{
    ListBox *list = object;
    Timer *timer;
    s32 i;
    s32 id;

    ui_widget_init(list);
    list->vtable = ui_list_box_vtable;
    ui_list_box_set_defaults((char *)list);
    ui_read_color_attribute(list->element, (s32)str_fill_color_9, &list->fill_color);
    ui_read_color_attribute(list->element, (s32)str_line_color_10, &list->line_color);
    ui_read_int_attribute(list->element, (s32)str_max_items_2, &list->max_items);
    if (list->max_items <= 0) {
        assert_fail(ui_list_box_file_name, 0x3E);
    }
    list->items = (s32 *)heap_alloc(web_get_heap(), list->max_items * 4, 0, 0x41, ui_list_box_file_name);
    ui_read_int_attribute(list->element, (s32)str_max_visible_items_2, &list->max_visible_rows);
    if (list->max_visible_rows <= 0) {
        assert_fail(ui_list_box_file_name, 0x45);
    }
    list->row_ids = (s32 *)heap_alloc(web_get_heap(), list->max_visible_rows * 4, 0, 0x48, ui_list_box_file_name);
    for (i = 0; i < list->max_visible_rows; i++) {
        id = web_ui_next_element_id[0]++;
        list->row_ids[i] = id;
    }
    ui_read_string_attribute(list->element, str_class_14, &list->style_class);
    timer = (Timer *)timer_alloc(0x10);
    timer_construct(timer, 0);
    list->timer = timer;
    timer_start(timer);
}
