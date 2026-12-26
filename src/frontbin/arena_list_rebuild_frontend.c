#include "common.h"
#include "names/frontbin.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct ChallengeProgress {
    u8 pad0[8];
    u8 x8;
    u8 pad9[3];
} ChallengeProgress;

typedef struct LevelProgress {
    ChallengeProgress e[64];
    u8 x300;
    u8 pad301[3];
} LevelProgress;

typedef struct ArenaEntry {
    u8 b0;
    u8 is_completed;
    u8 b2;
    u8 pad3;
    s32 id;
    s32 done;
} ArenaEntry;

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

typedef struct ArenaScreen {
    u8 pad0[4];
    s32 x4;
    u8 pad8[0x1E4];
    List list;
    u8 pad248[0x10];
} ArenaScreen;

typedef struct Inf {
    u8 pad0[0x14];
    s32 x14;
} Inf;

extern ArenaScreen frontend_arena_menus[];
extern ArenaEntry frontend_arena_entries[];
extern LevelProgress level_progress[];
extern s32 D_00221860;
s32 arena_list_saved_selection = 0;
u8 arena_list_keep_selection = 0;
u8 arena_list_restore_saved_pending = 0;
u8 arena_list_restore_default_pending = 0;
u8 arena_list_force_saved_pending = 0;

static inline LevelProgress *row(s32 lv)
{
    return &level_progress[(lv - 1) % 20];
}

static inline void setfl(ArenaScreen *p)
{
    p->x4 = (p->x4 | 5) & ~2;
}

extern s32 func_005047B0(void);
extern void func_0049FE60(List *);
extern s32 func_004BDA88(void);
extern s32 func_00549798(s32, s32);
extern Inf *func_00549628(s32);
extern s32 func_004BDC70(s32);
extern s32 cup_is_completed(s32);
extern s32 func_004BDCC0(s32);
extern s32 func_0045C1D0(void);
extern void func_004A0130(List *, ArenaEntry *, s32);
extern s32 func_004BFCA8(ArenaEntry *, s32);
extern s32 func_004BFCE8(ArenaEntry *, s32);
extern s32 func_004A0750(s32 *, s32);
extern s32 func_00503BF8(s32, s32);
extern s32 func_00504188(s32, s32);
extern s32 func_00503FB8(s32, s32);
extern s32 gui_text_box_set_options(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_00503CD0(u32, s32);
extern s32 func_00505098(u32, s32, s32, f32);
extern void func_0049FF30(List *, s32);
extern s32 func_004BE008(void);

// Rebuilds the per-entry flags of `frontend_arena_entries` (one 12-byte entry per arena slot, entry_count = func_004BDA88()),
// fills the list at `frontend_arena_menus`[func_005047B0()].list, then refreshes widget 0x13 of D_00221860
// and restores the list selection from `arena_list_saved_selection` / the pending flags `arena_list_keep_selection`..`arena_list_force_saved_pending`.
void arena_list_rebuild_frontend(void)
{
    ArenaScreen *screen;
    s32 entry_count;
    s32 i;
    s32 flag;

    i = 0;
    screen = &frontend_arena_menus[func_005047B0()];
    func_0049FE60(&screen->list);
    entry_count = func_004BDA88();
    for (; i < entry_count; i++) {
        s32 off = i * 12;
        s32 done = frontend_arena_entries[i].done;
        s32 id;
        s32 *pid = &frontend_arena_entries[i].id;

        id = *pid;

        if (done == 0) {
            ArenaEntry *e = &frontend_arena_entries[i];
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
            e->is_completed = a;
            e->b0 = b;
            one = 1;
            if (id == one || id == 0x15) {
                s32 j;
                for (j = 0; j < 8; j++) {
                    Inf *p = func_00549628(func_00549798(id, j));
                    s32 g = ((ChallengeProgress *)((id - 1) % 20 * 0x304 + j * 12 + (u8 *)level_progress))->x8;
                    if (((g >> 1) & 1) && p->x14 == 0 && !((g >> 2) & 1)) {
                        frontend_arena_entries[i].b2 = 1;
                        break;
                    }
                }
            }
        } else {
            ArenaEntry *e;
            s32 t;
            off += (s32)frontend_arena_entries;
            e = (ArenaEntry *)off;
            e->b0 = func_004BDC70(id);
            e->is_completed = cup_is_completed(id);
            if (*pid == 0 && (t = row(14)->x300, (t >> 3) & 1)) {
                e->b2 = 1;
            } else {
                frontend_arena_entries[i].b2 = func_004BDCC0(id);
            }
        }
        if (((id != 0xE || (row(14)->x300 & 1)) && (id != 0x22 || (row(34)->x300 & 1)))
            || func_0045C1D0() != 0) {
            List *l = &screen->list;
            ArenaEntry *e = &frontend_arena_entries[i];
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
            if (e->is_completed) goto on;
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
    if (arena_list_keep_selection != 0) {
        if (arena_list_restore_saved_pending != 0) {
            arena_list_keep_selection = 0;
            arena_list_restore_saved_pending = 0;
            func_0049FF30(&screen->list, arena_list_saved_selection);
        } else if (arena_list_restore_default_pending != 0) {
            func_0049FF30(&screen->list, func_004BE008());
            arena_list_restore_default_pending = 0;
        }
    } else {
        s32 v = func_004BE008();
        func_0049FF30(&screen->list, v);
    }
    if (arena_list_force_saved_pending != 0) {
        arena_list_force_saved_pending = 0;
        func_0049FF30(&screen->list, arena_list_saved_selection);
    }
    setfl(screen);
}
