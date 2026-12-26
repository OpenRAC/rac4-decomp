/* cflags: -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session;

typedef struct MpStagingScreen PalMultiplayerMenu;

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

struct MpStagingScreen {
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

typedef struct {
    s32 id;
    s32 field;
    s32 players;
    u8 pad0C[0x20];
} Slot;

typedef struct {
    s32 words[35];
} Record;

typedef struct {
    u8 pad00[0x1C];
    s32 id;
    char name[32];
    Record record;
} Entry;

typedef struct {
    s32 state, count;
    Entry **items;
} Page;

typedef struct {
    u8 pad00[0x15D];
    u8 busy;
    u8 pad15E[6];
    s32 revision;
    u8 pad168[8];
    s32 index, field;
    Page pages[1];
} Directory;

typedef struct {
    u8 pad00[0x60];
    Directory *directory;
} Session;

typedef struct {
    PalMultiplayerMenu base;
    u8 pad244[0x1C];
    u8 pending;
    u8 pad261[3];
    s32 state, revision, count;
    s32 ids[5];
    Record records[5];
} Screen;

typedef struct {
    PalMenuItemMethods base;
    void (*setState)(PalMenuItem *, s32, s32);
    u8 pad28[0xF4 - 0x28];
    char *(*text)(PalMenuItem *);
    u8 padF8[0x120 - 0xF8];
    f32 (*scale)(PalMenuItem *);
} Methods;

extern Slot mp_lobby_slots[];
extern char mp_staging_empty_text_l00[], mp_staging_duplicate_name_format[], mp_staging_truncated_name_format[], mp_staging_player_count_title_format[];
extern char mp_staging_player_name_texts[224][64], mp_staging_player_labels[224][64];

extern s32 mp_channel_request_players(Directory *);
extern s32 mp_lobby_slot_find(s32);
extern u32 libc_strlen(const char *);
extern s32 libc_sprintf(char *, const char *, ...);
extern const char *text_get(s32);
extern void text_from_utf8_n_mp(char *, const char *, s32);
extern f32 gui_element_get_width_level(s32);
extern void text_copy_truncated(char *, const char *, s32, f32, f32, f32);

static inline s32 players(s32 id)
{
    s32 count = -1;
    s32 index = mp_lobby_slot_find(id);
    if (index != -1) count = mp_lobby_slots[index].players;
    return count;
}

static inline u8 active(s32 id)
{
    s32 result;

    if (id == -1) {
        result = 0;
        if (mp_lobby_slots[0].id != -1) result = 1;
    } else {
        result = 0;
        if (mp_lobby_slot_find(id) != -1) result = 1;
    }
    return result;
}

/* Place the host first, include second players and retain the current selection. */
void mp_staging_fill_player_list(Screen *screen)
{
    char *names[224];
    char duplicates[224][20];
    char *labels[224];
    Directory *dir = ((Session *)mp_session)->directory;
    Page *page = NULL;
    s32 current, selected, selection, host;
    s32 i, j, k, row;
    char *title;

    if (dir->index >= 0) page = &dir->pages[dir->index];
    if (screen->pending == 1 && !dir->busy && !screen->state) {
        mp_channel_request_players(dir);
        screen->revision = dir->revision;
        screen->pending = 0;
    }
    if (!page || dir->revision == screen->revision) return;
    screen->revision = dir->revision;
    screen->count = 0;
    selected = -1;
    selection = 0;
    current = palMenuListMethods(screen->base.items[8])->getValue(screen->base.items[8]);
    if (current != -1) selected = screen->ids[current];
    host = mp_lobby_slots[0].id;
    names[0] = mp_staging_empty_text_l00;
    screen->ids[0] = host;
    if (players(host) == 2) {
        names[1] = mp_staging_empty_text_l00;
        screen->ids[1] = host;
    }
    screen->count = 1;
    for (i = 0; i < page->count; i++) {
        Entry *entry = page->items[i];
        if (mp_lobby_slots[0].id == entry->id) {
            names[0] = entry->name;
            screen->ids[0] = entry->id;
            screen->records[0] = entry->record;
            if (players(entry->id) == 2) {
                screen->count++;
                if (libc_strlen(entry->name) < 10)
                    libc_sprintf(duplicates[screen->count], mp_staging_duplicate_name_format, entry->name);
                else
                    libc_sprintf(duplicates[screen->count], mp_staging_truncated_name_format, entry->name);
                names[1] = duplicates[screen->count];
                screen->ids[1] = entry->id;
                screen->records[1] = entry->record;
            }
        }
    }
    for (j = 0; j < page->count; j++) {
        Entry *entry = page->items[j];
        if (active(entry->id) && entry->id != host) {
            names[screen->count] = entry->name;
            screen->ids[screen->count] = entry->id;
            screen->records[screen->count] = entry->record;
            if (selected == entry->id) selection = screen->count;
            if (players(entry->id) == 2) {
                screen->count++;
                if (libc_strlen(entry->name) < 10)
                    libc_sprintf(duplicates[screen->count], mp_staging_duplicate_name_format, entry->name);
                else
                    libc_sprintf(duplicates[screen->count], mp_staging_truncated_name_format, entry->name);
                names[screen->count] = duplicates[screen->count];
                screen->ids[screen->count] = entry->id;
                screen->records[screen->count] = entry->record;
            }
            screen->count++;
        }
    }
    if (screen->count > 224) screen->count = 224;
    title = ((Methods *)screen->base.items[4]->methods)->text(screen->base.items[4]);
    libc_sprintf(title, mp_staging_player_count_title_format, text_get(0x1005), screen->count);
    for (k = 223; k >= 0; k--) labels[k] = mp_staging_player_labels[k];
    for (row = 0; row < screen->count; row++) {
        f32 scale, width;

        text_from_utf8_n_mp(mp_staging_player_name_texts[row], names[row], libc_strlen(names[row]));
        scale = ((Methods *)screen->base.items[8]->methods)->scale(screen->base.items[8]);
        width = gui_element_get_width_level(screen->base.gui_id_base | 0x38);
        text_copy_truncated(mp_staging_player_labels[row], mp_staging_player_name_texts[row], 0, scale, width, 0.8f);
    }
    palMenuListMethods(screen->base.items[8])->setItems(screen->base.items[8], screen->count, labels);
    palMenuListMethods(screen->base.items[8])->setValue(screen->base.items[8], selection);
    if (screen->count > 0)
        ((Methods *)screen->base.items[8]->methods)->setState(screen->base.items[8], 4, 0);
    else
        ((Methods *)screen->base.items[8]->methods)->setState(screen->base.items[8], 3, 0);
}
