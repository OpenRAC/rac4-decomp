#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct E12 {
    u8 pad0[8];
    u8 x8;
    u8 pad9[3];
} E12;

typedef struct Row {
    E12 e[64];
    u8 x300;
    u8 pad301[3];
} Row;

typedef struct Ent {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 pad3;
    s32 id;
    s32 done;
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
    u32 flags;
} List;

typedef struct Obj {
    u8 pad0[4];
    s32 x4;
    u8 pad8[0x1E4];
    List list;
    u8 pad248[0x10];
} Obj;

typedef struct Inf {
    u8 pad0[0x14];
    s32 x14;
} Inf;

extern Obj D_0030B158[];
extern Ent D_0030B3B0[];
extern Row level_progress[];
extern s32 D_00221860;
s32 D_0021F8F4 = 0;
u8 D_0021F8F8 = 0;
u8 D_0021F8F9 = 0;
u8 D_0021F8FA = 0;
u8 D_0021F8FB = 0;

static inline Row *row(s32 lv)
{
    return &level_progress[(lv - 1) % 20];
}

static inline void setfl(Obj *p)
{
    p->x4 = (p->x4 | 5) & ~2;
}

extern s32 func_005047B0(void);
extern void func_0049FE60(List *);
extern s32 func_004BDA88(void);
extern s32 func_00549798(s32, s32);
extern Inf *func_00549628(s32);
extern s32 func_004BDC70(s32);
extern s32 func_004BF020(s32);
extern s32 func_004BDCC0(s32);
extern s32 func_0045C1D0(void);
extern void func_004A0130(List *, Ent *, s32);
extern s32 func_004BFCA8(Ent *, s32);
extern s32 func_004BFCE8(Ent *, s32);
extern s32 func_004A0750(s32 *, s32);
extern s32 func_00503BF8(s32, s32);
extern s32 func_00504188(s32, s32);
extern s32 func_00503FB8(s32, s32);
extern s32 gui_text_box_set_options(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_00503CD0(u32, s32);
extern s32 func_00505098(u32, s32, s32, f32);
extern void func_0049FF30(List *, s32);
extern s32 func_004BE008(void);

// Rebuilds the per-entry flags of D_0030B3B0 (one 12-byte entry per arena slot, entry_count = func_004BDA88()),
// fills the list at D_0030B158[func_005047B0()].list, then refreshes widget 0x13 of D_00221860
// and restores the list selection from D_0021F8F4 / the pending flags D_0021F8F8..D_0021F8FB.
void func_FB_004BD568(void)
{
    Obj *screen;
    s32 entry_count;
    s32 i;
    s32 flag;

    i = 0;
    screen = &D_0030B158[func_005047B0()];
    func_0049FE60(&screen->list);
    entry_count = func_004BDA88();
    for (; i < entry_count; i++) {
        s32 off = i * 12;
        s32 done = D_0030B3B0[i].done;
        s32 id;
        s32 *pid = &D_0030B3B0[i].id;

        id = *pid;

        if (done == 0) {
            Ent *e = &D_0030B3B0[i];
            s32 a, b;
            s32 one;

            one = 0;

            b = row(id)->x300;
            b = ((b >> 1) & 1) ^ 1;
            a = row(id)->x300;
            a >>= 3;
            a &= 1;
            flag = row(id)->x300;
            flag >>= 2;
            flag &= 1;
            flag ^= 1;
            e->b2 = flag;
            e->b1 = a;
            e->b0 = b;
            one = 1;
            if (id == one || id == 0x15) {
                s32 j;
                for (j = 0; j < 8; j++) {
                    Inf *p = func_00549628(func_00549798(id, j));
                    s32 g = ((E12 *)((id - 1) % 20 * 0x304 + j * 12 + (u8 *)level_progress))->x8;
                    if (((g >> 1) & 1) && p->x14 == 0 && !((g >> 2) & 1)) {
                        D_0030B3B0[i].b2 = 1;
                        break;
                    }
                }
            }
        } else {
            Ent *e;
            s32 t;
            off += (s32)D_0030B3B0;
            e = (Ent *)off;
            e->b0 = func_004BDC70(id);
            e->b1 = func_004BF020(id);
            if (*pid == 0 && (t = row(14)->x300, (t >> 3) & 1)) {
                e->b2 = 1;
            } else {
                D_0030B3B0[i].b2 = func_004BDCC0(id);
            }
        }
        if (((id != 0xE || (row(14)->x300 & 1)) && (id != 0x22 || (row(34)->x300 & 1)))
            || func_0045C1D0() != 0) {
            List *l = &screen->list;
            Ent *e = &D_0030B3B0[i];
            Item *it;
            s32 k;

            func_004A0130(l, e, -1);
            k = l->count - 1;
            if (k < 0 && (k = l->selected) < 0) {
                it = 0;
            } else {
                it = &l->rows[k];
            }
            if (e->b0) goto on;
            if (e->b1) goto on;
            if (e->b2) {
                s32 h;
            on:
                h = func_004BFCA8(e, 0);
                if (h != 0) {
                    s32 *q = &it->x4;
                    s32 t;
                    func_00503BF8(func_004A0750(q, 2), 1);
                    func_00504188(func_004A0750(q, 2), h);
                    t = func_004A0750(q, 2);
                    func_00503FB8(t, func_004BFCE8(e, 0));
                } else {
                    func_00503BF8(func_004A0750(&it->x4, 2), 0);
                }
            } else {
                func_00503BF8(func_004A0750(&it->x4, 2), 0);
            }
        }
    }
    gui_text_box_set_options(func_004A0750(&D_00221860, 0x13), 1, 1, 1, 0, 0, 0, 0, 0);
    func_00503CD0(func_004A0750(&D_00221860, 0x13), 1);
    func_00505098(func_004A0750(&D_00221860, 0x13), 0xB4, 10, 0.00031f);
    if (D_0021F8F8 != 0) {
        if (D_0021F8F9 != 0) {
            D_0021F8F8 = 0;
            D_0021F8F9 = 0;
            func_0049FF30(&screen->list, D_0021F8F4);
        } else if (D_0021F8FA != 0) {
            func_0049FF30(&screen->list, func_004BE008());
            D_0021F8FA = 0;
        }
    } else {
        s32 v = func_004BE008();
        func_0049FF30(&screen->list, v);
    }
    if (D_0021F8FB != 0) {
        D_0021F8FB = 0;
        func_0049FF30(&screen->list, D_0021F8F4);
    }
    setfl(screen);
}
