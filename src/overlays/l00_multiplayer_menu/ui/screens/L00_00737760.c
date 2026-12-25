#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef s32 (*DialogPredicate)(void);
s32 mp_menu_show_message_box(void *, s32, s32, s32, DialogPredicate, s32, f32, s32);

typedef struct Item Item;

typedef struct VTable {
    u8 _p0[0x20];
    void (*f20)(Item *, s32, s32);
    u8 _p24[4];
    void (*f28)(Item *, s32);
    u8 _p2C[0x44 - 0x2C];
    s32 (*f44)(Item *);
    u8 _p48[0x54 - 0x48];
    void (*f54)(Item *, s32);
    u8 _p58[0xA8 - 0x58];
    s32 (*fA8)(Item *);
} VTable;

struct Item {
    u8 _p0[0x58];
    VTable *vt;
};

typedef struct Lobby {
    u8 _p0[0x30];
    s32 x30;
} Lobby;

typedef struct Self {
    u8 _p0[0xB0];
    Item *items[0x60];
    s32 x230;
    u8 _p234[0x240 - 0x234];
    s32 x240;
    u8 _p244[0x260 - 0x244];
    s32 x260;
    s32 x264;
    u8 _p268[4];
    Lobby *x26C;
    u8 _p270[0x284 - 0x270];
    s32 x284[16];
} Self;

typedef struct Pop {
    u8 _p0[0xA8];
    u8 xA8;
} Pop;

typedef struct Ctx {
    u8 _p0[0xD8];
    s32 xD8;
    u8 _pDC[0x108 - 0xDC];
    Pop *x108;
    u8 _p10C[0x118 - 0x10C];
    s32 x118;
} Ctx;

extern Ctx *mp_menu_manager;
extern s32 D_00172430[];

extern s32 text_get(s32);
extern void func_L00_00764958(s32, s32, s32, s32, s32, s32, s32, s32);
extern void game_details_menu_refresh(Self *, s32);
extern void func_L00_0070C368(void *);
extern void func_L00_0070C8C0(void *, Lobby *);
extern s32 func_L00_0070C410(s32);
extern s32 func_L00_0070C538(void *, s32);
extern void func_L00_0070C3E0(void *, s32);
extern s32 func_L00_0071B550(Self *, s32);
extern void func_L00_0071BA48(Self *, u32);
extern void func_004E0858(void);
extern void func_L00_007647B0(s32);
extern s32 mp_game_join_with_dialogs(s32, s32, s32, s32);
extern void mp_player_details_set_player(s32, s32, s32);
extern void func_L00_00739248(Self *);

/* Handles a message for the game details screen: refreshes the details, joins the game on the
   join button or opens the chosen player, and leaves the screen with a popup when the game no
   longer exists. Returns 1 when the message ends the screen's work. */
s32 func_L00_00737760(Self *menu, s32 msg) {
    u8 attributes[0x470];
    Pop *popup;
    Pop *active_popup;
    s32 t;
    s32 force_refresh;
    s32 player_row;
    s32 o;
    s32 title_text;
    Ctx *manager;

    popup = mp_menu_manager->x108;
    active_popup = 0;
    if (popup != 0 && popup->xA8 == 1) {
        active_popup = popup;
    }
    if (active_popup != 0) {
        return 0;
    }
    t = menu->x240;
    func_L00_00764958(0, 9, 8, t | 0x1A, t | 0x1B, t | 0x19, t | 0x18, t | 0x16);
    force_refresh = 0;
    if (msg == 6 || (menu->x230 == 0x1E && msg == 7)) {
        force_refresh = 1;
    }
    game_details_menu_refresh(menu, force_refresh);
    if (menu->x26C == 0 || menu->x26C->x30 == 0) {
        if (D_00172430[0] < 10) {
            manager = mp_menu_manager;
            title_text = text_get(0x2440);
            mp_menu_show_message_box(manager, title_text, text_get(0x131F), 4, 0, 0, 0.6f, 0);
        }
        mp_menu_manager->x118 = 0x2A;
        return 1;
    }
    func_L00_0070C368(attributes);
    func_L00_0070C8C0(attributes, menu->x26C);
    if (func_L00_0070C538(attributes, func_L00_0070C410(0x44)) == 1) {
        menu->items[30]->vt->f20(menu->items[30], 3, 0);
    } else {
        menu->items[30]->vt->f20(menu->items[30], 4, 0);
    }
    if (func_L00_0071B550(menu, msg) != 1) {
        if (msg != 7) {
            goto rest;
        }
        func_004E0858();
        if (menu->x230 == 0x1E && menu->x26C != 0) {
            func_L00_007647B0(0x88);
            menu->items[30]->vt->f28(menu->items[30], text_get(0x1184));
            menu->items[30]->vt->f54(menu->items[30], 0);
            if (mp_game_join_with_dialogs(menu->x264, menu->x260, 0, 0) == 0) {
                menu->items[30]->vt->f28(menu->items[30], text_get(0xF8C));
                menu->items[30]->vt->f54(menu->items[30], 0);
            }
        } else {
            if (menu->x230 != 2) {
                goto rest;
            }
            player_row = menu->items[2]->vt->fA8(menu->items[2]);
            if ((u32)player_row < 16) {
                o = mp_menu_manager->xD8;
                if (o != 0) {
                    func_L00_007647B0(0x4C);
                    mp_player_details_set_player(o, menu->x284[player_row], 0);
                    mp_menu_manager->x118 = 0x1D;
                }
            }
        }
    }
    func_L00_0070C3E0(attributes, 2);
    return 1;
rest:
    if (menu->x230 != -1) {
        func_L00_0071BA48(menu, menu->items[menu->x230]->vt->f44(menu->items[menu->x230]));
    } else {
        func_L00_0071BA48(menu, 0xFFFFFFFF);
    }
    func_L00_00739248(menu);
    func_L00_0070C3E0(attributes, 2);
    return 0;
}
