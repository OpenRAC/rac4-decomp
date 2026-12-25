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
    void (*fE8)(Item *, void *);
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
    u8 x260[0x14];
    s32 x274;
    u8 x278;
} Self;

typedef struct Ctx {
    u8 _p0[0x118];
    s32 x118;
} Ctx;

extern Ctx *mp_menu_manager;

extern void *func_L00_00764CF0(s32);
extern s32 func_L00_00764D58(s32);
extern s32 func_L00_007647B0(s32);
extern s32 mp_screen_set_selection(Self *, s32, s32);
extern s32 func_L00_0071B550(Self *, s32);
extern void func_L00_0071BA48(Self *, u32);

/* Grid menu handler: msg 5/6 leave, 7 toggles the selected slot and recolours the 8 items, 3/4/1/2 move the cursor, others go to func_L00_0071B550. */
s32 func_L00_007631D8(Self *s, s32 msg)
{
    s32 i;
    s32 v;

    s->items[0]->vt->fE8(s->items[0], func_L00_00764CF0(s->x274));
    if (msg == 5 || msg == 6) {
        if (msg == 5) {
            s->x278 = 1;
        }
        func_L00_007647B0(0xB4);
        mp_menu_manager->x118 = 0x2A;
        return 1;
    }
    if (msg == 7) {
        func_L00_007647B0(0xB2);
        s->x260[func_L00_00764D58(s->x274)] = s->x260[func_L00_00764D58(s->x274)] ^ 1;
        for (i = 0; i < 8; i++) {
            if (s->x260[func_L00_00764D58(i)] != 0) {
                s->items[i + 1]->vt->f64(s->items[i + 1], 0x70B6AB9E);
            } else {
                s->items[i + 1]->vt->f64(s->items[i + 1], 0x80404040);
            }
        }
        return 1;
    }
    if (msg == 3) {
        if (s->x274 == 0) {
            s->x274 = 3;
        } else if (s->x274 == 4) {
            s->x274 = 7;
        } else {
            s->x274 = s->x274 - 1;
        }
        mp_screen_set_selection(s, s->x274 + 1, 0);
        func_L00_007647B0(0xB3);
        return 1;
    }
    if (msg == 4) {
        if (s->x274 == 3) {
            s->x274 = 0;
        } else if (s->x274 == 7) {
            s->x274 = 4;
        } else {
            s->x274 = s->x274 + 1;
        }
        mp_screen_set_selection(s, s->x274 + 1, 0);
        func_L00_007647B0(0xB3);
        return 1;
    }
    if (msg == 1 || msg == 2) {
        s->x274 = (s->x274 + 4) % 8;
        mp_screen_set_selection(s, s->x274 + 1, 0);
        func_L00_007647B0(0xB3);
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
