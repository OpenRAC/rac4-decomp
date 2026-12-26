#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Widget Widget;

typedef struct {
    char _p0[0x1C];
    s32 game_id;
} GameListEntry;

typedef struct {
    char _p0[0x4];
    s32 count;
    GameListEntry **entries;
} GameList;

typedef struct {
    char _p0[0x20];
    void (*set_state)(Widget *, s32, s32);
    char _p24[0x4];
    void (*set_name)(Widget *, const char *);
} WidgetMethods;

struct Widget {
    char _p0[0x4C];
    s32 game_id;
    char _p50[0x8];
    WidgetMethods *vtable;
};

typedef struct {
    char _p0[0xB0];
    Widget *rows[16];
    char _pF0[0xCBC - 0xF0];
    s32 entry_count;
    s32 page_offset;
} LobbyListMenu;

typedef struct {
    char _p0[0x44];
    s32 game_list;
} MpSession;

extern MpSession *mp_session;
extern char mp_lobby_list_empty_label[];

extern GameList *mp_game_list_front_queue(s32);

/* Moves the page back until it holds an entry. */
static inline s32 clamp_page(LobbyListMenu *menu) {
    while (menu->page_offset != 0 && menu->page_offset >= menu->entry_count) {
        menu->page_offset -= 16;
    }
    return 1;
}

/* Fills the sixteen rows of the list from the current page on, and blanks the rows past the last entry. */
void lobby_list_menu_fill_rows(LobbyListMenu *menu) {
    GameList *list;
    s32 i;

    if (mp_session == 0) {
        list = mp_game_list_front_queue(0);
    } else {
        list = mp_game_list_front_queue(mp_session->game_list);
    }
    if (list != 0) {
        menu->entry_count = list->count;
        if (clamp_page(menu)) {
            for (i = menu->page_offset; i < menu->page_offset + 16 && i < menu->entry_count; i++) {
                menu->rows[i % 16]->vtable->set_state(menu->rows[i % 16], 4, 0);
                menu->rows[(i) % 16]->vtable->set_name(menu->rows[(i) % 16], (char *)list->entries[i] + 0x60);
                menu->rows[(i) % 16]->game_id = list->entries[i]->game_id;
            }
            for (; i < menu->page_offset + 16; i++) {
                menu->rows[i % 16]->vtable->set_state(menu->rows[i % 16], 1, 0);
                menu->rows[i % 16]->vtable->set_name(menu->rows[i % 16], mp_lobby_list_empty_label);
                menu->rows[i % 16]->game_id = 0;
            }
        }
    } else {
        menu->entry_count = 0;
        menu->page_offset = 0;
    }
}
