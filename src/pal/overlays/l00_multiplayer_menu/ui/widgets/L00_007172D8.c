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
    u32 f5C[256];
    u32 f45C[256];
    s32 f85C;
    char f860[256][256];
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
    const u32 *f40;
    const u32 *f44;
    s32 f48;
    s32 f4C;
    const char **f50;
    const char *f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    f32 f64;
} MenuListSource;

extern char *libc_strncpy(char *destination, const char *source, u32 length);
extern void mp_widget_init(MenuTextItemPrefix *item, const MenuTextSourcePrefix *source);

/* Initialize the menu list item: its strings, its value columns and its selection state. */
void func_L00_007172D8(MenuListItem *item, const MenuListSource *source)
{
    s32 i;

    mp_widget_init(&item->base, &source->base);
    item->f85C = source->f4C;
    if (source->f64 > 0.0f) {
        item->base.field_50 = 1;
    }
    item->f54 = source->f64;
    item->f10E94 = 1.0f;
    item->f10A68 = 1.0f;
    item->f10A6C = 1.0f;
    if (item->f85C > 256) {
        item->f85C = 256;
    }
    for (i = 0; i < item->f85C; i++) {
        if (source->f50[i] != NULL) {
            libc_strncpy(item->f860[i], source->f50[i], 256);
            item->f860[i][255] = '\0';
        } else {
            item->f860[i][0] = '\0';
        }
    }
    if (source->f54 != NULL) {
        libc_strncpy(item->f10960, source->f54, 256);
    } else {
        item->f10960[0] = '\0';
    }
    item->f10E70 = source->f48;
    for (i = 0; i < item->f10E70; i++) {
        if (source->f40 != NULL) {
            item->f5C[i] = source->f40[i];
        } else {
            item->f5C[i] = 0;
        }
        if (source->f44 != NULL) {
            item->f45C[i] = source->f44[i];
        } else {
            item->f45C[i] = 0xFFFFFFFFU;
        }
    }
    item->f10A60 = source->f58;
    item->f10E74 = source->f5C;
    item->f10E78 = 0;
    item->f10E79 = 0;
    item->f10E90 = source->f60;
}
