#include "common.h"

typedef struct {
    s32 text;
    u16 flags;
    s16 next;
    s16 type;
    s16 arg;
    s16 yes;
    s16 no;
    u16 flags2;
    u8 pad12[0x1C - 0x12];
} Entry;

typedef struct {
    u8 pad0[4];
    s16 prev;
    u8 pad6[2];
    u8 sound;
    u8 pad9[0x36 - 9];
    s16 cur;
    s32 time;
    Entry *entries;
} Menu;

typedef struct {
    u8 pad0[8];
    void *owner;
    Menu *menu;
    u8 pad10[4];
    s32 text;
} Talk;

typedef struct {
    char *s[6];
} Names;

extern s32 D_0021DDB8[1];
extern Talk D_23EE00;
extern s32 D_23EE14[];
extern Names D_003D0FE0;
extern char D_0021F390[];
extern char D_0021F380[];
extern u8 D_00171DF5[];
extern u8 D_00171D08[];
extern u8 D_00171D20[];
extern s32 D_00171B40[];

extern void func_0047F568(s32, s32, s32, s32, s32);
extern char *func_0045E038(s32);
extern char *func_0011A9EC();
extern char *func_00122160();
extern u8 *func_00548D28(s32, s32);
extern s32 func_0011D920();

static inline s32 entry_check(Entry *e) {
    s32 r;

    switch (e->type) {
    case 1:
        r = *(s32 *)(func_00548D28(e->arg, 0) + 0x50);
        return !(D_00171B40[0] < r);
    case 2:
        return D_00171D08[e->arg] != 0;
    case 3:
        r = 0;
        if (D_00171D08[e->arg] != 0) {
            r = D_00171D20[e->arg] == 0;
        }
        return r;
    }
    return 0;
}

void func_0048F4C0(void *owner, Menu *m, s32 enter) {
    char buf[0x100];
    Names names;
    char num[0x20];
    Entry *e;
    Entry *entries;
    s16 cur;
    s16 type;
    s32 ok;
    s32 next;
    char *p;
    s32 v;

    cur = m->cur;
    entries = m->entries;
    e = &entries[cur];
    if (entries == NULL) {
        return;
    }
    if (enter != 0) {
        m->prev = m->cur;
        m->time = D_0021DDB8[0];
        if (cur != e->next) {
            u16 f = e->flags2;
            Entry *n = &entries[e->next];
            m->cur = e->next;
            e = n;
            m->sound = e->flags2 & 1;
            if (f & 4) {
                D_23EE00.owner = owner;
                D_23EE00.menu = m;
                if (e->flags & 0x4000) {
                    func_0047F568(1, 1, 0, (s16)(e->flags ^ 0x4000), 0);
                } else {
                    func_0047F568(2, 1, (s16)e->flags, 0, 0);
                }
            }
        }
    }
    if (m->cur == -1) {
        return;
    }
    D_23EE14[0] = e->text;
    type = e->type;
    if (type == 6) {
        names = D_003D0FE0;
        func_0011A9EC(0x70000000, func_0045E038(e->text));
        p = func_00122160(0x70000000, D_0021F390);
        if (p != NULL) {
            p[1] = 's';
        }
        v = *(s32 *)(func_00548D28(e->arg, 0) + 0x64);
        func_0011D920(num, D_0021F380, v / 1000, names.s[D_00171DF5[0] % 6], v % 1000);
        func_0011D920(buf, 0x70000000, num);
    } else {
        func_0011D920(buf, func_0045E038(e->text));
    }
    if (e->type == 0) {
        return;
    }
    ok = entry_check(e);
    next = ok ? e->yes : e->no;
    if (next == m->cur) {
        return;
    }
    m->cur = next;
    m->time = D_0021DDB8[0];
    e = &m->entries[next];
    m->sound = e->flags2 & 1;
    func_0048F4C0(owner, m, 0);
}
