#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu_items.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    PalMenuItemMethods base;
    /* The PAL list tables use 00714718 here, which returns the previous state. */
    s32 (*mode)(PalMenuItem *, s32, s32);
} ModeMethods;

typedef struct {
    PalMenuListMethods list;
    u8 padAC[0x74];
    f32 (*scale)(PalMenuItem *);
} ScaleMethods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 p244[0x1c];
    u8 active;
    s32 version;
    s32 count;
    s32 ids[66];
    char *names[0];
} Menu;

typedef struct {
    u8 p[0x1c];
    s32 id;
    char name[0];
} Entry;

typedef struct {
    s32 pad, count;
    Entry **entries;
} Group;

typedef struct {
    u8 p[0x34];
    s32 id;
    u8 p38[0x398];
    u8 ready;
    s32 index;
    u8 busy;
    u8 p3d9[7];
    s32 version, pad;
    Group groups[0];
} Data;

typedef struct {
    u8 pad[0x3c];
    Data *data;
} State;

extern char mp_clan_member_name_texts[][80];
extern char mp_clan_leader_empty_label[];
extern void mp_clan_request_members_pal(s32);
extern s32 libc_strlen(const char *);
extern void text_from_utf8_n_mp(s32, s32, s32);
extern f32 gui_element_get_width_level_pal(s32);
extern void text_copy_truncated(char *, const char *, s32, f32, f32, f32);
extern const char *text_get(s32 id);

/* Rebuilds the leader screen's member list when the clan data changes, with the local player's
   id first and the previous selection kept. An empty roster shows a placeholder line. */
void mp_clan_leader_member_list_refresh(Menu *screen)
{
    Data *clan = ((State *)mp_session_pal)->data;
    Group *members = NULL;
    s32 i, j, n, selected, old, index, available;
    Entry *e;

    if (clan->ready && clan->index >= 0)
        members = &clan->groups[clan->index];
    if (screen->active && !clan->busy) {
        screen->version = clan->version;
        mp_clan_request_members_pal((s32)clan);
        screen->active = 0;
    }
    if (!members || clan->version == screen->version)
        return;
    screen->version = clan->version;
    old = -1;
    available = members->count;
    screen->count = available <= 64 ? available : 64;

    index = palMenuListMethods(screen->menu.fB0[3])->getValue(screen->menu.fB0[3]);
    if (index != -1)
        old = screen->ids[index];

    screen->ids[0] = clan->id;
    n = 1;
    selected = 0;
    for (i = 0; i < screen->count; i++) {
        e = members->entries[i];
        if (e->id == screen->ids[0])
            screen->names[0] = e->name;
        else {
            screen->names[n] = e->name;
            screen->ids[n++] = e->id;
        }
        if (old == e->id)
            selected = n;
    }

    if (screen->count > 0) {
        for (j = 0; j < screen->count; j++) {
            if (screen->names[j]) {
                text_from_utf8_n_mp((s32)mp_clan_member_name_texts[j], (s32)screen->names[j], libc_strlen(screen->names[j]));
                text_copy_truncated(screen->names[j], mp_clan_member_name_texts[j], 0, ((ScaleMethods *)screen->menu.fB0[3]->f58)->scale(screen->menu.fB0[3]),
                                  gui_element_get_width_level_pal(screen->menu.f240 | 0x31), 0.95f);
            }
        }
        ((ModeMethods *)screen->menu.fB0[3]->f58)->mode(screen->menu.fB0[3], 4, 0);
        palMenuListMethods(screen->menu.fB0[3])->setItems(screen->menu.fB0[3], screen->count, screen->names);
        palMenuListMethods(screen->menu.fB0[3])->setValue(screen->menu.fB0[3], selected);
    } else {
        char *empty[] = {mp_clan_leader_empty_label, (char *)text_get(0x101b)};
        ((ModeMethods *)screen->menu.fB0[3]->f58)->mode(screen->menu.fB0[3], 3, 0);
        palMenuListMethods(screen->menu.fB0[3])->setItems(screen->menu.fB0[3], 2, empty);
        palMenuListMethods(screen->menu.fB0[3])->setValue(screen->menu.fB0[3], selected);
    }
}
