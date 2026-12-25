#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Item Item;
typedef struct VTable {
    u8 _p0[0x20];
    s32 (*x20)(Item *, s32, s32);
    u8 _p24[0x44 - 0x24];
    s32 (*get)(Item *);
    u8 _p48[0xA8 - 0x48];
    s32 (*xA8)(Item *);
} VTable;

struct Item {
    u8 _p0[0x58];
    VTable *vt;
};

typedef struct Self {
    u8 _p0[0xB0];
    Item *items[2];
    u8 _pB8[0x230 - 0xB8];
    s32 x230;
    u8 _p234[0x260 - 0x234];
    s32 *x260;
    s32 *x264;
    s32 x268;
    u8 _p26C[0x270 - 0x26C];
    u8 x270;
    u8 x271;
} Self;

typedef struct Ctx {
    u8 _p0[0x118];
    s32 x118;
} Ctx;

typedef struct Net {
    u8 _p0[0x104];
    u8 x104[10];
    u8 x10E[10];
    u8 _p118[0x174 - 0x118];
    s32 x174[10];
} Net;

typedef struct Game {
    u8 _p0[0x10];
    s32 x10;
    u8 _p14[0x250 - 0x14];
    u8 x250;
} Game;

extern s32 D_0021DDCC;
extern Ctx *mp_menu_manager;
extern Net *match_setup;
extern Game online_session_state;
extern s32 mp_preview_skin;
extern s32 D_002213CC;

extern s32 mp_menu_pad_event(Ctx *, s32);
extern void func_L00_00763FD0(Self *);
extern s32 mp_room_local_slot_ordinal(Self *, s32, s32 *);
extern void func_L00_007647B0(s32);
extern s32 mp_screen_next_selectable(Self *, s32);
extern s32 func_L00_0071B850(Self *, s32);
extern s32 mp_screen_set_selection(Self *, s32, s32);
extern s32 func_L00_0071B550(Self *, s32);
extern void func_L00_00717DF0(s32, s32);
extern void func_L00_007180A0(s32, s32);
extern void func_L00_0071BA48(Self *, u32);

/* Per-frame input of the two-list screen: enables the lists according to the local player's
   slot, closes the screen on back or confirm (writing the chosen values through the output
   pointers), and calls the preview functions when a value changes. Returns whether the key was
   used. */
s32 mp_two_list_screen_input(Self *menu, s32 key) {
    s32 buf[1];
    s32 i, local_slot, local_count;
    s32 can_edit;
    s32 v;
    s32 item;
    s32 old_value_b, old_value_a;
    s32 sound;
    Item *it;

    if (menu->x268 != 0 && menu->x268 != D_0021DDCC) {
        key = mp_menu_pad_event(mp_menu_manager, menu->x268);
    }
    func_L00_00763FD0(menu);
    local_slot = -1;
    local_count = 0;
    for (i = 0; i < 10; i++) {
        if (match_setup->x104[i] == online_session_state.x10) {
            local_slot = i;
            local_count++;
            if (menu->x268 == 0 || local_count >= 2) {
                break;
            }
        }
    }
    if (match_setup != NULL && local_slot >= 0 && match_setup->x10E[local_slot] == 5) {
        sound = 8;
        goto leave;
    }
    can_edit = 0;
    if (match_setup != NULL && local_slot >= 0) {
        v = match_setup->x174[local_slot];
        can_edit = match_setup->x10E[local_slot] < 6;
        mp_room_local_slot_ordinal(menu, local_slot, buf);
        if (buf[0] == 0) {
            can_edit = can_edit || (online_session_state.x250 != 0 && v != -1);
        }
    }
    menu->items[0]->vt->x20(menu->items[0], (menu->x270 != 0 && can_edit) ? 4 : 3, 0);
    menu->items[1]->vt->x20(menu->items[1], (menu->x271 != 0 && can_edit) ? 4 : 3, 0);
    if (key == 5) {
        sound = 8;
        goto leave;
    }
    if (menu->x268 != 0) {
        if (key == 2) {
            item = mp_screen_next_selectable(menu, -1);
            goto pick;
        }
        if (key == 1) {
            item = func_L00_0071B850(menu, -1);
        pick:
            mp_screen_set_selection(menu, item, 0);
            return 1;
        }
    }
    if (key == 6) {
        if (menu->x260 != NULL) {
            *menu->x260 = menu->items[0]->vt->xA8(menu->items[0]);
        }
        if (menu->x264 != NULL) {
            *menu->x264 = menu->items[1]->vt->xA8(menu->items[1]);
        }
        sound = 9;
    leave:
        func_L00_007647B0(sound);
        mp_menu_manager->x118 = 0x2A;
        return 1;
    }
    if (func_L00_0071B550(menu, key) != 0) {
        return 1;
    }
    old_value_b = mp_preview_skin;
    old_value_a = D_002213CC;
    mp_preview_skin = menu->items[1]->vt->xA8(menu->items[1]);
    it = *(Item **)((u8 *)menu + 0xB0);
    D_002213CC = it->vt->xA8(it);
    if (old_value_b != mp_preview_skin) {
        func_L00_00717DF0(mp_preview_skin, 0);
    }
    if (old_value_a != D_002213CC) {
        func_L00_007180A0(D_002213CC, 0);
    }
    if (menu->x230 != -1) {
        it = menu->items[menu->x230];
        func_L00_0071BA48(menu, it->vt->get(it));
    } else {
        func_L00_0071BA48(menu, 0xFFFFFFFF);
    }
    return menu->x268 != 0;
}
