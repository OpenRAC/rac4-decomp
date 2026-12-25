/* cflags: -fno-gcse */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct VObj VObj;
typedef struct VTable {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    void (*x24)(VObj *, s32, s32);
    u8 pad28[0x44 - 0x28];
    s32 (*x44)(VObj *);
    u8 pad48[0x8C - 0x48];
    s32 (*x8C)(VObj *);
    s32 (*x90)(VObj *);
    s32 (*x94)(VObj *);
    u8 pad98[0xA4 - 0x98];
    void (*xA4)(VObj *, s32);
    s32 (*xA8)(VObj *);
    u8 padAC[0xC0 - 0xAC];
    s32 (*xC0)(VObj *);
    u8 padC4[0xD4 - 0xC4];
    void (*xD4)(VObj *, s32);
    s32 (*xD8)(VObj *);
    s32 (*xDC)(VObj *);
} VTable;

struct VObj {
    u8 pad0[4];
    s32 x4;
    u8 pad8[0x58 - 8];
    VTable *vt;
};

typedef struct Self {
    u8 pad0[0xB0];
    VObj *w[(0x230 - 0xB0) / 4];
    s32 x230;
    u8 pad234[0x240 - 0x234];
    s32 x240;
    u8 pad244[0x2A0 - 0x244];
    u8 x2A0[0x14];
    u8 x2B4[4];
    u8 x2B8;
} Self;

typedef struct Ctx {
    u8 pad0[0x118];
    s32 x118;
} Ctx;

extern s32 mp_menu_manager;

extern s32 func_L00_0071B550(Self *, s32);
extern void func_L00_0071BA48(Self *, u32);
extern void func_L00_007647B0(s32);
extern s32 func_L00_007644A8(s32);
extern void func_L00_00764958(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 *func_L00_00764E48(s32);
extern void func_L00_00719DF8(s32, s32 *, s32);
extern void func_L00_00719E70(s32, void *, s32);
extern void func_L00_00744530(Self *);
extern void func_L00_00744A90(Self *);
extern void func_L00_00743D00(Self *);
extern void mp_game_options_apply(Self *);

/* Handles input on the game rules screen: keeps the preview and rows in step with the chosen
   mode and map, edits the weapon and team flags, and on confirm or back applies or drops the
   settings. Returns 1 when the event is used up. */
s32 func_L00_00743580(Self *menu, s32 button)
{
    s32 handled = 0;
    Ctx *context = (Ctx *)mp_menu_manager;
    s32 a, b, c, t;
    VObj *preview;
    s32 delay;

    a = menu->w[(0x130 - 0xB0) / 4]->vt->x90(menu->w[(0x130 - 0xB0) / 4]);
    b = menu->w[(0x130 - 0xB0) / 4]->vt->x8C(menu->w[(0x130 - 0xB0) / 4]);
    c = menu->w[(0x130 - 0xB0) / 4]->vt->x94(menu->w[(0x130 - 0xB0) / 4]);
    t = menu->x240;
    func_L00_00764958(a, b, c, t | 0x18, t | 0x19, t | 0x17, t | 0x16, t | 0x14);

    if (menu->w[(0xC8 - 0xB0) / 4]->vt->xA8(menu->w[(0xC8 - 0xB0) / 4]) == 0) {
        menu->w[(0x138 - 0xB0) / 4]->vt->x20(menu->w[(0x138 - 0xB0) / 4], 3, 0);
    } else {
        menu->w[(0x138 - 0xB0) / 4]->vt->x20(menu->w[(0x138 - 0xB0) / 4], 4, 0);
    }
    if (menu->w[(0xC8 - 0xB0) / 4]->x4 != 3) {
        menu->x2B8 = menu->w[(0xC8 - 0xB0) / 4]->vt->xA8(menu->w[(0xC8 - 0xB0) / 4]) != 0;
    }
    if (menu->w[(0xBC - 0xB0) / 4]->vt->xA8(menu->w[(0xBC - 0xB0) / 4]) == func_L00_007644A8(0x29) ||
        menu->w[(0xBC - 0xB0) / 4]->vt->xA8(menu->w[(0xBC - 0xB0) / 4]) == func_L00_007644A8(0x30)) {
        if (menu->x230 == 6) {
            if (button == 7 || button == 3 || button == 4) {
                handled = 1;
            }
        }
    }

    if (menu->w[(0xB8 - 0xB0) / 4]->vt->xA8(menu->w[(0xB8 - 0xB0) / 4]) == 0) {
        if (menu->w[(0xF0 - 0xB0) / 4]->vt->xA8(menu->w[(0xF0 - 0xB0) / 4]) == 1) {
            menu->w[(0xE0 - 0xB0) / 4]->vt->x24(menu->w[(0xE0 - 0xB0) / 4], 3, 0);
            menu->w[(0xDC - 0xB0) / 4]->vt->x24(menu->w[(0xDC - 0xB0) / 4], 0, 0);
            menu->w[(0xE4 - 0xB0) / 4]->vt->x24(menu->w[(0xE4 - 0xB0) / 4], 0, 0);
        } else if (menu->w[(0xF0 - 0xB0) / 4]->vt->xA8(menu->w[(0xF0 - 0xB0) / 4]) == 2) {
            menu->w[(0xE0 - 0xB0) / 4]->vt->x24(menu->w[(0xE0 - 0xB0) / 4], 3, 0);
            menu->w[(0xDC - 0xB0) / 4]->vt->x24(menu->w[(0xDC - 0xB0) / 4], 3, 0);
            menu->w[(0xE4 - 0xB0) / 4]->vt->x24(menu->w[(0xE4 - 0xB0) / 4], 3, 0);
        } else {
            menu->w[(0xE0 - 0xB0) / 4]->vt->x24(menu->w[(0xE0 - 0xB0) / 4], 0, 0);
            menu->w[(0xDC - 0xB0) / 4]->vt->x24(menu->w[(0xDC - 0xB0) / 4], 0, 0);
            menu->w[(0xE4 - 0xB0) / 4]->vt->x24(menu->w[(0xE4 - 0xB0) / 4], 0, 0);
        }
    }

    if (handled == 0) {
        handled = func_L00_0071B550(menu, button);
    }

    preview = NULL;
    delay = 0;
    if (menu->w[(0xB8 - 0xB0) / 4]->vt->xA8(menu->w[(0xB8 - 0xB0) / 4]) == 0) {
        preview = menu->w[(0xE0 - 0xB0) / 4];
        delay = 0x46;
    } else if (menu->w[(0xB8 - 0xB0) / 4]->vt->xA8(menu->w[(0xB8 - 0xB0) / 4]) == 1) {
        preview = menu->w[(0x110 - 0xB0) / 4];
        delay = 0x3C;
    } else if (menu->w[(0xB8 - 0xB0) / 4]->vt->xA8(menu->w[(0xB8 - 0xB0) / 4]) == 2) {
        preview = menu->w[(0x124 - 0xB0) / 4];
        delay = 0xA;
    } else if (menu->w[(0xB8 - 0xB0) / 4]->vt->xA8(menu->w[(0xB8 - 0xB0) / 4]) == 3) {
        preview = menu->w[(0x100 - 0xB0) / 4];
        delay = 3;
    } else if (menu->w[(0xB8 - 0xB0) / 4]->vt->xA8(menu->w[(0xB8 - 0xB0) / 4]) == 4) {
        preview = menu->w[(0xF4 - 0xB0) / 4];
        delay = 0xA;
    }

    if (preview != NULL) {
        if (menu->w[(0xC0 - 0xB0) / 4]->vt->xDC(menu->w[(0xC0 - 0xB0) / 4]) != 0) {
            if (menu->w[(0xC0 - 0xB0) / 4]->vt->xD8(menu->w[(0xC0 - 0xB0) / 4]) == 0 && preview->vt->xD8(preview) == 0) {
                preview->vt->xD4(preview, delay);
            }
        } else if (preview->vt->xDC(preview) != 0) {
            if (preview->vt->xD8(preview) == 0 && menu->w[(0xC0 - 0xB0) / 4]->vt->xD8(menu->w[(0xC0 - 0xB0) / 4]) == 0) {
                menu->w[(0xC0 - 0xB0) / 4]->vt->xD4(menu->w[(0xC0 - 0xB0) / 4], 0x14);
            }
        } else if (menu->w[(0xC0 - 0xB0) / 4]->vt->xD8(menu->w[(0xC0 - 0xB0) / 4]) == 0 && preview->vt->xD8(preview) == 0) {
            menu->w[(0xC0 - 0xB0) / 4]->vt->xD4(menu->w[(0xC0 - 0xB0) / 4], 0x14);
        }
    }

    if (menu->w[(0xB8 - 0xB0) / 4]->vt->xA8(menu->w[(0xB8 - 0xB0) / 4]) == 4) {
        if (menu->w[(0xF8 - 0xB0) / 4]->vt->xC0(menu->w[(0xF8 - 0xB0) / 4]) != 0) {
            if (menu->w[(0xF8 - 0xB0) / 4]->vt->xA8(menu->w[(0xF8 - 0xB0) / 4]) == 1) {
                menu->w[(0xF4 - 0xB0) / 4]->vt->xD4(menu->w[(0xF4 - 0xB0) / 4], 0);
            }
        } else if (menu->w[(0xF4 - 0xB0) / 4]->vt->xD8(menu->w[(0xF4 - 0xB0) / 4]) != 0) {
            menu->w[(0xF8 - 0xB0) / 4]->vt->xA4(menu->w[(0xF8 - 0xB0) / 4], 0);
        }
    }

    if (menu->w[(0xB8 - 0xB0) / 4]->vt->xC0(menu->w[(0xB8 - 0xB0) / 4]) != 0) {
        func_L00_00744530(menu);
    }
    if (menu->w[(0xBC - 0xB0) / 4]->vt->xC0(menu->w[(0xBC - 0xB0) / 4]) != 0) {
        func_L00_00744A90(menu);
    }
    func_L00_00743D00(menu);

    if (button == 5) {
        func_L00_007647B0(0x10);
        handled = 1;
        context->x118 = 0x1A;
    } else if (button == 7 && menu->x230 == 0x21) {
        func_L00_007647B0(0x53);
        func_L00_00719E70(mp_menu_manager, menu->x2A0, 0);
    } else if (button == 7 && menu->x230 == 0x22) {
        s32 choices[4];
        s32 *weapon_allowed = func_L00_00764E48(menu->w[(0xBC - 0xB0) / 4]->vt->xA8(menu->w[(0xBC - 0xB0) / 4]));
        s32 j, j2;

        for (j = 0; j < 4; j++) {
            if (weapon_allowed[j] == 0) {
                choices[j] = -1;
            } else {
                choices[j] = menu->x2B4[j] == 1;
            }
        }
        func_L00_007647B0(0x54);
        func_L00_00719DF8(mp_menu_manager, choices, 0);
        for (j2 = 0; j2 < 4; j2++) {
            if (choices[j2] != -1) {
                menu->x2B4[j2] = choices[j2] == 1;
            }
        }
    } else if (button == 6 || (button == 7 && menu->x230 == 0x23)) {
        func_L00_007647B0(0x11);
        handled = 1;
        mp_game_options_apply(menu);
        context->x118 = 0x19;
    }

    if (menu->x230 != -1) {
        func_L00_0071BA48(menu, menu->w[menu->x230]->vt->x44(menu->w[menu->x230]));
    } else {
        func_L00_0071BA48(menu, 0xFFFFFFFF);
    }
    return handled;
}
