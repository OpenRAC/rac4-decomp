#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct ArenaChallenge {
    u8 pad0[8];
    u8 x8;
    u8 pad9[3];
} ArenaChallenge;

typedef struct ArenaLevelRecord {
    ArenaChallenge e[64];
    u8 x300;
    u8 pad301[3];
} ArenaLevelRecord;

typedef struct CupEntry {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 pad3;
    s32 id;
    s32 done;
} CupEntry;

typedef struct Item {
    s32 x0;
    s32 x4;
    u8 pad8[0x10];
} Item;

typedef struct CupList {
    u8 pad0[0x34];
    Item *rows;
    u8 pad38[0x18];
    s32 count;
    s32 selected;
    u32 flags;
} CupList;

typedef struct Obj {
    u8 pad0[4];
    s32 x4;
    u8 pad8[0x1E4];
    CupList list;
    u8 pad248[0x10];
} Obj;

typedef struct Inf {
    u8 pad0[0x14];
    s32 x14;
} Inf;

extern Obj D_00311F18[];
extern CupEntry D_00312170[];
extern ArenaLevelRecord level_progress[];
extern s32 D_00222D20;
s32 D_0021F2A4 = 0;
u8 D_0021F2A8 = 0;
u8 D_0021F2A9 = 0;
u8 D_0021F2AA = 0;
u8 D_0021F2AB = 0;

static inline ArenaLevelRecord *row(s32 lv)
{
    return &level_progress[(lv - 1) % 20];
}

static inline void setfl(Obj *p)
{
    p->x4 = (p->x4 | 5) & ~2;
}

extern s32 func_00506BB8(void);
extern void func_004A1EA8(CupList *);
extern s32 func_004BFBC0(void);
extern s32 func_0054C070(s32, s32);
extern Inf *func_0054BF00(s32);
extern s32 func_004BFDA8(s32);
extern s32 func_004BFE48(s32);
extern s32 func_004BFDF8(s32);
extern s32 func_0045D348(void);
extern void func_004A2178(CupList *, CupEntry *, s32);
extern s32 func_004C1DE0(CupEntry *, s32);
extern s32 func_L00_0064C168(CupEntry *, s32);
extern s32 func_004A2798(s32 *, s32);
extern s32 func_00506000(s32, s32);
extern s32 func_L00_006A0DB8__pal(s32, s32);
extern s32 func_L00_006A0BE8(s32, s32);
extern s32 gui_text_box_set_options(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_shadow(u32, s32);
extern s32 func_005074A0(u32, s32, s32, f32);
extern void func_004A1F78(CupList *, s32);
extern s32 func_004C0140(void);

// Rebuilds the per-entry flags of D_00312170 (one 12-byte entry per arena slot, count = func_004BFBC0()),
// fills the list at D_00311F18[func_00506BB8()].list, then refreshes widget 0x13 of D_00222D20
// and restores the list selection from D_0021F2A4 / the pending flags D_0021F2A8..D_0021F2AB.
void func_L41_0056C970(void)
{
    Obj *screen;
    s32 count;
    s32 i;
    s32 f;

    i = 0;
    screen = &D_00311F18[func_00506BB8()];
    func_004A1EA8(&screen->list);
    count = func_004BFBC0();
    for (; i < count; i++) {
        s32 off = i * 12;
        s32 done = D_00312170[i].done;
        s32 id;
        s32 *pid = &D_00312170[i].id;

        id = *pid;

        if (done == 0) {
            CupEntry *e = &D_00312170[i];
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
            e->b2 = f;
            e->b1 = a;
            e->b0 = b;
            one = 1;
            if (id == one || id == 0x15) {
                s32 j;
                for (j = 0; j < 8; j++) {
                    Inf *p = func_0054BF00(func_0054C070(id, j));
                    s32 g = ((ArenaChallenge *)((id - 1) % 20 * 0x304 + j * 12 + (u8 *)level_progress))->x8;
                    if (((g >> 1) & 1) && p->x14 == 0 && !((g >> 2) & 1)) {
                        D_00312170[i].b2 = 1;
                        break;
                    }
                }
            }
        } else {
            CupEntry *e;
            s32 t;
            off += (s32)D_00312170;
            e = (CupEntry *)off;
            e->b0 = func_004BFDA8(id);
            e->b1 = func_004BFE48(id);
            if (*pid == 0 && (t = row(14)->x300, (t >> 3) & 1)) {
                e->b2 = 1;
            } else {
                D_00312170[i].b2 = func_004BFDF8(id);
            }
        }
        if (((id != 0xE || (row(14)->x300 & 1)) && (id != 0x22 || (row(34)->x300 & 1)))
            || func_0045D348() != 0) {
            CupList *l = &screen->list;
            CupEntry *e = &D_00312170[i];
            Item *it;
            s32 k;

            func_004A2178(l, e, -1);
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
    gui_text_box_set_options(func_004A2798(&D_00222D20, 0x13), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(func_004A2798(&D_00222D20, 0x13), 1);
    func_005074A0(func_004A2798(&D_00222D20, 0x13), 0xB4, 10, 0.00031f);
    if (D_0021F2A8 != 0) {
        if (D_0021F2A9 != 0) {
            D_0021F2A8 = 0;
            D_0021F2A9 = 0;
            func_004A1F78(&screen->list, D_0021F2A4);
        } else if (D_0021F2AA != 0) {
            func_004A1F78(&screen->list, func_004C0140());
            D_0021F2AA = 0;
        }
    } else {
        s32 v = func_004C0140();
        func_004A1F78(&screen->list, v);
    }
    if (D_0021F2AB != 0) {
        D_0021F2AB = 0;
        func_004A1F78(&screen->list, D_0021F2A4);
    }
    setfl(screen);
}
