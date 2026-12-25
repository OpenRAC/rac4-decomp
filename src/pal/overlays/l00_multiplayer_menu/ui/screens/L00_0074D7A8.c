#include "common.h"
#include "names/pal/level_00.h"

typedef struct Item Item;
typedef struct VTable {
    u8 _p0[0x88];
    void (*set)(Item *, s32);
    s32 (*count)(Item *);
    s32 (*get)(Item *);
    s32 (*mode)(Item *);
    u8 _p98[0x124 - 0x98];
    s32 (*atMin)(Item *);
    s32 (*atMax)(Item *);
} VTable;

struct Item {
    u8 _p0[0x58];
    VTable *vt;
};

typedef struct Self {
    u8 _p0[0xB8];
    Item *xB8;
    u8 _pBC[0x240 - 0xBC];
    s32 x240;
} Self;

typedef struct Ctx {
    u8 _p0[0x118];
    s32 x118;
} Ctx;

typedef struct Net {
    u8 _p0[0x28];
    u8 x28;
} Net;

typedef struct Glob {
    u8 _p0[0x34];
    Net *x34;
} Glob;

extern Ctx *mp_menu_manager;
extern Glob *D_002234A4;
extern u8 D_00172300[];

extern void func_L00_007697C0(s32 id);
extern s32 func_L00_0071F3B8(Self *, s32);
extern void func_L00_00769968(s32, s32, s32, s32, s32, s32, s32, s32);

/* Handles input on the option-picking screen: left and right change the value of its list item,
   two buttons switch screens, and the preview prompts are refreshed. Returns 1 when the event is
   used up. */
s32 func_L00_0074D7A8(Self *menu, s32 button)
{
    s32 one = 1;
    s32 handled = 0;

    if (func_L00_0071F3B8(menu, button) != 0) {
        handled = one;
    }
    if (!handled) {
        if (button == 8) {
            func_L00_007697C0(0x20);
            D_002234A4->x34->x28 = one;
            D_00172300[0] = one;
            handled = 1;
            mp_menu_manager->x118 = 2;
        } else if (button == 6) {
            func_L00_007697C0(0x1F);
            handled = 1;
            mp_menu_manager->x118 = 0x1F;
        } else if (button == 1 || button == 0xE) {
            if (menu->xB8->vt->atMin(menu->xB8) != 0) {
                func_L00_007697C0(4);
            } else {
                func_L00_007697C0(0x73);
            }
            handled = 1;
            menu->xB8->vt->set(menu->xB8, menu->xB8->vt->get(menu->xB8) - 1);
        } else if (button == 2 || button == 0xF) {
            if (menu->xB8->vt->atMax(menu->xB8) != 0) {
                func_L00_007697C0(4);
            } else {
                func_L00_007697C0(0x73);
            }
            handled = 1;
            menu->xB8->vt->set(menu->xB8, menu->xB8->vt->get(menu->xB8) + 1);
        } else {
            if (button == 5) handled = one;
        }
    }
    {
        s32 value = menu->xB8->vt->get(menu->xB8);
        s32 count = menu->xB8->vt->count(menu->xB8);
        s32 mode = menu->xB8->vt->mode(menu->xB8);
        func_L00_00769968(value, count, mode, menu->x240 | 0x10, menu->x240 | 0x11, menu->x240 | 0xF,
                          menu->x240 | 0xE, menu->x240 | 0xC);
    }
    return handled;
}
