#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Item Item;

typedef struct VTable {
    u8 _p0[0x44];
    s32 (*f44)(Item *);
    u8 _p48[0x64 - 0x48];
    void (*f64)(Item *, u32);
    u8 _p68[0xE8 - 0x68];
    void (*fE8)(Item *, s32);
} VTable;

struct Item {
    u8 _p0[0x58];
    VTable *vt;
};

typedef struct Self {
    u8 _p0[0xB0];
    Item *items[0x60];
    s32 x230;
    u8 _p234[0x260 - 0x234];
    s32 x260[4];
    s32 x270;
    u8 x274;
} Self;

typedef struct Ctx {
    u8 _p0[0x118];
    s32 x118;
} Ctx;

extern Ctx *mp_menu_manager;

extern s32 func_L00_00764DD8(s32);
extern s32 func_L00_007647B0(s32);
extern s32 mp_screen_next_selectable(Self *, s32);
extern s32 func_L00_0071B850(Self *, s32);
extern s32 mp_screen_set_selection(Self *, s32, s32);
extern s32 func_L00_0071B550(Self *, s32);
extern void func_L00_0071BA48(Self *, u32);

/* Menu message handler: 5/6 store 0x2A in `mp_menu_manager`->x118, 7 toggles x260[x270], 1-4 move the cursor, others go to func_L00_0071B550. */
s32 func_L00_007627B8(Self *s, s32 msg)
{
    s32 old;
    s32 v;

    s->items[0]->vt->fE8(s->items[0], func_L00_00764DD8(s->x270));
    if (msg == 5 || msg == 6) {
        if (msg == 5) {
            s->x274 = 1;
            func_L00_007647B0(0xB9);
        } else {
            func_L00_007647B0(0xB8);
        }
        mp_menu_manager->x118 = 0x2A;
        return 1;
    }
    if (msg == 7) {
        func_L00_007647B0(0xB6);
        s->x260[s->x270] = !s->x260[s->x270];
        if (s->x260[s->x270] != 0) {
            s->items[s->x270 + 1]->vt->f64(s->items[s->x270 + 1], 0x70B6AB9E);
        } else {
            s->items[s->x270 + 1]->vt->f64(s->items[s->x270 + 1], 0x80404040);
        }
        return 1;
    }
    if (msg == 3 || msg == 1) {
        old = s->x270;
        mp_screen_set_selection(s, func_L00_0071B850(s, -1), 0);
        s->x270 = s->x230 - 1;
        if (s->x270 != old) {
            func_L00_007647B0(0xB7);
        }
        return 1;
    }
    if (msg == 4 || msg == 2) {
        old = s->x270;
        mp_screen_set_selection(s, mp_screen_next_selectable(s, -1), 0);
        s->x270 = s->x230 - 1;
        if (s->x270 != old) {
            func_L00_007647B0(0xB7);
        }
        return 1;
    }
    v = s->x230;
    if (v != -1) {
        func_L00_0071BA48(s, s->items[v]->vt->f44(s->items[v]));
    } else {
        func_L00_0071BA48(s, 0xFFFFFFFF);
    }
    return func_L00_0071B550(s, msg) != 0;
}
