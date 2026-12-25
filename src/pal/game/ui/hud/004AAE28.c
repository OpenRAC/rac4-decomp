#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x140];
    f32 f140;
    f32 f144;
    u8 pad148[0x5C];
    s32 f1A4;
    u8 pad1A8[0xC];
    s32 f1B4;
} Pad;

typedef struct {
    u8 pad0[0x3BA];
    s16 f3BA;
    u8 pad3BC[0x2210];
    s32 f25CC;
    u8 pad25D0[0x850];
    f32 f2E20;
    u8 pad2E24[0xDC];
    Pad *f2F00;
    u8 pad2F04[0xE6];
    u8 f2FEA;
} Player;

typedef struct {
    s32 state;
    u8 pad4[8];
    f32 fC;
    f32 f10;
    f32 f14;
    u8 pad18[0x134];
    s32 flags;
    u8 pad150[8];
    s32 f158;
    u8 pad15C[8];
    s32 f164;
    s32 f168;
    s32 f16C;
} State;

typedef struct {
    u8 pad0[0x3D];
    u8 f3D;
    u8 pad3E[0x1A2];
} Profile;

typedef struct {
    u8 pad0[0x24C8];
    s32 f24C8;
} Progress;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Item;

extern State map_views[];
extern Profile mp_profiles[];
extern s32 D_0021DAC8[2];
extern s32 current_level;
extern s32 is_online_game;
extern Progress message_records;
extern s32 D_001723F8[];

extern s32 func_0045E168(s32, s32, s32);
extern s32 func_0045E850__pal(s32);
extern void func_00497780(void *, s32);
extern f32 ui_value_approach(void *, s32);
extern void func_00498090(s32, s32, s32);
extern s32 func_004980B0(s32, s32);
extern void func_00498538(s32, s32);
extern void func_00498560(s32, s32);
extern void func_004985F0(s32);
extern s32 func_0049B418(f32 *, f32);
extern void func_004AB788(void);
extern void func_004ABEA0(s32);
extern s32 func_004ABFE8(s32);
extern void func_004AC078(void);
extern s32 func_004AC260(s32);
extern void func_004AC610(s32);
extern void map_view_update(s32);
extern void func_004ACC90(void);
extern void func_004ACD90(void);
extern void func_004AD650(void);
extern void func_004AD740(void);
extern void func_00502520(s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_alpha(s32, f32);
extern s32 func_00506BB8(void);
extern Player *func_00511CC0(s32);
extern s32 func_00540958(void *);
extern Item *func_0054BF98(void);

/* Whether a bit of a word is set. */
static __inline__ s32 has(s32 word, s32 bit) {
    return word & bit;
}

/* Moves a fade towards its end; 0 once it is there. */
static __inline__ u8 fade(f32 *value, f32 target) {
    return func_0049B418(value, target);
}

/* Moves a value towards an end and returns what is left. */
static __inline__ f32 slide(f32 *value, s32 target) {
    return ui_value_approach(value, target);
}

/* The button layout in the profile of a seat. */
static __inline__ u8 style_of(s32 seat) {
    Profile *profile = &mp_profiles[D_0021DAC8[seat]];

    return profile->f3D;
}

/* Runs the full-screen panel of the current player: its fades in and out, the buttons, and the parts that its flags ask to draw. */
void func_004AAE28(s32 arg0) {
    s32 index = func_00506BB8();
    Player *player = func_00511CC0(index);
    s32 button;

    if (player == 0 || player->f2F00 == 0) {
        return;
    }
    button = 0x500;
    map_views[index].flags |= 0xE;
    if (is_online_game == 1) {
        switch (style_of(player->f2FEA)) {
        case 0:
            button = 0x100;
            break;
        case 1:
            button = 0x400;
            break;
        case 2:
            break;
        }
    }
    if (is_online_game == 1 && style_of(player->f2FEA) == 1 &&
        !has(message_records.f24C8, 1 << ((current_level - 1) % 20)) && D_001723F8[0] > 60000) {
        func_0045E168(0x2999, 0x310, 2);
    }
    switch (map_views[index].state) {
    case 0:
        if (!fade(&map_views[index].fC, 1.0f)) {
            func_00497780(&map_views[index], 2);
        }
        func_004AB788();
        break;
    case 1:
        if (!fade(&map_views[index].fC, 0.0f)) {
            func_00502520(arg0);
        }
        func_004AB788();
        break;
    case 2:
        if ((player->f2F00->f1A4 & button) && func_004980B0(index, 3) && !(player->f2E20 <= 0.0f)) {
            s32 kind = player->f25CC;

            if (kind != 0x39 && kind != 0x68 && kind != 0x6A && kind != 0x76 && kind != 0x7A && kind != 0x7B &&
                kind != 0x7E && kind != 0x7F && kind != 0x94 && kind != 0x99 && func_00540958(player) == 0) {
                if (((player->f2F00->f1A4 & 0x100) && (button & 0x100)) ||
                    (fabs_asm(player->f2F00->f144) <= 0.0f && fabs_asm(player->f2F00->f140) <= 0.0f)) {
                    func_00497780(&map_views[index], 3);
                    if (is_online_game == 1 && style_of(player->f2FEA) == 1) {
                        message_records.f24C8 |= 1 << ((current_level - 1) % 20);
                    }
                }
            }
        }
        break;
    case 3:
        func_004985F0(5);
        if (map_views[index].fC < 1.0f) {
            map_views[index].fC = 1.0f;
            func_004AB788();
        }
        func_00498538(index, 8);
        if (map_views[index].f158 != -1) {
            func_00498538(index, 0x10);
        }
        func_00497780(&map_views[index], 4);
    case 4:
        map_views[index].flags |= 1;
        if (slide(&map_views[index].f10, 1) == 0.0f) {
            if (is_online_game != 1) {
                Item *item = func_0054BF98();

                if (item != 0 && item->f10 != 0) {
                    gui_element_set_text(0x70011, func_0045E850__pal(item->f10));
                } else {
                    gui_element_set_text(0x70011, 0);
                }
                map_views[index].f14 = 0.0f;
                gui_element_set_alpha(0x70011, map_views[index].f14);
            }
            if (map_views[index].f158 != -1) {
                func_00497780(&map_views[index], 6);
            } else {
                func_00497780(&map_views[index], 5);
            }
        }
        break;
    case 6:
        player->f3BA = 30;
        func_00498090(index, 30, 3);
        map_views[index].flags |= 0x10;
        if (func_004ABFE8(map_views[index].f16C) == 0 && func_004AC260(0x2000) == 0 && func_004AC260(0x4000) == 0 &&
            func_004AC260(0x8000) == 0 && func_004AC260(0x1000) == 0) {
            map_views[index].f16C = -1;
        }
        if (func_004980B0(index, 3)) {
            if (player->f2F00->f1B4 & 0x10) {
                if (!(map_views[index].f164 & 1)) {
                    func_004ABEA0(index);
                }
            } else if (player->f2F00->f1B4 & 0x20) {
                if (!(map_views[index].f164 & 2)) {
                    func_004AC610(-1);
                }
            } else if (player->f2F00->f1B4 & 0x40) {
                if (map_views[index].f16C >= 0) {
                    func_004AC610(map_views[index].f16C);
                }
            } else if (player->f2F00->f1A4 & 0xF000) {
                if (func_004AC260(player->f2F00->f1A4 & 0xF000)) {
                    func_004985F0(0);
                }
            }
        }
        break;
    case 5:
        if (is_online_game != 1) {
            func_0045E168(0x30AD, 0x6E7, 2);
            if (map_views[index].f14 < 1.0f) {
                map_views[index].f14 = fmin_asm(map_views[index].f14 + 0.15f, 1.0f);
                gui_element_set_alpha(0x70011, map_views[index].f14);
            }
        }
        if ((player->f2F00->f1A4 & button) && func_004980B0(index, 3)) {
            if (((player->f2F00->f1A4 & 0x100) && (button & 0x100)) ||
                (fabs_asm(player->f2F00->f144) <= 0.0f && fabs_asm(player->f2F00->f140) <= 0.0f)) {
                func_00497780(&map_views[index], 7);
            }
        }
        break;
    case 7:
        func_004985F0(6);
        func_00498560(index, 0x18);
        func_00497780(&map_views[index], 8);
    case 8:
        map_views[index].flags |= 1;
        if (is_online_game != 1 && map_views[index].f14 > 0.0f) {
            map_views[index].f14 = fmax_asm(map_views[index].f14 - 0.15f, 0.0f);
            gui_element_set_alpha(0x70011, map_views[index].f14);
        }
        if (slide(&map_views[index].f10, 0) == 0.0f) {
            func_00497780(&map_views[index], 2);
        }
        break;
    }
    if (map_views[index].flags & 0x20) {
        func_004AD650();
    }
    if (map_views[index].flags & 1) {
        func_004AD740();
    }
    if (map_views[index].flags & 2) {
        map_view_update(0);
    }
    if (map_views[index].flags & 4) {
        func_004ACC90();
    }
    if (map_views[index].flags & 8) {
        func_004ACD90();
    }
    if (map_views[index].flags & 0x10) {
        func_004AC078();
    }
    map_views[index].flags = 0;
}
