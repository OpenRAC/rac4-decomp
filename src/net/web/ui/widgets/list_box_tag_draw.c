/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_diagnostic.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Draw Draw;
typedef struct ListBoxTag ListBoxTag;

typedef struct {
    u8 pad0[0x1C];
    void (*text)(Draw *, s32, f32, f32, f32, f32, f32, u32, u32, u32, s32, char *, s32, s32, s32, s32, s32);
    u8 pad20[0x2C];
    void (*list)(Draw *, s32, f32, f32, f32, f32, f32, s32, s32, f32, f32, s32, s32);
} DrawOps;

struct Draw {
    DrawOps *ops;
};

typedef struct {
    u8 pad0[0x20];
    s32 (*enabled)(ListBoxTag *);
    u8 pad24[0x3C];
    s32 (*index)(ListBoxTag *);
    u8 pad64[0xC];
    s32 (*total)(ListBoxTag *);
} MenuOps;

typedef struct {
    char *text;
    u8 pad4[8];
    s32 fC;
    u8 pad10[8];
    s32 f18;
} Entry;

struct ListBoxTag {
    s32 ready;
    s32 id;
    u8 pad8[0x10];
    f32 x, y, z, width, height;
    s32 line_color, fill_color;
    u8 pad34[0x4C];
    Draw **services;
    u8 pad84[0x1C];
    s32 style_class;
    u8 padA4[0xC];
    MenuOps *ops;
    s32 font_size, alignment;
    f32 display_length;
    Entry *entries[100];
    u8 pad250[4];
    s32 visible, count;
    u8 pad25C[4];
    s32 first;
    s32 shown;
    u32 selectedColor, color;
    f32 spacing, scale, position;
    u8 pad27C[4];
    s32 hidden;
};

extern char str_list_box_tag_cpp[];
extern s32 libc_strlen(char *);
extern s32 web_text_truncate_to_width(Draw *, char *, s32, f32);
extern f32 ui_list_get_scroll_fraction(ListBoxTag *);

/* Draw the list and the entries that are in view, the selected one in its own colour. */
void list_box_tag_draw(ListBoxTag *menu)
{
    Draw *draw;
    s32 selected, rows, i;
    s32 active, length;
    f32 y, x, scale;
    u32 color;

    if (menu->shown == 0) {
        return;
    }
    if (menu->hidden != 0) {
        return;
    }
    draw = *menu->services;
    if (draw == 0) {
        assert_fail(str_list_box_tag_cpp, 0x111);
    }
    if (menu->ready == 0) {
        assert_fail(str_list_box_tag_cpp, 0x112);
    }
    selected = menu->ops->index(menu);
    rows = menu->count;
    if (menu->visible < rows) {
        rows = menu->visible;
    }
    menu->position = ui_list_get_scroll_fraction(menu);
    draw->ops->list(draw, menu->id, menu->x, menu->y, menu->z, menu->width, menu->height, menu->line_color, menu->fill_color,
                    menu->position, (f32)rows / (f32)menu->ops->total(menu), menu->ops->enabled(menu), menu->style_class);
    y = menu->y;
    for (i = menu->first; i < menu->first + rows; i++) {
        libc_strlen(menu->entries[i]->text);
        x = menu->x + 10.0f;
        if (i == selected) {
            color = menu->selectedColor;
        } else {
            color = menu->color;
        }
        if (menu->display_length > 0.0f) {
            web_text_truncate_to_width(draw, menu->entries[i]->text, menu->font_size, menu->display_length);
        }
        active = i == selected;
        scale = menu->scale;
        length = libc_strlen(menu->entries[i]->text);
        draw->ops->text(draw, menu->entries[i]->f18, x, y, 100000.0f, menu->width, scale, 0xFF000000, 0xFF0000FF,
                        color, active, menu->entries[i]->text, length, menu->font_size,
                        menu->alignment, menu->entries[i]->fC, 0);
        y = menu->y + menu->spacing * (f32)(i - menu->first + 1);
    }
}
