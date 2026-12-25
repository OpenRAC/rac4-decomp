#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Goal {
    u8 pad0[8];
    u8 x8;
    u8 x9;
    u8 padA[2];
} Goal;

typedef struct Row {
    Goal goals[64];
    u8 x300;
    u8 pad301[3];
} Row;

typedef struct Ent {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 pad3;
    s32 id;
    s32 kind;
    s32 title;
} Ent;

typedef struct Item {
    s32 x0;
    s32 x4;
    u8 pad8[0x10];
} Item;

typedef struct List {
    u8 pad0[0x34];
    Item *rows;
    u8 pad38[0x18];
    s32 count;
    s32 selected;
    u8 pad58[0x20];
} List;

typedef struct State {
    u8 pad0[0x10];
    s32 flags;
    u8 pad14[0x680];
    Ent ents[66];
    List list;
    s32 level;
} State;

typedef struct Group {
    s32 title;
    s32 count;
    s32 goals[10];
    s32 needed;
} Group;

typedef struct Level {
    u8 pad0[4];
    s32 name;
    s32 text;
} Level;

typedef struct Inf {
    u8 pad0[0x14];
    s32 x14;
} Inf;

extern State challenge_menus[];
extern Group D_0030D038[];
extern Row level_progress[];
extern char D_0030B8D0[];
extern char D_0021F9E8[];
extern s32 D_002218C8;

extern s32 gui_context_current(void);
extern Level *func_0054A980(s32);
extern void func_004A1170(List *);
extern char *text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_text(s32, char *);
extern s32 func_0054AB78(s32);
extern void ui_list_insert_row(List *, Ent *, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 func_0054AB08(s32, s32);
extern Inf *func_0054A998(s32);
extern s32 func_004C7128(Ent *, s32);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 challenge_menu_row_color(Ent *, s32);
extern s32 gui_element_set_color(s32, s32);
extern s32 challenge_menu_default_row(void);
extern void ui_list_set_selected(List *, s32);

static inline s32 count(List *l)
{
    return l->count;
}

static inline Item *item(List *l, s32 n)
{
    s32 index = n - 1;

    if (index < 0) {
        index = l->selected;
        if (index < 0) {
            return 0;
        }
    }
    return &l->rows[index];
}

static inline void refresh(s32 which)
{
    challenge_menus[which].flags |= 2;
    challenge_menus[which].flags &= ~4;
}

static inline Goal *goal(s32 slot, s32 id)
{
    return (Goal *)(id * 12 + slot % 20 * 0x304 + (u8 *)level_progress);
}

static inline Goal *goal_of(Row *r, s32 id)
{
    return &r->goals[id];
}

static inline s32 is_new(Goal *g)
{
    s32 x = g->x8;
    x = (x >> 2) & 1;
    return x ^ 1;
}

static inline s32 is_shut(Goal *g)
{
    s32 x = g->x8;
    x = (x >> 1) & 1;
    return x ^ 1;
}

static inline s32 is_done(Goal *g)
{
    s32 x = g->x9;
    return x != 0;
}

static inline s32 is_fresh(Ent *e)
{
    s32 x = e->b2;
    return x != 0;
}

static inline s32 byte_at(u8 *p)
{
    s32 x = *p;
    return x;
}

typedef struct { u8 f; } Flag;

static inline s32 is_offered(Ent *e, s32 busy)
{
    Flag fresh;
    fresh.f = 0;
    if (busy) {
        fresh.f = is_fresh(e);
    }
    return fresh.f;
}

/* Fills the challenge list: a heading for each of the five sets that is open, then that set's
   open challenges with their state marks and icons; finally selects the default row. */
void challenge_menu_build_list(void)
{
    s32 context = gui_context_current();
    State *menu = &challenge_menus[context];
    Level *level = func_0054A980(1);
    s32 selected;

    if (level != 0) {
        s32 n = 0;
        s32 slot = 0;
        s32 i;
        Ent *e;
        s32 id;
        Item *it;

        func_004A1170(&menu->list);
        libc_sprintf(D_0030B8D0, D_0021F9E8, text_get(0x3008), text_get(level->name));
        gui_element_set_text(ui_id_offset(&D_002218C8, 0x2D), D_0030B8D0);
        gui_element_set_text(ui_id_offset(&D_002218C8, 0x1E), text_get(level->text));
        menu->level = func_0054AB78(1);
        for (i = 0; i < 5; i++) {
            Group *g = &D_0030D038[i];
            s32 valid, known, hidden;
            s32 x;

            id = g->goals[0];
            if (i == 0) {
                id = g->goals[2];
            }
            valid = id >= 8;
            x = goal_of(level_progress, id)->x8;
            known = x & 1;
            x >>= 1;
            x &= 1;
            hidden = x ^ 1;
            if (valid && known && !hidden) {
                s32 j;

                e = &menu->ents[n];
                n++;
                e->kind = 1;
                e->title = g->title;
                ui_list_insert_row(&menu->list, e, -1);
                it = item(&menu->list, count(&menu->list));
                gui_element_set_visible(ui_id_offset(&it->x4, 2), 0);
                {
                    s32 special = 0;

                    for (j = 0; j < g->count; j++) {
                        s32 known, hidden;
                        s32 done, open;
                        s32 x;

                        id = g->goals[j];
                        valid = id >= 8;
                        x = goal(slot, id)->x8;
                        known = x & 1;
                        x >>= 1;
                        x &= 1;
                        hidden = x ^ 1;
                        done = is_done(goal(slot, id));
                        open = is_done(goal(slot, g->needed));
                        if (valid && known && !hidden && (!done || open)) {
                            s32 busy;
                            s32 won;

                            e = &menu->ents[n];
                            n++;
                            ui_list_insert_row(&menu->list, e, -1);
                            busy = func_0054A998(func_0054AB08(menu->level, id))->x14 != 0;
                            if (busy && special == 0) {
                                special = e->kind = 1;
                                e->title = 0x3471;
                                e = &menu->ents[n];
                                n++;
                                ui_list_insert_row(&menu->list, e, -1);
                            }
                            it = item(&menu->list, count(&menu->list));
                            e->id = id;
                            /* The marks of the entry: done, new, shut. */
                        won = is_done(goal(menu->level - 1, id));
                            e->b1 = won;
                            e->b2 = is_new(goal(menu->level - 1, id));
                            e->b0 = is_shut(goal(menu->level - 1, id));
                            e->kind = 0;
                            if (won) goto on;
                            if (e->b2) goto on;
                            if (byte_at(&e->b0)) goto on;
                            if (busy) {
                                s32 icon;
                            on:
                                icon = func_004C7128(e, is_offered(e, busy));
                                if (icon != 0) {
                                    s32 *q = &it->x4;
                                    s32 t;

                                    gui_element_set_visible(ui_id_offset(q, 2), 1);
                                    gui_element_set_image_index(ui_id_offset(q, 2), icon);
                                    t = ui_id_offset(q, 2);
                                    gui_element_set_color(t, challenge_menu_row_color(e, 0));
                                } else {
                                    gui_element_set_visible(ui_id_offset(&it->x4, 2), 0);
                                }
                            } else {
                                gui_element_set_visible(ui_id_offset(&it->x4, 2), 0);
                            }
                        }
                    }
                }
            }
        }
    }
    selected = challenge_menu_default_row();
    ui_list_set_selected(&menu->list, selected);
    refresh(context);
}
