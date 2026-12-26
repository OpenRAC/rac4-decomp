#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
/* PAL level 00 pointer; the pointed-to layout remains unclassified. */
extern void *mp_session;

typedef struct ClanLeaderScreen PalMultiplayerMenu;

extern struct Context *D_00220DD4;

void func_L00_0071F2E0(PalMultiplayerMenu *menu);
void func_L00_0071FCE8(s32 menu);
void func_L00_0071FD20(void *menu, s32 message, s32 mode, s32 flags, u32 extra);
s32 func_L00_00773AF8(u8 *state, s32 id, char *name, s32 mode, s32 arg4, s32 arg5, s32 arg6);

typedef struct PalMenuItem PalMenuItem;

typedef struct {
    u8 pad00[0x10];
    void (*f10)(PalMenuItem *);
    u8 pad14[8];
    void (*f1C)(PalMenuItem *);
    void (*set_state)(PalMenuItem *, s32, s32);
} PalMenuItemMethods;

struct PalMenuItem {
    u8 pad00[4];
    s32 f4;
    u8 pad08[0x50];
    PalMenuItemMethods *methods;
};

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

static inline PalMenuListMethods *palMenuListMethods(PalMenuItem *item)
{
    return (PalMenuListMethods *)item->methods;
}

struct ClanLeaderScreen {
    u8 pad00[0xC];
    PalMenuItem *fC;
    u8 pad10[0xAC - 0x10];
    s32 fAC;
    PalMenuItem *items[(0x230 - 0xB0) / 4];
    s32 f230;
    u8 pad234[4];
    u32 f238;
    s32 f23C;
    s32 gui_id_base;
};

void func_L00_0071F230(PalMultiplayerMenu *menu);
s32 func_L00_0071F750(PalMultiplayerMenu *menu, s32 index, s32 reason);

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
extern void mp_clan_request_members(s32);
extern s32 libc_strlen(const char *);
extern void text_from_utf8_n_mp(s32, s32, s32);
extern f32 gui_element_get_width_level(s32);
extern void text_copy_truncated(char *, const char *, s32, f32, f32, f32);
extern const char *text_get(s32 id);

/* Rebuilds the leader screen's member list when the clan data changes, with the local player's
   id first and the previous selection kept. An empty roster shows a placeholder line. */
void mp_clan_leader_member_list_refresh(Menu *screen)
{
    Data *clan = ((State *)mp_session)->data;
    Group *members = NULL;
    s32 i, j, n, selected, old, index, available;
    Entry *e;

    if (clan->ready && clan->index >= 0)
        members = &clan->groups[clan->index];
    if (screen->active && !clan->busy) {
        screen->version = clan->version;
        mp_clan_request_members((s32)clan);
        screen->active = 0;
    }
    if (!members || clan->version == screen->version)
        return;
    screen->version = clan->version;
    old = -1;
    available = members->count;
    screen->count = available <= 64 ? available : 64;

    index = palMenuListMethods(screen->menu.items[3])->getValue(screen->menu.items[3]);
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
                text_copy_truncated(screen->names[j], mp_clan_member_name_texts[j], 0, ((ScaleMethods *)screen->menu.items[3]->methods)->scale(screen->menu.items[3]),
                                  gui_element_get_width_level(screen->menu.gui_id_base | 0x31), 0.95f);
            }
        }
        ((ModeMethods *)screen->menu.items[3]->methods)->mode(screen->menu.items[3], 4, 0);
        palMenuListMethods(screen->menu.items[3])->setItems(screen->menu.items[3], screen->count, screen->names);
        palMenuListMethods(screen->menu.items[3])->setValue(screen->menu.items[3], selected);
    } else {
        char *empty[] = {mp_clan_leader_empty_label, (char *)text_get(0x101b)};
        ((ModeMethods *)screen->menu.items[3]->methods)->mode(screen->menu.items[3], 3, 0);
        palMenuListMethods(screen->menu.items[3])->setItems(screen->menu.items[3], 2, empty);
        palMenuListMethods(screen->menu.items[3])->setValue(screen->menu.items[3], selected);
    }
}
