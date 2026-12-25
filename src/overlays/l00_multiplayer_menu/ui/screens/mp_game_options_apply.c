#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
typedef struct Type2 {
    char pad0[0xA8];
    s32 (*fA8)(Type1 *);
    char padAC[0xD8 - 0xAC];
    s32 (*fD8)(Type1 *);
} Type2;
struct Type1 {
    char pad0[0x58];
    Type2 *f58;
};
typedef struct MpGameOptionsRows {
    char pad0[0xB8];
    Type1 *fB8;
    Type1 *fBC;
    Type1 *fC0;
    Type1 *fC4;
    Type1 *fC8;
    Type1 *fCC;
    Type1 *fD0;
    Type1 *fD4;
    Type1 *fD8;
    Type1 *fDC;
    Type1 *fE0;
    Type1 *fE4;
    Type1 *fE8;
    Type1 *fEC;
    Type1 *fF0;
    Type1 *fF4;
    Type1 *fF8;
    Type1 *fFC;
    Type1 *f100;
    Type1 *f104;
    Type1 *f108;
    Type1 *f10C;
    Type1 *f110;
    Type1 *f114;
    Type1 *f118;
    Type1 *f11C;
    Type1 *f120;
    Type1 *f124;
    Type1 *f128;
    Type1 *f12C;
    char pad130[0x2A0 - 0x130];
    u8 f2A0[0x14];
    u8 f2B4[4];
} MpGameOptionsRows;

extern void func_0015A170(s32);
extern void func_0015AA58(void);
extern void func_001608D0(s32);
extern s32 func_00764D50(void);
extern s32 func_00764D58(s32);
extern s16 func_L00_00764420(s32);
extern s32 *func_L00_00764E48(s32);
typedef struct Type4 {
    u8 pad0[0x1C];
    s32 f1C;
    u8 pad20[0x228 - 0x20];
    s32 f228;
    u8 pad22C[0x258 - 0x22C];
    s32 f258;
    s32 f25C;
    u8 f260;
    u8 pad261[0x6C9 - 0x261];
    u8 f6C9;
} Type4;
extern Type4 D_172160;
typedef struct Type5 {
    s8 b[0x3C];
    s32 f3C;
} Type5;
extern Type5 D_1737E8;
extern u8 *match_setup;

#define GA8(o) ((o)->f58->fA8(o))
#define GD8(o) ((o)->f58->fD8(o))

/* Copies the values of the game rules screen into the game settings block and records the chosen
   mode and level for the match. */
void mp_game_options_apply(MpGameOptionsRows *menu) {
    s32 mode;
    s32 v;
    s16 level_id;
    s32 *p;
    s32 i;
    s32 any_team_weapon;
    s32 weapon_flags;
    s32 j;
    s32 k;
    s32 m;
    s32 n;

    mode = 2;
    if (GA8(menu->fB8) == 0) {
        func_001608D0(0);
        mode = 0;
        D_1737E8.b[0x29] = GD8(menu->fDC);
        D_1737E8.b[0x1B] = GD8(menu->fE0) / 10;
        D_1737E8.b[0x26] = GD8(menu->fE4);
        D_1737E8.b[0x24] = GD8(menu->fE8);
        D_1737E8.b[0x2A] = GA8(menu->fEC) != 1;
        D_1737E8.b[0x16] = GA8(menu->fF0) != 0;
        D_1737E8.b[0x23] = GA8(menu->fF0) == 1;
        D_1737E8.b[0xA] = GA8(menu->fF0) == 2;
        D_1737E8.b[0x18] = 0;
    } else if (GA8(menu->fB8) == 1) {
        func_001608D0(3);
        mode = 3;
        D_1737E8.b[0x1D] = GD8(menu->f110) / 30;
        D_1737E8.b[0x2C] = GD8(menu->f114);
        D_1737E8.b[0x22] = GA8(menu->f118);
        D_1737E8.b[0x2D] = GA8(menu->f11C);
        D_1737E8.b[0x2E] = GD8(menu->f120);
        D_1737E8.b[0x18] = GD8(menu->fC0);
    } else if (GA8(menu->fB8) == 2) {
        func_001608D0(4);
        D_1737E8.b[0x19] = GD8(menu->f124);
        D_1737E8.b[0x18] = GD8(menu->fC0);
        switch (GA8(menu->f128)) {
        case 0:
            D_1737E8.b[0x34] = 0;
            D_1737E8.b[0x35] = 0;
            break;
        case 1:
            D_1737E8.b[0x34] = 1;
            D_1737E8.b[0x35] = 1;
            break;
        case 2:
            D_1737E8.b[0x34] = 1;
            D_1737E8.b[0x35] = 0;
            break;
        }
        switch (GA8(menu->f12C)) {
        case 0:
            D_1737E8.b[0x33] = 0;
            break;
        case 1:
            D_1737E8.b[0x33] = 2;
            break;
        case 2:
            D_1737E8.b[0x33] = 4;
            break;
        case 3:
            D_1737E8.b[0x33] = 6;
            break;
        }
        mode = 4;
    } else if (GA8(menu->fB8) == 3) {
        func_001608D0(1);
        mode = 1;
        D_1737E8.b[0x1A] = GD8(menu->f100);
        D_1737E8.b[0x37] = GA8(menu->f104) == 0;
        D_1737E8.b[0x39] = GA8(menu->f108);
        D_1737E8.b[0x3A] = GA8(menu->f10C);
        D_1737E8.b[0x18] = GD8(menu->fC0);
    } else if (GA8(menu->fB8) == 4) {
        func_001608D0(2);
        v = GA8(menu->fF8);
        if (v == 1) {
            D_1737E8.b[0x24] = -1;
            D_1737E8.b[0x1E] = v;
            D_1737E8.b[0x19] = 0;
        } else {
            v = GD8(menu->fF4);
            D_1737E8.b[0x24] = 6;
            D_1737E8.b[0x19] = v;
            D_1737E8.b[0x1E] = 0;
        }
        mode = 2;
        D_1737E8.b[0x22] = GA8(menu->fFC);
        D_1737E8.b[0x18] = GD8(menu->fC0);
    }

    level_id = func_L00_00764420(GA8(menu->fBC));
    m = GA8(menu->fC4);
    if (m == 0) {
        D_1737E8.b[0x31] = 0;
    } else if (m == 1) {
        D_1737E8.b[0x31] = m;
    } else if (m == 2) {
        D_1737E8.b[0x31] = m;
    }
    D_1737E8.b[0x2F] = GA8(menu->fCC) != 0;
    D_1737E8.b[0x30] = GA8(menu->fCC) == 2;
    D_1737E8.b[0x1F] = GA8(menu->fD0) == 1;
    D_1737E8.b[0x21] = GA8(menu->fD4) != 0;
    D_1737E8.b[0x20] = GA8(menu->fD8) != 0;

    p = func_L00_00764E48(GA8(menu->fBC));
    for (i = 0; i < 4; i++, p++) {
        if (*p == 0 || GA8(menu->fC8) == 0) {
            menu->f2B4[i] = 0;
        }
    }
    any_team_weapon = 0;
    for (j = 0; j < 4; j++) {
        if (menu->f2B4[j] == 1) {
            any_team_weapon = 1;
        }
    }
    D_1737E8.b[0xD] = any_team_weapon;
    D_1737E8.b[0x2] = menu->f2B4[0];
    D_1737E8.b[0x0] = menu->f2B4[1];
    D_1737E8.b[0x1] = menu->f2B4[2];
    D_1737E8.b[0x3] = menu->f2B4[3];
    D_1737E8.b[0x4] = GA8(menu->fC8);
    D_1737E8.b[0x5] = GA8(menu->fC8);
    weapon_flags = 0x46002;
    if (GA8(menu->fD0) != 2) {
        weapon_flags = 0x66002;
    }
    for (k = 0; k < func_00764D50(); k++) {
        n = func_00764D58(k);
        weapon_flags |= menu->f2A0[n] << n;
    }
    D_1737E8.f3C = weapon_flags;
    D_172160.f258 = 1;
    D_172160.f25C = 1;
    D_172160.f1C = 1;
    D_172160.f228 = 0;
    D_172160.f6C9 = 0;
    func_0015A170(0);
    func_0015AA58();
    D_172160.f260 = 0;
    match_setup[0x1A9] = mode;
    *(s16 *)(match_setup + 0x1A4) = level_id;
}
