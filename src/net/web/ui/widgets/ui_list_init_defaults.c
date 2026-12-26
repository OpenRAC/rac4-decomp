/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct ListBoxTag ListBoxTag;
typedef struct {
    char pad0[0x58];
    void (*f58)(ListBoxTag *);
} ListBoxTagVtable;

struct ListBoxTag {
    char pad0[0x2C];
    u32 line_color;
    s32 fill_color;
    char pad34[4];
    char tag_name[0x78];
    ListBoxTagVtable *vtable;
    s32 font_size;
    s32 alignment;
    s32 display_length;
    char padC0[0x190];
    s32 max_items;
    s32 max_visible_items;
    char pad258[0x10];
    u32 highlight_color;
    u32 default_color;
    f32 line_spacing;
    f32 button_height;
    s32 scroll_fraction;
    char pad27C[4];
    s32 hidden;
    s32 f284;
};

extern void web_copy_string(char *, char *, s32);
extern char str_list_box_tag[];

/* Sets a list widget's default sizes, colors and counters, then calls its virtual method at
   +0x58. */
void ui_list_init_defaults(ListBoxTag *list)
{
    web_copy_string(list->tag_name, str_list_box_tag, 0x40);
    list->font_size = 0xE;
    list->alignment = 1;
    list->fill_color = -1;
    list->line_color = 0xFF00FF00;
    list->default_color = 0xFF000000;
    list->highlight_color = 0xFFFFFF00;
    list->line_spacing = 20.0f;
    list->button_height = 20.0f;
    list->display_length = 0;
    list->hidden = 0;
    list->f284 = 0;
    list->scroll_fraction = 0;
    list->max_items = 0;
    list->max_visible_items = 0;
    list->vtable->f58(list);
}
