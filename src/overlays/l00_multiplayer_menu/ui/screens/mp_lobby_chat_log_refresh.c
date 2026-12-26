/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/ui/screens/mp_lobby_chat_log_refresh.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

#include "pal/multiplayer_menu_items.h"
#include "names/level_00.h"
#include "names/levels.h"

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
    f32 scale;
} LabelStyle;

extern char mp_lobby_chat_log_texts[64][16];
f32 D_L00_00221658 = 0.15f;
extern s32 mp_chat_log_count(void);
extern s32 mp_chat_log_get(s32, s32 *, s32 *, void **, void **);
extern s32 gui_element_find_level(u32);
extern void text_copy_truncated(char *, const char *, s32, f32, f32, f32);

/* Refresh both menu lists from the current slots. */
void mp_lobby_chat_log_refresh(Menu *menu) {
    void *first;
    void *second;
    s32 index;
    s32 count = mp_chat_log_count();
    s32 selected;
    PalMenuItem *widget;

    for (index = 0; index < 64; index++) {
        if (mp_chat_log_get(index, NULL, NULL, &first, &second)) {
            f32 scale = 1.0f;
            LabelStyle *style = (LabelStyle *)gui_element_find_level(menu->base.f240 | 0x72);

            if (style) {
                scale = style->scale;
            }
            text_copy_truncated(mp_lobby_chat_log_texts[index], second, 0, scale, D_L00_00221658, 1.0f);
            menu->ids[index] = first;
            menu->labels[index] = mp_lobby_chat_log_texts[index];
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
