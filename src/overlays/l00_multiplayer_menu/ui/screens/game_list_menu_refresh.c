#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Record {
    u8 pad0[0x1C];
    s32 id;
    u8 pad20[0x40];
    char name[16];
} Record;

typedef struct MpListPage {
    s32 x0;
    s32 count;
    Record **items;
} MpListPage;

typedef struct Members {
    u8 active;
    s32 index;
    u8 pad8[0x28];
    MpListPage groups[1];
} Members;

typedef struct GameList {
    u8 pad0[0x20];
    u8 pending;
    u8 pad21[7];
    s32 revision;
} GameList;

typedef struct Lobby {
    u8 pad0[0x44];
    GameList *games;
    u8 pad48[4];
    Members *blocked;
} Lobby;

typedef struct Widget Widget;
typedef struct Methods {
    u8 pad0[0x24];
    void (*set_state)(Widget *, s32, s32);
    u8 pad28[0x58];
    void (*set_rows)(Widget *, s32, char **);
    u8 pad84[0x20];
    void (*select)(Widget *, s32);
    s32 (*selected)(Widget *);
    u8 padAC[0x70];
    s32 (*width)(Widget *, s32);
    f32 (*scale)(Widget *);
} Methods;
struct Widget {
    u8 pad0[0x58];
    Methods *methods;
};

typedef struct GameListMenuRows {
    u8 pad0[0xD8];
    Widget *names;
    Widget *numbers;
    u8 padE0[0x160];
    s32 column;
    u8 pad244[0x1C];
    u8 filters[0x466];
    u8 refresh;
    u8 pad6C7;
    s32 revision;
    s32 count;
    s32 game_ids[0xBE];
    s32 f9C8[0xBE];
    s32 map_levels[0xBE];
    s32 fFB8[0xBE];
    s32 f12B0[0xBE];
    u8 f15A8[0xBE];
} GameListMenuRows;

typedef struct Settings {
    u8 data[0x470];
} Settings;

extern Lobby *mp_session;
extern u8 game_list_menu_name_texts[][16];
extern u8 game_list_menu_count_texts[][8];
extern char game_list_menu_converted_name_texts[][0x50];
extern char game_list_player_count_format[];
extern char game_list_ellipsis_reserve[];
extern char game_list_ellipsis[];

extern MpListPage *mp_game_list_front_queue(GameList *);
extern s32 mp_game_list_request_refresh(GameList *);
extern s32 mp_game_filter_matches(void *, Record *);
extern void mp_game_settings_construct(Settings *);
extern void mp_game_settings_load_from_list_entry(Settings *, Record *);
extern s32 mp_game_setting_index(s32);
extern s32 mp_game_setting_value_get(Settings *, s32);
extern void mp_game_settings_destructor(Settings *, s32);
extern char *libc_strncpy(char *, char *, s32);
extern s32 libc_sprintf(u8 *, char *, ...);
extern s32 libc_strlen(char *);
extern void text_from_utf8_n_mp(char *, char *, s32);
extern void *libc_memset(void *, s32, s32);
extern s32 text_fit_length(char *, f32, s32, char *);
extern char *libc_strcat(char *, char *);
extern char *libc_strcpy(char *, char *);

static inline s32 setting(Settings *s, s32 key)
{
    return mp_game_setting_value_get(s, mp_game_setting_index(key));
}

static inline u8 is_member(Members *m, s32 id)
{
    s32 found = 0;
    MpListPage *g = 0;
    s32 i;

    if (m->active != 0 && m->index >= 0) {
        g = &m->groups[m->index];
    }
    if (g != 0) {
        for (i = 0; i < g->count; i++) {
            if (g->items[i]->id == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Take over a new list of games: keep the open ones whose owner is not blocked, with their settings and
 * names, and give both columns their rows again with the old game selected. */
void game_list_menu_refresh(GameListMenuRows *menu)
{
    char *name_rows[0xBE];
    char *count_rows[0xBE];
    Lobby *lobby = mp_session;
    GameList *games = lobby->games;
    MpListPage *group = mp_game_list_front_queue(games);
    Members *blocked = lobby->blocked;
    s32 shown;
    s32 i;
    s32 selected_id;
    s32 selected_row;
    s32 row;
    s32 total;
    s32 limit;
    s32 k;
    s32 m;
    s32 r;
    s32 t;
    s32 z;

    if (menu->refresh != 0 && games->pending == 0) {
        mp_game_list_request_refresh(games);
        menu->revision = games->revision;
        menu->refresh = 0;
    }
    if (group == 0 || games->revision == menu->revision) {
        return;
    }
    shown = 0;
    menu->revision = games->revision;
    limit = 0xBE;
    total = group->count;
    menu->count = total;
    if (limit < total) {
        menu->count = limit;
    }
    for (k = 0; k < 0xBE; k++) {
        name_rows[k] = game_list_menu_name_texts[k];
        count_rows[k] = game_list_menu_count_texts[k];
    }
    selected_id = -1;
    row = menu->names->methods->selected(menu->names);
    if (row != selected_id) {
        selected_id = menu->game_ids[row];
    }
    selected_row = 0;
    for (i = 0; i < menu->count; i++) {
        Record *record = group->items[i];

        if (mp_game_filter_matches(menu->filters, record)) {
            Settings settings;
            s32 closed;
            s32 owner;

            mp_game_settings_construct(&settings);
            mp_game_settings_load_from_list_entry(&settings, record);
            closed = setting(&settings, 0x3A) != 0;
            owner = setting(&settings, 0x45);
            if (closed || is_member(blocked, owner)) {
                mp_game_settings_destructor(&settings, 2);
            } else {
                s32 len;
                u8 *number;
                u8 *name;

                menu->game_ids[shown] = record->id;
                menu->f9C8[shown] = setting(&settings, 7);
                menu->map_levels[shown] = setting(&settings, 3);
                menu->fFB8[shown] = setting(&settings, 5);
                menu->f12B0[shown] = setting(&settings, 4);
                menu->f15A8[shown] = setting(&settings, 0x44) != 0;
                libc_strncpy(game_list_menu_name_texts[shown], record->name, 16);
                game_list_menu_name_texts[shown][15] = 0;
                name = game_list_menu_name_texts[shown];
                number = game_list_menu_count_texts[shown];
                libc_sprintf(number, game_list_player_count_format, setting(&settings, 0), setting(&settings, 2));
                len = libc_strlen((char *)name) - 1;
                while (len > 0 && name[len] == ' ') {
                    len--;
                }
                name[len + 1] = 0;
                if (selected_id == record->id) {
                    selected_row = shown;
                }
                shown++;
                mp_game_settings_destructor(&settings, 2);
            }
        }
    }
    menu->count = shown;
    for (m = shown; m < 0xBE; m++) {
        menu->game_ids[m] = -1;
        menu->f9C8[m] = -1;
        menu->map_levels[m] = -1;
        menu->fFB8[m] = -1;
        menu->f12B0[m] = -1;
    }
    for (r = 0; r < menu->count; r++) {
        text_from_utf8_n_mp(game_list_menu_converted_name_texts[r], name_rows[r], libc_strlen(name_rows[r]));
        name_rows[r] = game_list_menu_converted_name_texts[r];
    }
    for (t = 0; t < menu->count; t++) {
        char text[0x50];
        s32 len;
        s32 width;
        s32 fit;

        libc_memset(text, 0, 0x50);
        len = libc_strlen(name_rows[t]);
        width = menu->names->methods->width(menu->names, menu->column);
        fit = text_fit_length(name_rows[t], menu->names->methods->scale(menu->names), width * 0.8f, game_list_ellipsis_reserve);
        libc_strncpy(text, name_rows[t], fit);
        if (fit < len) {
            libc_strcat(text, game_list_ellipsis);
        }
        libc_strcpy(name_rows[t], text);
    }
    for (z = 0; z < menu->count; z++) {
        /* The disc has this empty loop. */
    }
    menu->names->methods->set_rows(menu->names, menu->count, name_rows);
    menu->names->methods->select(menu->names, selected_row);
    menu->numbers->methods->set_rows(menu->numbers, menu->count, count_rows);
    menu->numbers->methods->select(menu->numbers, selected_row);
    if (menu->count > 0) {
        menu->names->methods->set_state(menu->names, 4, 0);
        menu->numbers->methods->set_state(menu->numbers, 2, 0);
    } else {
        menu->names->methods->set_state(menu->names, 3, 0);
        menu->numbers->methods->set_state(menu->numbers, 3, 0);
    }
}
