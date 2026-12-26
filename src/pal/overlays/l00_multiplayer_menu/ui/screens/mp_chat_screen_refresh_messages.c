#include "common.h"

#include "pal/multiplayer_menu_items.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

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

extern char mp_chat_message_texts[64][16];
extern s32 mp_chat_log_count(void);
extern s32 mp_chat_log_get(s32, s32 *, s32 *, void **, void **);
extern s32 gui_element_find_level(u32);
extern void text_copy_truncated(char *, const char *, s32, f32, f32, f32);

/* Refresh both menu lists from the current slots and keep the selection. */
void mp_chat_screen_refresh_messages(Menu *menu)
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

    count = mp_chat_log_count();
    buffer = mp_chat_message_texts;
    do {
        if (mp_chat_log_get(index, NULL, NULL, &identifier, &text)) {
            f32 scale = 1.0f;
            LabelStyle *style = (LabelStyle *)gui_element_find_level(menu->base.f240 | 0x4E);

            if (style) {
                scale = style->scale;
            }
            ids = menu->ids;
            labels = menu->labels;
            text_copy_truncated(*buffer, text, 0, scale, D_L00_00220FB4, 1.0f);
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
    if (count == palMenuListMethods(widget)->getCount(widget)) {
        widget = menu->base.fB0[ID_WIDGET];
        selected = palMenuListMethods(widget)->getValue(widget);
    } else {
        selected = count;
    }
    widget = menu->base.fB0[ID_WIDGET];
    palMenuListMethods(widget)->setItems(widget, count, ids);
    widget = menu->base.fB0[ID_WIDGET];
    palMenuListMethods(widget)->setValue(widget, selected);
    widget = menu->base.fB0[LABEL_WIDGET];
    palMenuListMethods(widget)->setItems(widget, count, labels);
    widget = menu->base.fB0[LABEL_WIDGET];
    palMenuListMethods(widget)->setValue(widget, selected);
}
