#include "common.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
} Rec;

typedef struct {
    s32 x0;
    u8 pad4[0x1C];
} Slot;

typedef struct {
    u8 pad0[0x3C];
    Slot e[4];
} Slots;

s32 difficulty_menu_initial_choice = 0;
extern Rec difficulty_menu_screens[];
extern Slots D_001719C8;
extern s32 D_00221AE0;
extern s32 D_003D2AD4[];
extern s32 D_003D2AE8[5][5];
extern u8 D_001CDB40[];

extern s32 func_00506BB8(void);
extern void func_004D3C40(void);
extern void func_0049E040(s32, s32, s32);
extern s32 func_004A2798(s32 *, s32);
extern void func_0049DEA8(s32, s32, s32);
extern void func_0049DF20(s32, s32);
extern void func_0049D138(s32, s32, s32, s32, s32);
extern void func_0049D060(s32, s32, s32);
extern void func_0049CF38(s32, s32);
extern void func_004D37F0(s32);
extern void func_004D3898(s32);
extern s32 func_005063C0(s32, u32);
extern s32 func_0049A9D8(const void *, s32);
extern s32 func_00506590(s32, u32);
extern s32 func_005071B8(s32, s32);
extern s32 func_00506000(s32, s32);

/* Builds the difficulty screen: clamps the starting row to 0..4, greys out the last row unless a
   save slot qualifies, loads pictures and shows one to five icons per row. */
void func_004D3290(void) {
    s32 idx = func_00506BB8();
    Rec *r = &difficulty_menu_screens[idx];
    s32 i, j, k, n, m;
    u8 *icon;
    s32 g;

    if (difficulty_menu_initial_choice >= 5) {
        difficulty_menu_initial_choice = 4;
    }
    if (difficulty_menu_initial_choice < 0) {
        difficulty_menu_initial_choice = 0;
    }
    r->x4 = difficulty_menu_initial_choice;
    r->x0 = 1;
    r->xC = 0;
    for (k = 0; k < 4; k++) {
        if (D_001719C8.e[k].x0 > 0) {
            r->xC = 1;
            break;
        }
    }
    if (r->x4 >= 4) {
        r->xC = 1;
    }
    func_004D3C40();
    func_0049E040(idx, 1, D_00221AE0);
    func_0049DEA8(idx, 1, func_004A2798(&D_00221AE0, 4));
    func_0049DF20(idx, 1);
    g = D_00221AE0;
    func_0049D138(idx, 3, g, func_004A2798(&D_00221AE0, 4), 0);
    func_0049D060(idx, 3, 1);
    func_0049CF38(idx, 3);
    for (n = 0; n < 5; n++) {
        func_004D37F0(n);
    }
    func_004D3898(r->x4);
    if (r->xC == 0) {
        func_005063C0(func_004A2798(&D_00221AE0, D_003D2AD4[0]), 0x80404040);
        for (m = 0; m < 5; m++) {
            func_005063C0(func_004A2798(&D_00221AE0, D_003D2AE8[4][m]), 0x80404040);
        }
    }
    icon = D_001CDB40;
    r->x14 = func_0049A9D8(icon, -1);
    func_00506590(func_004A2798(&D_00221AE0, 3), 1);
    func_005071B8(func_004A2798(&D_00221AE0, 3), r->x14);
    r->x18 = func_0049A9D8(icon - 8, -1);
    func_00506590(func_004A2798(&D_00221AE0, 2), 1);
    func_005071B8(func_004A2798(&D_00221AE0, 0xE), r->x18);
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (j <= i) {
                func_00506590(func_004A2798(&D_00221AE0, D_003D2AE8[i][j]), 0x7546);
            } else {
                func_00506000(func_004A2798(&D_00221AE0, D_003D2AE8[i][j]), 0);
            }
        }
    }
    r->x8 = 1;
}
