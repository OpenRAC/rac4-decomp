#include "common.h"
/* PAL level 00 pointer; the pointed-to layout remains unclassified. */
extern void *D_002233A4;

typedef struct Type1 PalMultiplayerMenu;

extern struct Context *D_00220DD4;

void func_L00_0071F2E0(PalMultiplayerMenu *menu);
void func_L00_0071FCE8(s32 menu);
void func_L00_0071FD20(void *menu, s32 message, s32 mode, s32 flags, u32 extra);
s32 func_L00_00773AF8(u8 *state, s32 id, char *name, s32 mode, s32 arg4, s32 arg5, s32 arg6);

typedef struct PalMenuItem PalMenuItem;

typedef struct {
    u8 pad00[0x10];
    void (*f10)(PalMenuItem *);
    u8 pad14[8];
    void (*f1C)(PalMenuItem *);
    void (*f20)(PalMenuItem *, s32, s32);
} PalMenuItemMethods;

struct PalMenuItem {
    u8 pad00[4];
    s32 f4;
    u8 pad08[0x50];
    PalMenuItemMethods *f58;
};

typedef struct {
    PalMenuItemMethods base;
    u8 pad24[0x80 - 0x24];
    void (*setItems)(PalMenuItem *, s32, void *);
    u8 pad84[0x10];
    s32 (*getCount)(PalMenuItem *);
    u8 pad98[0xC];
    void (*setValue)(PalMenuItem *, s32);
    s32 (*getValue)(PalMenuItem *);
} PalMenuListMethods;

static inline PalMenuListMethods *palMenuListMethods(PalMenuItem *item)
{
    return (PalMenuListMethods *)item->f58;
}

struct Type1 {
    u8 pad00[0xC];
    PalMenuItem *fC;
    u8 pad10[0xAC - 0x10];
    s32 fAC;
    PalMenuItem *fB0[(0x230 - 0xB0) / 4];
    s32 f230;
    u8 pad234[4];
    u32 f238;
    s32 f23C;
    s32 f240;
};

void func_L00_0071F230(PalMultiplayerMenu *menu);
s32 func_L00_0071F750(PalMultiplayerMenu *menu, s32 index, s32 reason);

typedef struct {
    PalMenuItemMethods base;
    /* The PAL list tables use 00714718 here, which returns the previous state. */
    s32 (*mode)(PalMenuItem *, s32, s32);
} ModeMethods;

typedef struct {
    PalMenuListMethods list;
    u8 padAC[0x74];
    f32 (*scale)(PalMenuItem *);
} ScaleMethods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 p244[0x1c];
    u8 active;
    s32 version;
    s32 count;
    s32 ids[66];
    char *names[0];
} Menu;

typedef struct {
    u8 p[0x1c];
    s32 id;
    char name[0];
} Entry;

typedef struct {
    s32 pad, count;
    Entry **entries;
} Group;

typedef struct {
    u8 p[0x34];
    s32 id;
    u8 p38[0x398];
    u8 ready;
    s32 index;
    u8 busy;
    u8 p3d9[7];
    s32 version, pad;
    Group groups[0];
} Data;

typedef struct {
    u8 pad[0x3c];
    Data *data;
} State;

extern char D_L00_003C3460[][80];
extern char D_00220E90[];
extern void func_L00_007698F0(s32);
extern s32 func_0011AB04(const char *);
extern void func_L00_005C17B0(s32, s32, s32);
extern f32 func_L00_0069C148(s32);
extern void func_L00_00764F88(char *, const char *, s32, f32, f32, f32);
extern const char *func_0045E038(s32 id);

/* Refresh the group list, keeping the local entry first and restoring the selection. */
void func_L00_00724E70(Menu *m)
{
    Data *d = ((State *)D_002233A4)->data;
    Group *g = NULL;
    s32 i, j, n, selected, old, index, available;
    Entry *e;

    if (d->ready && d->index >= 0)
        g = &d->groups[d->index];
    if (m->active && !d->busy) {
        m->version = d->version;
        func_L00_007698F0((s32)d);
        m->active = 0;
    }
    if (!g || d->version == m->version)
        return;
    m->version = d->version;
    old = -1;
    available = g->count;
    m->count = available <= 64 ? available : 64;

    index = palMenuListMethods(m->menu.fB0[3])->getValue(m->menu.fB0[3]);
    if (index != -1)
        old = m->ids[index];

    m->ids[0] = d->id;
    n = 1;
    selected = 0;
    for (i = 0; i < m->count; i++) {
        e = g->entries[i];
        if (e->id == m->ids[0])
            m->names[0] = e->name;
        else {
            m->names[n] = e->name;
            m->ids[n++] = e->id;
        }
        if (old == e->id)
            selected = n;
    }

    if (m->count > 0) {
        for (j = 0; j < m->count; j++) {
            if (m->names[j]) {
                func_L00_005C17B0((s32)D_L00_003C3460[j], (s32)m->names[j], func_0011AB04(m->names[j]));
                func_L00_00764F88(m->names[j], D_L00_003C3460[j], 0, ((ScaleMethods *)m->menu.fB0[3]->f58)->scale(m->menu.fB0[3]),
                                  func_L00_0069C148(m->menu.f240 | 0x31), 0.95f);
            }
        }
        ((ModeMethods *)m->menu.fB0[3]->f58)->mode(m->menu.fB0[3], 4, 0);
        palMenuListMethods(m->menu.fB0[3])->setItems(m->menu.fB0[3], m->count, m->names);
        palMenuListMethods(m->menu.fB0[3])->setValue(m->menu.fB0[3], selected);
    } else {
        char *empty[] = {D_00220E90, (char *)func_0045E038(0x101b)};
        ((ModeMethods *)m->menu.fB0[3]->f58)->mode(m->menu.fB0[3], 3, 0);
        palMenuListMethods(m->menu.fB0[3])->setItems(m->menu.fB0[3], 2, empty);
        palMenuListMethods(m->menu.fB0[3])->setValue(m->menu.fB0[3], selected);
    }
}
