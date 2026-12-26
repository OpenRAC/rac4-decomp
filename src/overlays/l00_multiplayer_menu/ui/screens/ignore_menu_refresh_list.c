#include "common.h"
#include "pal/global_002234A4.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session;

typedef struct IgnoreListPlayer {
    u8 pad0[0x1C];
    s32 account_id;
    char name[1];
} IgnoreListPlayer;

typedef struct IgnoreListPage {
    u8 pad0[4];
    s32 count;
    IgnoreListPlayer **entries;
} IgnoreListPage;

typedef struct IgnoreListPages {
    u8 enabled;
    u8 pad1[3];
    s32 front_index;
    u8 pad8[8];
    s32 revision;
    u8 pad14[0x30 - 0x14];
    IgnoreListPage pages[1];
} IgnoreListPages;

typedef struct IgnoreMenuSession {
    u8 pad0[0x4C];
    IgnoreListPages *ignore_list;
} IgnoreMenuSession;

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x24];
    void (*set_state4)(VObj *, s32, s32);
    u8 pad28[0x80 - 0x28];
    void (*set_options)(VObj *, s32, char **);
    u8 pad84[0xA4 - 0x84];
    void (*set_selected)(VObj *, s32);
    s32 (*get_selected)(VObj *);
    u8 padAC[0x120 - 0xAC];
    f32 (*get_text_scale)(VObj *);
} ListWidgetVtable;
struct VObj {
    u8 pad0[0x58];
    ListWidgetVtable *x58;
};

typedef struct IgnoreMenu {
    u8 pad0[0xC0];
    VObj *list_widget;
    u8 padC4[0x240 - 0xC4];
    s32 gui_id_base;
    u8 pad244[0x260 - 0x244];
    s32 seen_revision;
    s32 row_count;
    s32 account_ids[1];
} IgnoreMenu;

extern char ignore_menu_fitted_names[][0x40];
extern char ignore_menu_names[][0x40];

extern s32 libc_strlen(char *);
extern void text_from_utf8_n_mp(s32, s32, s32);
extern f32 gui_element_get_width_level(s32);
extern void text_copy_truncated(char *, const char *, s32, f32, f32, f32);

/* Refills the ignore list widget when the list's change count at +0x10 differs from the last one
   seen, keeping the same player selected. */
void ignore_menu_refresh_list(IgnoreMenu *menu)
{
    char *names[64];
    IgnoreListPages *ignored;
    IgnoreListPage *list;
    IgnoreListPlayer *entry;
    char *name;
    s32 i;
    s32 j;
    s32 row;
    s32 selected_id;
    s32 selected_row;
    f32 f;

    ignored = ((IgnoreMenuSession *)mp_session)->ignore_list;
    list = NULL;
    if (ignored->enabled != 0 && ignored->front_index >= 0) {
        list = &ignored->pages[ignored->front_index];
    }
    if (list == NULL) return;
    if (ignored->revision == menu->seen_revision) return;
    menu->seen_revision = ignored->revision;
    for (j = 0; j < 64; j++) {
        names[j] = ignore_menu_fitted_names[j];
    }
    menu->row_count = list->count;
    if (menu->row_count > 0x40) {
        menu->row_count = 0x40;
    }
    selected_id = -1;
    selected_row = 0;
    row = menu->list_widget->x58->get_selected(menu->list_widget);
    if (row != -1) {
        selected_id = menu->account_ids[row];
    }
    for (i = 0; i < menu->row_count; i++) {
        entry = list->entries[i];
        name = entry->name;
        text_from_utf8_n_mp((s32)ignore_menu_names[i], (s32)name, libc_strlen(name));
        f = menu->list_widget->x58->get_text_scale(menu->list_widget);
        text_copy_truncated(ignore_menu_fitted_names[i], ignore_menu_names[i], 0, f, gui_element_get_width_level(menu->gui_id_base | 0x2F), 0.95f);
        menu->account_ids[i] = entry->account_id;
        if (selected_id == entry->account_id) {
            selected_row = i;
        }
    }
    menu->list_widget->x58->set_options(menu->list_widget, menu->row_count, names);
    menu->list_widget->x58->set_selected(menu->list_widget, selected_row);
    if (menu->row_count > 0) {
        menu->list_widget->x58->set_state4(menu->list_widget, 4, 0);
    } else {
        menu->list_widget->x58->set_state4(menu->list_widget, 3, 0);
    }
}
