#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct MenuTextItemPrefix {
    s32 id;
    s32 mode;
    s32 transition;
    s32 pending;
    s32 field_10;
    s32 field_14;
    char text[0x34];
    s32 field_4c;
    s32 field_50;
} MenuTextItemPrefix;

typedef struct MenuTextSourcePrefix {
    s32 id;
    s32 field_10;
    s32 field_14;
    char text[0x33];
    u8 pad3f;
} MenuTextSourcePrefix;

typedef struct {
    MenuTextItemPrefix base;
    f32 f54;
    u8 pad58[4];
    u32 row_elements[256];
    u32 f45C[256];
    s32 line_count;
    char lines[256][256];
    u8 pad10860[0x100];
    char f10960[256];
    s32 f10A60;
    u8 pad10A64[4];
    f32 f10A68;
    f32 f10A6C;
    u8 pad10A70[0x400];
    s32 f10E70;
    s32 f10E74;
    u8 f10E78;
    u8 f10E79;
    u8 pad10E7A[0x16];
    s32 f10E90;
    f32 f10E94;
} MenuListItem;

typedef struct {
    MenuTextSourcePrefix base;
    const u32 *row_elements;
    const u32 *f44;
    s32 visible_row_count;
    s32 line_count;
    const char **lines;
    const char *title;
    s32 selected_line;
    s32 first_visible;
    s32 f60;
    f32 f64;
} MenuListSource;

extern char *libc_strncpy(char *destination, const char *source, u32 length);
extern void mp_widget_init(MenuTextItemPrefix *item, const MenuTextSourcePrefix *source);

/* Initialize the menu list item: its strings, its value columns and its selection state. */
void mp_list_box_init(MenuListItem *item, const MenuListSource *source)
{
    s32 i;

    mp_widget_init(&item->base, &source->base);
    item->line_count = source->line_count;
    if (source->f64 > 0.0f) {
        item->base.field_50 = 1;
    }
    item->f54 = source->f64;
    item->f10E94 = 1.0f;
    item->f10A68 = 1.0f;
    item->f10A6C = 1.0f;
    if (item->line_count > 256) {
        item->line_count = 256;
    }
    for (i = 0; i < item->line_count; i++) {
        if (source->lines[i] != NULL) {
            libc_strncpy(item->lines[i], source->lines[i], 256);
            item->lines[i][255] = '\0';
        } else {
            item->lines[i][0] = '\0';
        }
    }
    if (source->title != NULL) {
        libc_strncpy(item->f10960, source->title, 256);
    } else {
        item->f10960[0] = '\0';
    }
    item->f10E70 = source->visible_row_count;
    for (i = 0; i < item->f10E70; i++) {
        if (source->row_elements != NULL) {
            item->row_elements[i] = source->row_elements[i];
        } else {
            item->row_elements[i] = 0;
        }
        if (source->f44 != NULL) {
            item->f45C[i] = source->f44[i];
        } else {
            item->f45C[i] = 0xFFFFFFFFU;
        }
    }
    item->f10A60 = source->selected_line;
    item->f10E74 = source->first_visible;
    item->f10E78 = 0;
    item->f10E79 = 0;
    item->f10E90 = source->f60;
}
