#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Sub {
    u8 _p0[0x2E0];
    u8 x2E0;
} Sub;

typedef struct Ctx {
    u8 _p0[0xE0];
    Sub *xE0;
    u8 _pE4[0x34];
    s32 x118;
} Ctx;

typedef struct VTable {
    u8 _p0[0x44];
    s32 (*get)(void *);
} VTable;

typedef struct Item {
    u8 _p0[0x58];
    VTable *vt;
} Item;

typedef struct Self {
    u8 _p0[0xB0];
    Item *items[0x60];
    s32 x230;
} Self;

extern Ctx *mp_menu_manager;
extern u8 network_enabled[];
extern u8 D_002212F0[];

extern void func_L00_007647B0(s32 id);
extern void func_0045C6E8(void);
extern s32 text_get(s32);
extern s32 mp_menu_show_message_box(Ctx *a0, void *a1, s32 text, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);
extern s32 func_L00_0071B550(Self *);
extern void func_L00_0071BA48(Self *, u32);

/* Handles input on the start menu: confirm switches to the screen of the chosen row (the first
   one shows a message instead when a required flag is clear), back leaves the menu. Returns 1
   when the event is used up. */
s32 func_L00_0074A408(Self *menu, s32 button)
{
    s32 selected;
    Item *item;
    Ctx *context;

    if (button == 5) {
        func_L00_007647B0(0xE);
        func_0045C6E8();
        return 1;
    }
    if (button == 7) {
        selected = menu->x230;
        if (selected == 1) {
            if (network_enabled[0] != 0) {
                func_L00_007647B0(0x14);
                mp_menu_manager->x118 = 0xE;
            } else {
                func_L00_007647B0(4);
                context = mp_menu_manager;
                mp_menu_show_message_box(context, D_002212F0, text_get(0x1A5F), 4, 0.6f, 0, 1, 0);
                func_L00_007647B0(9);
            }
            return 1;
        }
        if (selected == 2) {
            func_L00_007647B0(0xF);
            mp_menu_manager->x118 = 0x17;
            return 1;
        }
        if (selected == 3) {
            func_L00_007647B0(0x15);
            mp_menu_manager->xE0->x2E0 = 0;
            mp_menu_manager->x118 = 0x1F;
            return 1;
        }
    }
    if (func_L00_0071B550(menu) != 0) {
        return 1;
    }
    selected = menu->x230;
    if (selected != -1) {
        item = menu->items[selected];
        func_L00_0071BA48(menu, item->vt->get(item));
    } else {
        func_L00_0071BA48(menu, 0xFFFFFFFF);
    }
    return 0;
}
