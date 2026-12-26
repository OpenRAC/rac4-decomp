#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x1C];
    s32 x1C;
} Member;

typedef struct {
    s32 x0;
    s32 x4;
    Member **x8;
} Team;

typedef struct {
    u8 x0;
    s32 x4;
    u8 pad8[0x28];
    Team x30[1];
} Teams;

typedef struct {
    u8 pad0[0x1C];
    s32 id;
    u8 pad20[0x38];
    s32 state;
} Entry;

typedef struct {
    s32 x0;
    s32 count;
    Entry **entries;
} List;

typedef struct {
    u8 pad0[0x20];
    u8 busy;
} Browser;

typedef struct {
    u8 pad0[0x44];
    Browser *browser;
    u8 pad48[4];
    Teams *teams;
} Session;

typedef struct {
    u8 pad0[0x264];
    s32 kind;
    s32 time;
    s32 state;
    u8 pad270[8];
    u8 filter[1];
} Screen;

typedef struct {
    u8 data[0x470];
} Query;

extern Session *mp_session;
extern void *mp_menu_manager;
extern s32 online_session_state[];

extern void mp_game_settings_reset(void *);
extern void mp_game_setting_override_remove(void *, s32);
extern s32 mp_game_setting_override_add(void *, s32, s32, s32);
extern void mp_game_list_sync_filters(void *);
extern void mp_game_list_request_refresh(void *);
extern List *mp_game_list_front_queue(Browser *);
extern Query *mp_game_settings_construct(Query *);
extern void mp_game_settings_load_from_list_entry(Query *, Entry *);
extern s32 mp_game_setting_index(s32);
extern s32 mp_game_setting_value_get(Query *, s32);
extern s32 mp_game_filter_matches(void *, Entry *);
extern void mp_game_join_with_dialogs(s32, s32, s32, s32);
extern void mp_game_settings_destructor(Query *, s32);
extern void mp_menu_play_sound(s32);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, s32, f32);
extern void fill_words(void *, s32, s32);
extern s32 text_get(s32);
extern s32 rand_int(s32, s32);
extern s64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);

/* Reads one value of the game listing in the query. */
static inline s32 query_value(Query *query, s32 key) {
    return mp_game_setting_value_get(query, mp_game_setting_index(key));
}

/* Says whether id is a member of the current team. */
static inline u8 team_has(Teams *teams, s32 id) {
    s32 found = 0;
    Team *team = 0;
    s32 i;

    if (teams->x0 != 0 && teams->x4 >= 0) {
        team = &teams->x30[teams->x4];
    }
    if (team != 0) {
        for (i = 0; i < team->x4; i++) {
            if (team->x8[i]->x1C == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Returns the time in the units the screen's timeout uses. */
static inline s32 ticks(void) {
    return func_0012FEB0(timer_get_ticks(), 0x24000);
}

/* Runs the screen's quick join: asks for the game list with the chosen filter, then joins one of up to four fitting games. Returns nonzero if it was busy when called. */
s32 mp_main_menu_quick_join(Screen *screen) {
    Browser *browser = mp_session->browser;
    Teams *teams = mp_session->teams;
    s32 state = screen->state;
    s32 busy = state != 0;

    if (state == 1) {
        mp_game_settings_reset(screen->filter);
        if (browser->busy == 0) {
            if (screen->kind == 0) {
                mp_game_setting_override_remove(screen->filter, 5);
            } else if (screen->kind == 1) {
                mp_game_setting_override_add(screen->filter, 5, 2, 0);
            } else if (screen->kind == 2) {
                mp_game_setting_override_add(screen->filter, 5, 2, 3);
            } else if (screen->kind == 3) {
                mp_game_setting_override_add(screen->filter, 5, 2, 4);
            } else if (screen->kind == 4) {
                mp_game_setting_override_add(screen->filter, 5, 2, 1);
            } else if (screen->kind == 5) {
                mp_game_setting_override_add(screen->filter, 5, 2, 2);
            }
            mp_game_setting_override_add(screen->filter, 0x3A, 2, 0);
            mp_game_setting_override_add(screen->filter, 0x41, 2, 0);
            mp_game_list_sync_filters(screen->filter);
            mp_game_list_request_refresh(browser);
            screen->time = ticks();
            screen->state = 2;
        } else {
            if (ticks() - screen->time > 15000) {
                mp_game_settings_reset(screen->filter);
                mp_game_list_sync_filters(screen->filter);
                screen->state = 0;
            }
        }
    }
    if (screen->state == 2) {
        if (browser->busy == 0) {
            List *list = mp_game_list_front_queue(browser);
            s32 count;

            if (list != 0) {
                Entry *found[4];
                Query query;
                s32 i;

                count = 0;
                fill_words(found, 0, 0x10);
                mp_game_settings_construct(&query);
                i = 0;
                if (list->count > 0) {
                    for (; i < list->count; i++) {
                        Entry *entry = list->entries[i];
                        s32 id;
                        s32 entry_state;
                        s32 owner;

                        mp_game_settings_load_from_list_entry(&query, entry);
                        id = entry->id;
                        entry_state = entry->state;
                        owner = query_value(&query, 0x45);
                        if (mp_game_filter_matches(screen->filter, entry) && id >= 0 && entry_state == 1 &&
                            !team_has(teams, owner)) {
                            s32 players = query_value(&query, 0);
                            s32 limit = query_value(&query, 2);

                            if (limit - players >= online_session_state[5]) {
                                found[count] = entry;
                                count++;
                                if (count == 4) {
                                    break;
                                }
                            }
                        }
                    }
                }
                screen->state = 0;
                if (count != 0) {
                    Query other;
                    Entry *pick;

                    mp_game_settings_construct(&other);
                    pick = found[rand_int(0, count - 1)];
                    mp_game_settings_load_from_list_entry(&other, pick);
                    mp_game_join_with_dialogs(query_value(&other, 7), pick->id, 0, 1);
                    mp_game_settings_destructor(&other, 2);
                } else {
                    void *context;
                    s32 title;

                    mp_menu_play_sound(0x7C);
                    context = mp_menu_manager;
                    title = text_get(0x1016);
                    mp_menu_show_message_box(context, title, text_get(0x1766), 4, 0, 0, 0, 0.6f);
                    mp_menu_play_sound(0x7D);
                }
                mp_game_settings_destructor(&query, 2);
            }
        } else {
            if (ticks() - screen->time > 15000) {
                screen->state = 0;
            }
        }
    }
    return busy;
}
