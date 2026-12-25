#include "common.h"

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

extern State D_0030B9D8[];
extern Group D_0030D038[];
extern Row D_001F87F0[];
extern char D_0030B8D0[];
extern char D_0021F9E8[];
extern s32 D_002218C8;

extern s32 func_00505B20(void);
extern Level *func_0054A980(s32);
extern void func_004A1170(List *);
extern char *func_0045E038(s32);
extern s32 func_0011D920(char *, char *, ...);
extern s32 func_004A1A60(s32 *, s32);
extern s32 func_00505238(s32, char *);
extern s32 func_0054AB78(s32);
extern void func_004A1440(List *, Ent *, s32);
extern s32 func_00504F68(s32, s32);
extern s32 func_0054AB08(s32, s32);
extern Inf *func_0054A998(s32);
extern s32 func_004C7128(Ent *, s32);
extern s32 func_005054F8(s32, s32);
extern s32 func_004C70C0(Ent *, s32);
extern s32 func_00505328(s32, s32);
extern s32 func_004C6768(void);
extern void func_004A1240(List *, s32);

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
    D_0030B9D8[which].flags |= 2;
    D_0030B9D8[which].flags &= ~4;
}

static inline Goal *goal(s32 slot, s32 id)
{
    return (Goal *)(id * 12 + slot % 20 * 0x304 + (u8 *)D_001F87F0);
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

/* Fill the challenge list of the current menu state: a title line for each of the five groups that is
 * open, then the group's open entries with their marks and icons; at the end the current one is selected. */
void func_004C61B8(void)
{
    s32 which = func_00505B20();
    State *p = &D_0030B9D8[which];
    Level *level = func_0054A980(1);
    s32 selected;

    if (level != 0) {
        s32 n = 0;
        s32 slot = 0;
        s32 i;
        Ent *e;
        s32 id;
        Item *it;

        func_004A1170(&p->list);
        func_0011D920(D_0030B8D0, D_0021F9E8, func_0045E038(0x3008), func_0045E038(level->name));
        func_00505238(func_004A1A60(&D_002218C8, 0x2D), D_0030B8D0);
        func_00505238(func_004A1A60(&D_002218C8, 0x1E), func_0045E038(level->text));
        p->level = func_0054AB78(1);
        for (i = 0; i < 5; i++) {
            Group *g = &D_0030D038[i];
            s32 valid, known, hidden;
            s32 x;

            id = g->goals[0];
            if (i == 0) {
                id = g->goals[2];
            }
            valid = id >= 8;
            x = goal_of(D_001F87F0, id)->x8;
            known = x & 1;
            x >>= 1;
            x &= 1;
            hidden = x ^ 1;
            if (valid && known && !hidden) {
                s32 j;

                e = &p->ents[n];
                n++;
                e->kind = 1;
                e->title = g->title;
                func_004A1440(&p->list, e, -1);
                it = item(&p->list, count(&p->list));
                func_00504F68(func_004A1A60(&it->x4, 2), 0);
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

                            e = &p->ents[n];
                            n++;
                            func_004A1440(&p->list, e, -1);
                            busy = func_0054A998(func_0054AB08(p->level, id))->x14 != 0;
                            if (busy && special == 0) {
                                special = e->kind = 1;
                                e->title = 0x3471;
                                e = &p->ents[n];
                                n++;
                                func_004A1440(&p->list, e, -1);
                            }
                            it = item(&p->list, count(&p->list));
                            e->id = id;
                            /* The marks of the entry: done, new, shut. */
                        won = is_done(goal(p->level - 1, id));
                            e->b1 = won;
                            e->b2 = is_new(goal(p->level - 1, id));
                            e->b0 = is_shut(goal(p->level - 1, id));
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

                                    func_00504F68(func_004A1A60(q, 2), 1);
                                    func_005054F8(func_004A1A60(q, 2), icon);
                                    t = func_004A1A60(q, 2);
                                    func_00505328(t, func_004C70C0(e, 0));
                                } else {
                                    func_00504F68(func_004A1A60(&it->x4, 2), 0);
                                }
                            } else {
                                func_00504F68(func_004A1A60(&it->x4, 2), 0);
                            }
                        }
                    }
                }
            }
        }
    }
    selected = func_004C6768();
    func_004A1240(&p->list, selected);
    refresh(which);
}
