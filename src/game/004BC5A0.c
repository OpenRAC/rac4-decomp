/* cflags: -fno-gcse */
#include "common.h"

typedef struct E12 {
    u8 pad0[8];
    u8 x8;
    u8 x9;
    u8 padA[2];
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
    s32 name;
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
    u8 pad5C[0x10];
} List;

typedef struct Obj {
    u8 pad0[4];
    s32 x4;
    u8 pad8[0x4C0];
    List list;
} Obj;

typedef struct Info {
    s32 x0;
    s32 x4;
    s32 x8;
} Info;

typedef struct Inf {
    u8 pad0[0x14];
    s32 x14;
} Inf;

extern Obj D_0030A6F0[];
extern Ent D_0030AC28[];
extern Row D_001F87F0[];
extern char D_0030A660[];
extern char D_0021F900[];
extern s32 D_00221820;
extern s32 D_0021F930;
extern u8 D_0021F939;
extern u8 D_0021F93A;

extern s32 func_00505B20(void);
extern s32 func_0054A9D0(void);
extern Info *func_0054A980(s32);
extern void func_004A1170(List *);
extern const char *func_0045E038(s32);
extern s32 func_0011D920(char *, const char *, ...);
extern s32 func_004A1A60(s32 *, s32);
extern s32 func_00505238(u32, const char *);
extern s32 func_0054AB78(s32);
extern s32 func_0054AAD8(s32);
extern s32 func_0054AA58(s32);
extern s32 func_0046AAC0(s32, s32);
extern void func_004A1440(List *, Ent *, s32);
extern s32 func_0054AB08(s32, s32);
extern Inf *func_0054A998(s32);
extern s32 func_004BD078(Ent *, s32);
extern void func_00504F68(s32, s32);
extern s32 func_005054F8(s32, s32);
extern s32 func_004BD0B8(Ent *, s32);
extern s32 func_00505328(s32, u32);
extern s32 func_004BC970(void);
extern void func_004A1240(List *, s32);

static inline u8 locked_new(Ent *e, s32 locked)
{
    s64 is_new = 0;

    if (locked) {
        is_new = e->b2 != 0;
    }
    return is_new;
}

static inline void set_flags(Obj *p)
{
    p->x4 = (p->x4 | 1) & ~2;
}

/* Fills the current menu's list for the selected entry: sets the two heading widgets, adds a row for
 * each available item (with a separator before the first locked one) and selects a row. */
void func_004BC5A0(void)
{
    Obj *o;
    List *list;
    Info *info;
    s32 id;
    s32 group;
    s32 n;
    s32 i;
    s32 rows;
    s32 shown;

    o = &D_0030A6F0[func_00505B20()];
    if (D_0021F939 != 0) {
        id = D_0021F930;
    } else {
        id = func_0054A9D0();
        D_0021F930 = id;
        D_0021F93A = 1;
    }
    list = &o->list;
    info = func_0054A980(id);
    if (info != 0) {
        func_004A1170(list);
        rows = 0;
        shown = 0;
        func_0011D920(D_0030A660, D_0021F900, func_0045E038(0x3008), func_0045E038(info->x4));
        func_00505238(func_004A1A60(&D_00221820, 0x2D), D_0030A660);
        func_00505238(func_004A1A60(&D_00221820, 0x1E), func_0045E038(info->x8));
        group = func_0054AB78(id);
        n = func_0054AA58(func_0054AAD8(group));
        for (i = 0; i < n; i++) {
            s32 last = group - 1;
            List *l = &o->list;

            if (func_0046AAC0(group, i) != 0) {
                Ent *e = &D_0030AC28[rows];
                Item *it;
                E12 *src;
                s32 k;
                s32 locked;
                s32 f;
                s32 v;
                s32 g;

                func_004A1440(list, e, -1);
                rows++;
                locked = func_0054A998(func_0054AB08(group, i))->x14 != 0;
                if (locked && shown == 0) {
                    e->done = 1;
                    e->name = 0x3471;
                    e = &D_0030AC28[rows];
                    rows++;
                    shown = 1;
                    func_004A1440(list, e, -1);
                }
                k = l->count - 1;
                if (k < 0 && (k = list->selected) < 0) {
                    it = 0;
                } else {
                    it = &list->rows[k];
                }
                src = (E12 *)(i * 12 + last % 20 * 0x304 + (u8 *)D_001F87F0);
                e->b1 = src->x9 != 0;
                v = src->x8;
                e->id = i;
                f = ((v >> 2) & 1) ^ 1;
                e->b2 = f;
                v = src->x8;
                e->done = 0;
                g = ((v >> 1) & 1) ^ 1;
                e->b0 = g;
                if (e->b1) {
                    goto on;
                }
                if (e->b2) {
                    goto on;
                }
                if (e->b0 || locked) {
                    s32 h;
                    s32 t;
                on:
                    h = func_004BD078(e, locked_new(e, locked));
                    if (h != 0) {
                        s32 *q = &it->x4;

                        func_00504F68(func_004A1A60(q, 2), 1);
                        func_005054F8(func_004A1A60(q, 2), h);
                        t = func_004A1A60(q, 2);
                        func_00505328(t, func_004BD0B8(e, 0));
                    } else {
                        func_00504F68(func_004A1A60(&it->x4, 2), 0);
                    }
                } else {
                    func_00504F68(func_004A1A60(&it->x4, 2), 0);
                }
            }
        }
    }
    func_004A1240(list, func_004BC970());
    set_flags(o);
}
