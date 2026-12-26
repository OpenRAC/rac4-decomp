/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/ui/screens/mp_staging_refresh_chat_log.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

#include "pal/multiplayer_menu_items.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    PalMultiplayerMenu base;
    u8 pad244[0x540 - 0x244];
    void *ids[64];
    char *names[64];
} ProfileMenu;

enum {
    LABEL_WIDGET = 6,
    ID_WIDGET = 7,
};

typedef struct {
    u8 pad00[0x1C];
    f32 scale;
} ProfileFont;

extern s32 mp_chat_log_count(void);
extern s32 mp_chat_log_get(s32 index, s32 *first, s32 *second, void **entry, void **name);
extern s32 gui_element_find_level(u32 id);
extern void text_copy_truncated(char *out, const char *text, s32 preserve, f32 scale, f32 width, f32 fraction);
extern char mp_staging_chat_log_texts[64][16];

f32 D_L00_00221344 = 0.15f;

/* Rebuild the 64 rows of the chat log and keep the selection when the row count is unchanged. */
void mp_staging_refresh_chat_log(ProfileMenu *menu)
{
    s32 i = 0;
    s32 count;
    s32 selection;
    s32 currentCount;
    void *entry;
    void *source;
    char (*name)[16];
    u8 *slot = (u8 *)menu + sizeof(menu->base) + sizeof(menu->pad244) + sizeof(menu->ids);
    void **ids;
    char **labels;
    PalMenuItem *widget;

    count = mp_chat_log_count();
    name = mp_staging_chat_log_texts;
    for (; i < 64; ++i, slot += sizeof(*menu->ids), ++name) {
        if (mp_chat_log_get(i, NULL, NULL, &entry, &source)) {
            ProfileFont *font;
            f32 scale = 1.0f;
            font = (ProfileFont *)gui_element_find_level(menu->base.f240 | 0x72);
            if (font != NULL) {
                scale = font->scale;
            }
            text_copy_truncated(*name, source, 0, scale, D_L00_00221344, 1.0f);
            ids = menu->ids;
            labels = menu->names;
            *(char **)slot = *name;
            *(void **)(slot - sizeof(menu->ids)) = entry;
        } else {
            *(void **)(slot - sizeof(menu->ids)) = NULL;
            ids = menu->ids;
            *(char **)slot = NULL;
            labels = menu->names;
        }
    }

    widget = menu->base.fB0[ID_WIDGET];
    currentCount = palMenuListMethods(widget)->getCount(widget);
    if (count == currentCount) {
        widget = menu->base.fB0[ID_WIDGET];
        selection = palMenuListMethods(widget)->getValue(widget);
    } else {
        selection = count;
    }
    widget = menu->base.fB0[ID_WIDGET];
    palMenuListMethods(widget)->setItems(widget, count, ids);
    widget = menu->base.fB0[ID_WIDGET];
    palMenuListMethods(widget)->setValue(widget, selection);
    widget = menu->base.fB0[LABEL_WIDGET];
    palMenuListMethods(widget)->setItems(widget, count, labels);
    widget = menu->base.fB0[LABEL_WIDGET];
    palMenuListMethods(widget)->setValue(widget, selection);
}
