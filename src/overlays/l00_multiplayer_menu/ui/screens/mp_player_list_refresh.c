/* cflags: -fmove-all-movables */
/* PAL donor: src/pal/overlays/l00_multiplayer_menu/ui/screens/mp_player_list_refresh.c at 85133d8c51d323f619893ba19fe17d02fe3edb9a. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session;

typedef struct { s32 words[35]; } Details;

typedef struct Item {
    u8 pad0[0x1C];
    s32 player_id;
    char name[32];
    Details details;
} Item;

typedef struct Grp {
    u8 pad0[4];
    s32 count;
    Item **items;
} Grp;

typedef struct Lst {
    u8 is_valid;
    u8 pad1[3];
    s32 group_index;
    u8 pad8[8];
    s32 revision;
    u8 pad14[0x28 - 0x14];
    Grp grp[1];
} Lst;

typedef struct Ctx {
    u8 pad0[0x38];
    Lst *friends;
} Ctx;

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x24];
    void (*notify_state)(VObj *, s32, s32);
    u8 pad28[0x80 - 0x28];
    void (*set_lines)(VObj *, s32, char **);
    u8 pad84[0xA4 - 0x84];
    void (*set_cursor)(VObj *, s32);
    s32 (*get_cursor)(VObj *);
    u8 padAC[0x120 - 0xAC];
    f32 (*get_text_scale)(VObj *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *vtable;
};

extern s32 libc_strlen(const char *);
extern void text_from_utf8_n_mp(s32, s32, s32);
extern f32 gui_element_get_width_level(s32);
extern void text_copy_truncated(char *, const char *, s32, f32, f32, f32);

extern char mp_player_list_fitted_names[][64];
extern char mp_player_list_names[][64];

typedef struct {
    u8 pad00[0xC0];
    VObj *list;
    u8 padC4[0x240 - 0xC4];
    s32 mask;
    u8 pad244[0x1C];
    s32 generation;
    s32 count;
    s32 ids[64];
    Details details[64];
} Menu;

/* Refresh the group list, keeping the previous selection by ID. */
void mp_player_list_refresh(Menu *screen) {
    char *names[64];
    Grp *group = NULL;
    Lst *lists = ((Ctx *)mp_session)->friends;
    s32 selected_id;
    s32 selected;
    s32 i, j, idx;

    if (lists->is_valid && lists->group_index >= 0)
        group = &lists->grp[lists->group_index];
    if (group == NULL || lists->revision == screen->generation)
        return;
    screen->generation = lists->revision;
    screen->count = group->count;
    if (screen->count > 64) screen->count = 64;
    for (i = 63; i >= 0; i--) {
        names[i] = mp_player_list_fitted_names[i];
    }
    selected_id = -1;
    idx = screen->list->vtable->get_cursor(screen->list);
    if (idx != -1) selected_id = screen->ids[idx];
    selected = 0;
    for (j = 0; j < screen->count; j++) {
        Item *it = group->items[j];
        f32 scale;
        text_from_utf8_n_mp((s32)mp_player_list_names[j], (s32)it->name, libc_strlen(it->name));
        scale = screen->list->vtable->get_text_scale(screen->list);
        text_copy_truncated(mp_player_list_fitted_names[j], mp_player_list_names[j], 0, scale, gui_element_get_width_level(screen->mask | 0x2F), 0.95f);
        screen->ids[j] = it->player_id;
        screen->details[j] = it->details;
        if (selected_id == it->player_id) selected = j;
    }
    screen->list->vtable->set_lines(screen->list, screen->count, names);
    screen->list->vtable->set_cursor(screen->list, selected);
    if (screen->count > 0)
        screen->list->vtable->notify_state(screen->list, 4, 0);
    else
        screen->list->vtable->notify_state(screen->list, 3, 0);
}
