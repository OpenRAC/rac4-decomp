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

extern void func_L00_0070CE18(void *);
extern void func_L00_0070CD80(void *, s32);
extern s32 func_L00_0070CC40(void *, s32, s32, s32);
extern void func_L00_0070CEB8(void *);
extern void func_L00_00770BE8(void *);
extern List *mp_game_list_front_queue(Browser *);
extern Query *func_L00_0070C368(Query *);
extern void func_L00_0070C928(Query *, Entry *);
extern s32 func_L00_0070C410(s32);
extern s32 func_L00_0070C538(Query *, s32);
extern s32 func_L00_0070D038(void *, Entry *);
extern void mp_game_join_with_dialogs(s32, s32, s32, s32);
extern void func_L00_0070C3E0(Query *, s32);
extern void func_L00_007647B0(s32);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, s32, f32);
extern void fill_words(void *, s32, s32);
extern s32 text_get(s32);
extern s32 rand_int(s32, s32);
extern s64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);

/* Reads one value of the game listing in the query. */
static inline s32 query_value(Query *query, s32 key) {
    return func_L00_0070C538(query, func_L00_0070C410(key));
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
s32 func_L00_0074B980(Screen *screen) {
    Browser *browser = mp_session->browser;
    Teams *teams = mp_session->teams;
    s32 state = screen->state;
    s32 busy = state != 0;

    if (state == 1) {
        func_L00_0070CE18(screen->filter);
        if (browser->busy == 0) {
            if (screen->kind == 0) {
                func_L00_0070CD80(screen->filter, 5);
            } else if (screen->kind == 1) {
                func_L00_0070CC40(screen->filter, 5, 2, 0);
            } else if (screen->kind == 2) {
                func_L00_0070CC40(screen->filter, 5, 2, 3);
            } else if (screen->kind == 3) {
                func_L00_0070CC40(screen->filter, 5, 2, 4);
            } else if (screen->kind == 4) {
                func_L00_0070CC40(screen->filter, 5, 2, 1);
            } else if (screen->kind == 5) {
                func_L00_0070CC40(screen->filter, 5, 2, 2);
            }
            func_L00_0070CC40(screen->filter, 0x3A, 2, 0);
            func_L00_0070CC40(screen->filter, 0x41, 2, 0);
            func_L00_0070CEB8(screen->filter);
            func_L00_00770BE8(browser);
            screen->time = ticks();
            screen->state = 2;
        } else {
            if (ticks() - screen->time > 15000) {
                func_L00_0070CE18(screen->filter);
                func_L00_0070CEB8(screen->filter);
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
                func_L00_0070C368(&query);
                i = 0;
                if (list->count > 0) {
                    for (; i < list->count; i++) {
                        Entry *entry = list->entries[i];
                        s32 id;
                        s32 entry_state;
                        s32 owner;

                        func_L00_0070C928(&query, entry);
                        id = entry->id;
                        entry_state = entry->state;
                        owner = query_value(&query, 0x45);
                        if (func_L00_0070D038(screen->filter, entry) && id >= 0 && entry_state == 1 &&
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

                    func_L00_0070C368(&other);
                    pick = found[rand_int(0, count - 1)];
                    func_L00_0070C928(&other, pick);
                    mp_game_join_with_dialogs(query_value(&other, 7), pick->id, 0, 1);
                    func_L00_0070C3E0(&other, 2);
                } else {
                    void *context;
                    s32 title;

                    func_L00_007647B0(0x7C);
                    context = mp_menu_manager;
                    title = text_get(0x1016);
                    mp_menu_show_message_box(context, title, text_get(0x1766), 4, 0, 0, 0, 0.6f);
                    func_L00_007647B0(0x7D);
                }
                func_L00_0070C3E0(&query, 2);
            }
        } else {
            if (ticks() - screen->time > 15000) {
                screen->state = 0;
            }
        }
    }
    return busy;
}
