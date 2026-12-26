/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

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

extern char str_list_box_tag[];
extern void web_copy_string(char *, char *, s32);

/* Copies the default name and resets the display fields, then calls the object's refresh method. */
void func_01F04EC4__pal(ListBoxTag *a0) {
    web_copy_string(a0->tag_name, str_list_box_tag, 0x40);
    a0->font_size = 0xE;
    a0->alignment = 1;
    a0->fill_color = -1;
    a0->line_color = 0xFF00FF00;
    a0->default_color = 0xFF000000;
    a0->highlight_color = 0xFFFFFF00;
    a0->line_spacing = 20.0f;
    a0->button_height = 20.0f;
    a0->display_length = 0;
    a0->hidden = 0;
    a0->f284 = 0;
    a0->scroll_fraction = 0;
    a0->max_items = 0;
    a0->max_visible_items = 0;
    a0->vtable->f58(a0);
}
