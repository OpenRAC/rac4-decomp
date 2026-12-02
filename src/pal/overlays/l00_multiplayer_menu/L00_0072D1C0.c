#include "common.h"

#include "pal/multiplayer_menu_items.h"

typedef struct {
    PalMenuItemMethods base;
    u8 pad24[0x80 - 0x24];
    void (*setItems)(PalMenuItem *, s32, void *);
    u8 pad84[0x10];
    s32 (*getCount)(PalMenuItem *);
    u8 pad98[0xC];
    void (*setValue)(PalMenuItem *, s32);
    s32 (*getValue)(PalMenuItem *);
} PalMenuListMethods;

typedef struct {
    PalMultiplayerMenu base;
    u8 pad244[0x2670 - 0x244];
    char *labels[64];
    s32 ids[64];
} Menu;

enum {
    LABEL_WIDGET = 6,
    ID_WIDGET = 7,
};

typedef struct {
    u8 p0[0x1C];
    f32 scale;
} LabelStyle;

f32 D_L00_00220FB4 = 0.15f;

extern char D_L00_003C7970[64][16];
extern s32 func_L00_007098C0(void);
extern s32 func_L00_007098D8(s32, s32 *, s32 *, void **, void **);
extern s32 func_L00_0069D9B8(u32);
extern void func_L00_00769F98(char *, const char *, s32, f32, f32, f32);

/* Refresh both menu lists from the current slots and keep the selection. */
void func_L00_0072D1C0(Menu *menu)
{
    void *identifier;
    void *text;
    s32 count;
    s32 index = 0;
    s32 selected;
    char **labels;
    s32 *ids;
    PalMenuItem *widget;
    u8 *slot = (u8 *)menu + sizeof(menu->base) + sizeof(menu->pad244);
    char (*buffer)[16];

    count = func_L00_007098C0();
    buffer = D_L00_003C7970;
    do {
        if (func_L00_007098D8(index, NULL, NULL, &identifier, &text)) {
            f32 scale = 1.0f;
            LabelStyle *style = (LabelStyle *)func_L00_0069D9B8(menu->base.f240 | 0x4E);

            if (style) {
                scale = style->scale;
            }
            ids = menu->ids;
            labels = menu->labels;
            func_L00_00769F98(*buffer, text, 0, scale, D_L00_00220FB4, 1.0f);
            *(char **)slot = *buffer;
            *(s32 *)(slot + sizeof(menu->labels)) = (s32)identifier;
        } else {
            *(s32 *)(slot + sizeof(menu->labels)) = 0;
            ids = menu->ids;
            *(char **)slot = NULL;
            labels = menu->labels;
        }
        ++index;
        slot += sizeof(*menu->labels);
        ++buffer;
    } while (index < 64);

    widget = menu->base.fB0[ID_WIDGET];
    if (count == ((PalMenuListMethods *)widget->f58)->getCount(widget)) {
        widget = menu->base.fB0[ID_WIDGET];
        selected = ((PalMenuListMethods *)widget->f58)->getValue(widget);
    } else {
        selected = count;
    }
    widget = menu->base.fB0[ID_WIDGET];
    ((PalMenuListMethods *)widget->f58)->setItems(widget, count, ids);
    widget = menu->base.fB0[ID_WIDGET];
    ((PalMenuListMethods *)widget->f58)->setValue(widget, selected);
    widget = menu->base.fB0[LABEL_WIDGET];
    ((PalMenuListMethods *)widget->f58)->setItems(widget, count, labels);
    widget = menu->base.fB0[LABEL_WIDGET];
    ((PalMenuListMethods *)widget->f58)->setValue(widget, selected);
}
