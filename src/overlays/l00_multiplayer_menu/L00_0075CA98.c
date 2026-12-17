/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/L00_00761A38.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

#include "pal/multiplayer_menu_items.h"

typedef struct {
    PalMultiplayerMenu base;
    u8 pad244[0x2BC - 0x244];
    void *ids[64];
    char *labels[64];
} Menu;

enum {
    LABEL_WIDGET = 8,
    ID_WIDGET = 9,
};

typedef struct {
    u8 pad00[0x1C];
    f32 f1C;
} Style;

extern char D_L00_003DBF30[64][16];
f32 D_L00_00221658 = 0.15f;
extern s32 func_L00_007098C0(void);
extern s32 func_L00_007098D8(s32, s32 *, s32 *, void **, void **);
extern s32 func_L00_0069D9B8(u32);
extern void func_L00_00764F88(char *, const char *, s32, f32, f32, f32);

/* Refresh both menu lists from the current slots. */
void func_L00_0075CA98(Menu *menu) {
    void *first;
    void *second;
    s32 index;
    s32 count = func_L00_007098C0();
    s32 selected;
    PalMenuItem *widget;

    for (index = 0; index < 64; index++) {
        if (func_L00_007098D8(index, NULL, NULL, &first, &second)) {
            f32 scale = 1.0f;
            Style *style = (Style *)func_L00_0069D9B8(menu->base.f240 | 0x72);

            if (style) {
                scale = style->f1C;
            }
            func_L00_00764F88(D_L00_003DBF30[index], second, 0, scale, D_L00_00221658, 1.0f);
            menu->ids[index] = first;
            menu->labels[index] = D_L00_003DBF30[index];
        } else {
            menu->ids[index] = NULL;
            menu->labels[index] = NULL;
        }
    }

    widget = menu->base.fB0[ID_WIDGET];
    if (count != palMenuListMethods(widget)->getCount(widget)) {
        selected = count;
    } else {
        widget = menu->base.fB0[ID_WIDGET];
        selected = palMenuListMethods(widget)->getValue(widget);
    }
    widget = menu->base.fB0[ID_WIDGET];
    palMenuListMethods(widget)->setItems(widget, count, menu->ids);
    widget = menu->base.fB0[ID_WIDGET];
    palMenuListMethods(widget)->setValue(widget, selected);
    widget = menu->base.fB0[LABEL_WIDGET];
    palMenuListMethods(widget)->setItems(widget, count, menu->labels);
    widget = menu->base.fB0[LABEL_WIDGET];
    palMenuListMethods(widget)->setValue(widget, selected);
}
