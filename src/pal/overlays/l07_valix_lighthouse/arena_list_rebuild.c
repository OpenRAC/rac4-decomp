#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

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
    u8 is_locked;
    u8 is_completed;
    u8 is_new;
    u8 pad3;
    s32 id;
    s32 is_cup;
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

extern Obj D_0032FCD8[];
extern Ent D_0032FF30[];
extern Row level_progress[];
extern s32 D_00222B20;
s32 D_0021F2A4 = 0;
u8 D_0021F2A8 = 0;
u8 D_0021F2A9 = 0;
u8 D_0021F2AA = 0;
u8 D_0021F2AB = 0;

static inline Row *row(s32 lv)
{
    return &level_progress[(lv - 1) % 20];
}

static inline void setfl(Obj *p)
{
    p->x4 = (p->x4 | 5) & ~2;
}

extern s32 func_00506BB8(void);
extern void func_004A1EA8(List *);
extern s32 func_004BFBC0(void);
extern s32 func_0054C070(s32, s32);
extern Inf *func_0054BF00(s32);
extern s32 func_004BFDA8(s32);
extern s32 func_004BFE48(s32);
extern s32 func_004BFDF8(s32);
extern s32 func_0045D348(void);
extern void func_004A2178(List *, Ent *, s32);
extern s32 func_004C1DE0(Ent *, s32);
extern s32 func_L00_0064C168(Ent *, s32);
extern s32 func_004A2798(s32 *, s32);
extern s32 func_00506000(s32, s32);
extern s32 func_L00_006A0DB8__pal(s32, s32);
extern s32 func_L00_006A0BE8(s32, s32);
extern s32 gui_text_box_set_options(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_shadow(u32, s32);
extern s32 func_005074A0(u32, s32, s32, f32);
extern void func_004A1F78(List *, s32);
extern s32 func_004C0140(void);

// Rebuilds the per-entry flags of D_0032FF30 (one 12-byte entry per arena slot, entry_count = func_004BFBC0()),
// fills the list at D_0032FCD8[func_00506BB8()].list, then refreshes widget 0x13 of D_00222B20
// and restores the list selection from D_0021F2A4 / the pending flags D_0021F2A8..D_0021F2AB.
void arena_list_rebuild(void)
{
    Obj *context;
    s32 entry_count;
    s32 i;
    s32 f;

    i = 0;
    context = &D_0032FCD8[func_00506BB8()];
    func_004A1EA8(&context->list);
    entry_count = func_004BFBC0();
    for (; i < entry_count; i++) {
        s32 off = i * 12;
        s32 done = D_0032FF30[i].is_cup;
        s32 id;
        s32 *pid = &D_0032FF30[i].id;

        id = *pid;

        if (done == 0) {
            Ent *e = &D_0032FF30[i];
            s32 a, b;
            s32 one;

            one = 0;

            b = row(id)->x300;
            b = ((b >> 1) & 1) ^ 1;
            a = row(id)->x300;
            a >>= 3;
            a &= 1;
            f = row(id)->x300;
            f >>= 2;
            f &= 1;
            f ^= 1;
            e->is_new = f;
            e->is_completed = a;
            e->is_locked = b;
            one = 1;
            if (id == one || id == 0x15) {
                s32 j;
                for (j = 0; j < 8; j++) {
                    Inf *p = func_0054BF00(func_0054C070(id, j));
                    s32 g = ((E12 *)((id - 1) % 20 * 0x304 + j * 12 + (u8 *)level_progress))->x8;
                    if (((g >> 1) & 1) && p->x14 == 0 && !((g >> 2) & 1)) {
                        D_0032FF30[i].is_new = 1;
                        break;
                    }
                }
            }
        } else {
            Ent *e;
            s32 t;
            off += (s32)D_0032FF30;
            e = (Ent *)off;
            e->is_locked = func_004BFDA8(id);
            e->is_completed = func_004BFE48(id);
            if (*pid == 0 && (t = row(14)->x300, (t >> 3) & 1)) {
                e->is_new = 1;
            } else {
                D_0032FF30[i].is_new = func_004BFDF8(id);
            }
        }
        if (((id != 0xE || (row(14)->x300 & 1)) && (id != 0x22 || (row(34)->x300 & 1)))
            || func_0045D348() != 0) {
            List *l = &context->list;
            Ent *e = &D_0032FF30[i];
            Item *it;
            s32 k;

            func_004A2178(l, e, -1);
            k = l->count - 1;
            if (k < 0 && (k = l->selected) < 0) {
                it = 0;
            } else {
                it = &l->rows[k];
            }
            if (e->is_locked) goto on;
            if (e->is_completed) goto on;
            if (e->is_new) {
                s32 h;
            on:
                h = func_004C1DE0(e, 0);
                if (h != 0) {
                    s32 *q = &it->x4;
                    s32 t;
                    func_00506000(func_004A2798(q, 2), 1);
                    func_L00_006A0DB8__pal(func_004A2798(q, 2), h);
                    t = func_004A2798(q, 2);
                    func_L00_006A0BE8(t, func_L00_0064C168(e, 0));
                } else {
                    func_00506000(func_004A2798(&it->x4, 2), 0);
                }
            } else {
                func_00506000(func_004A2798(&it->x4, 2), 0);
            }
        }
    }
    gui_text_box_set_options(func_004A2798(&D_00222B20, 0x13), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(func_004A2798(&D_00222B20, 0x13), 1);
    func_005074A0(func_004A2798(&D_00222B20, 0x13), 0xB4, 10, 0.00031f);
    if (D_0021F2A8 != 0) {
        if (D_0021F2A9 != 0) {
            D_0021F2A8 = 0;
            D_0021F2A9 = 0;
            func_004A1F78(&context->list, D_0021F2A4);
        } else if (D_0021F2AA != 0) {
            func_004A1F78(&context->list, func_004C0140());
            D_0021F2AA = 0;
        }
    } else {
        s32 v = func_004C0140();
        func_004A1F78(&context->list, v);
    }
    if (D_0021F2AB != 0) {
        D_0021F2AB = 0;
        func_004A1F78(&context->list, D_0021F2A4);
    }
    setfl(context);
}
