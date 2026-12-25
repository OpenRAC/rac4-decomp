#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef s32 (*DialogPredicate)(void);
s32 func_L00_00719EE8(void);
s32 mp_menu_show_message_box(void *, s32, s32, s32, DialogPredicate, s32, f32, s32);

typedef struct Ctx {
    u8 _p0[0x118];
    s32 x118;
} Ctx;

typedef struct Item Item;

typedef struct VTable {
    u8 _p0[0x44];
    s32 (*f44)(Item *);
    u8 _p48[0xA8 - 0x48];
    s32 (*fA8)(Item *);
} VTable;

struct Item {
    u8 _p0[0x58];
    VTable *vt;
};

typedef struct Self {
    u8 _p0[0xB0];
    Item *items[0x60];
    s32 x230;
    u8 _p234[0x26C - 0x234];
    u8 x26C;
    u8 _p26D[7];
    s32 x274;
    u8 _p278[0x840 - 0x278];
    s32 x840;
    u8 _p844[0xE08 - 0x844];
    s32 xE08;
} Self;

typedef struct Prof {
    u8 _p0[0x10];
    s32 x10;
} Prof;

extern u8 *match_setup;
extern Prof online_session_state;
extern Ctx *mp_menu_manager;

extern s32 text_get(s32);
extern void func_L00_00739F70(Self *);
extern void func_L00_0073A0A8(Self *);
extern void func_L00_00739E88(Self *);
extern void func_L00_00739B48(Self *);
extern void func_L00_00739C78(Self *);
extern void func_L00_00739BE0(Self *);
extern void func_L00_00739D18(Self *);
extern s32 func_L00_0071B550(Self *, s32);
extern void func_L00_0071BA48(Self *, u32);

/* Handles a message for the player picker screen: on confirm it opens the chosen player list or
   name entry, or shows a popup when that list is empty. Also leaves the screen when the local
   player's slot is in state 5. Returns 1 when the message is consumed. */
s32 func_L00_00739810(Self *menu, s32 msg)
{
    u8 *room;
    Ctx *manager;
    s32 slot;
    s32 i;
    s32 choice;
    s32 done;
    s32 title_text;
    s32 selected;

    room = match_setup;
    if (room != NULL) {
        slot = -1;
        for (i = 0; i < 10; i++) {
            if ((room + i)[0x104] == online_session_state.x10) {
                slot = i;
                break;
            }
        }
        if (room != NULL && slot >= 0 && (room + slot)[0x10E] == 5) {
            mp_menu_manager->x118 = 0x2A;
            return 1;
        }
    }
    func_L00_00739F70(menu);
    func_L00_0073A0A8(menu);
    func_L00_00739E88(menu);
    if (msg == 7) {
        done = 0;
        choice = menu->items[1]->vt->fA8(menu->items[1]);
        if (menu->x26C != 0) {
            if (choice == 0) {
                if (menu->x840 > 0) {
                    func_L00_00739C78(menu);
                    done = 1;
                } else {
                    manager = mp_menu_manager;
                    title_text = text_get(0x3645);
                    mp_menu_show_message_box(manager, title_text, text_get(0x101B), 4, func_L00_00719EE8, 0, 0.6f, 0);
                }
            }
        } else {
            switch (choice) {
            case 0:
                if (menu->x274 > 0) {
                    func_L00_00739B48(menu);
                    done = 1;
                } else {
                    manager = mp_menu_manager;
                    title_text = text_get(0x3645);
                    mp_menu_show_message_box(manager, title_text, text_get(0x101A), 4, func_L00_00719EE8, 0, 0.6f, 0);
                }
                break;
            case 1:
                if (menu->x840 > 0) {
                    func_L00_00739C78(menu);
                    done = 1;
                } else {
                    manager = mp_menu_manager;
                    title_text = text_get(0x3645);
                    mp_menu_show_message_box(manager, title_text, text_get(0x101B), 4, func_L00_00719EE8, 0, 0.6f, 0);
                }
                break;
            case 2:
                if (menu->xE08 > 0) {
                    func_L00_00739BE0(menu);
                    done = 1;
                } else {
                    manager = mp_menu_manager;
                    title_text = text_get(0x3645);
                    mp_menu_show_message_box(manager, title_text, text_get(0x3434), 4, func_L00_00719EE8, 0, 0.6f, 0);
                }
                break;
            case 3:
                func_L00_00739D18(menu);
                done = 1;
                break;
            }
        }
        if (done == 1) {
            mp_menu_manager->x118 = 0x2A;
            return 1;
        }
    }
    if (func_L00_0071B550(menu, msg) != 0) {
        return 1;
    }
    selected = menu->x230;
    if (selected != -1) {
        func_L00_0071BA48(menu, menu->items[selected]->vt->f44(menu->items[selected]));
    } else {
        func_L00_0071BA48(menu, 0xFFFFFFFF);
    }
    return 0;
}
