#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Ctx {
    u8 _p0[0xD8];
    s32 xD8;
    u8 _pDC[0x118 - 0xDC];
    s32 x118;
    s32 x11C;
} Ctx;

typedef struct Item Item;
typedef struct VTable {
    u8 _p0[0x24];
    void (*x24)(Item *, s32, s32);
    u8 _p28[0x44 - 0x28];
    s32 (*get)(Item *);
    u8 _p48[0x8C - 0x48];
    s32 (*x8C)(Item *);
    s32 (*x90)(Item *);
    s32 (*x94)(Item *);
    u8 _p98[0xA8 - 0x98];
    s32 (*xA8)(Item *);
} VTable;

struct Item {
    u8 _p0[0x58];
    VTable *vt;
};

typedef struct Self {
    u8 _p0[0xB0];
    Item *items[0x4];
    u8 _pC0[0];
    Item *xC0;
    u8 _pC4[0x230 - 0xC4];
    s32 x230;
    u8 _p234[0x240 - 0x234];
    s32 x240;
} Self;

typedef struct Ent {
    s32 x0;
    u8 _p4[0x14];
} Ent;

extern Ctx *mp_menu_manager;
extern Ent D_001E0CF0[];

extern void mp_menu_play_sound(s32 id);
extern void mp_menu_scrollbar_place(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 mp_screen_input_selected_widget(Self *, s32);
extern void mp_screen_set_hint(Self *, u32);
extern void mp_players_menu_show_player(Self *);
extern void mp_player_details_set_player_pal(s32, s32, s32);

/* Per-input update of the players page: refreshes the list and the selected player's details,
   lets the base page handle the input, and on confirm (7) acts on the selected button. */
s32 mp_players_menu_update(Self *self, s32 msg)
{
    s32 a, b, i, n, sel, want;
    s32 base;
    s32 r;
    Item *it;
    Ent *e;

    a = self->xC0->vt->x90(self->xC0);
    b = self->xC0->vt->x8C(self->xC0);
    mp_menu_scrollbar_place(a, b, self->xC0->vt->x94(self->xC0), self->x240 | 0x23, self->x240 | 0x24, self->x240 | 0x22, self->x240 | 0x21, self->x240 | 0x1F);
    if (self->xC0->vt->x94(self->xC0) > 0) {
        self->xC0->vt->x24(self->xC0, 4, 0);
        if (self->x230 != -1) {
            it = self->items[self->x230];
            mp_screen_set_hint(self, it->vt->get(it));
        } else {
            mp_screen_set_hint(self, 0xFFFFFFFF);
        }
        mp_players_menu_show_player(self);
    } else {
        self->xC0->vt->x24(self->xC0, 3, 0);
    }
    if (mp_screen_input_selected_widget(self, msg) == 1) {
        return 1;
    }
    if (msg == 7) {
        switch (self->x230) {
        case 4:
            want = self->xC0->vt->xA8(self->xC0);
            sel = -1;
            n = 0;
            e = D_001E0CF0;
            for (i = 12; i != 0; i--) {
                if (e->x0 >= 0) {
                    if (n == want) {
                        sel = e->x0;
                    }
                    n++;
                }
                e++;
            }
            if (sel != -1) {
                mp_player_details_set_player_pal(mp_menu_manager->xD8, sel, 1);
                mp_menu_play_sound(0x49);
                mp_menu_manager->x118 = 0x1D;
            }
            return 1;
        case 5:
            mp_menu_play_sound(0x46);
            mp_menu_manager->x11C = 3;
            return 1;
        case 6:
            mp_menu_play_sound(0x47);
            mp_menu_manager->x11C = 0x13;
            return 1;
        }
    }
    r = mp_screen_input_selected_widget(self, msg);
    if (self->x230 != -1) {
        it = self->items[self->x230];
        mp_screen_set_hint(self, it->vt->get(it));
    } else {
        mp_screen_set_hint(self, 0xFFFFFFFF);
    }
    return r;
}
