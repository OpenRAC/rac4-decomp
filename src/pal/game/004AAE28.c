#include "common.h"
#include "vu0.h"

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

extern State D_00308C80[];
extern Profile D_001DFDF0[];
extern s32 D_0021DAC8[2];
extern s32 D_0021DE98;
extern s32 D_0021EE54;
extern Progress D_001F1480;
extern s32 D_001723F8[];

extern s32 func_0045E168(s32, s32, s32);
extern s32 func_0045E850__pal(s32);
extern void func_00497780(void *, s32);
extern f32 func_00498038(void *, s32);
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
extern void func_004AC740(s32);
extern void func_004ACC90(void);
extern void func_004ACD90(void);
extern void func_004AD650(void);
extern void func_004AD740(void);
extern void func_00502520(s32);
extern s32 func_00505238(s32, s32);
extern s32 func_00505410(s32, f32);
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
    return func_00498038(value, target);
}

/* The button layout in the profile of a seat. */
static __inline__ u8 style_of(s32 seat) {
    Profile *profile = &D_001DFDF0[D_0021DAC8[seat]];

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
    D_00308C80[index].flags |= 0xE;
    if (D_0021EE54 == 1) {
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
    if (D_0021EE54 == 1 && style_of(player->f2FEA) == 1 &&
        !has(D_001F1480.f24C8, 1 << ((D_0021DE98 - 1) % 20)) && D_001723F8[0] > 60000) {
        func_0045E168(0x2999, 0x310, 2);
    }
    switch (D_00308C80[index].state) {
    case 0:
        if (!fade(&D_00308C80[index].fC, 1.0f)) {
            func_00497780(&D_00308C80[index], 2);
        }
        func_004AB788();
        break;
    case 1:
        if (!fade(&D_00308C80[index].fC, 0.0f)) {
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
                    func_00497780(&D_00308C80[index], 3);
                    if (D_0021EE54 == 1 && style_of(player->f2FEA) == 1) {
                        D_001F1480.f24C8 |= 1 << ((D_0021DE98 - 1) % 20);
                    }
                }
            }
        }
        break;
    case 3:
        func_004985F0(5);
        if (D_00308C80[index].fC < 1.0f) {
            D_00308C80[index].fC = 1.0f;
            func_004AB788();
        }
        func_00498538(index, 8);
        if (D_00308C80[index].f158 != -1) {
            func_00498538(index, 0x10);
        }
        func_00497780(&D_00308C80[index], 4);
    case 4:
        D_00308C80[index].flags |= 1;
        if (slide(&D_00308C80[index].f10, 1) == 0.0f) {
            if (D_0021EE54 != 1) {
                Item *item = func_0054BF98();

                if (item != 0 && item->f10 != 0) {
                    func_00505238(0x70011, func_0045E850__pal(item->f10));
                } else {
                    func_00505238(0x70011, 0);
                }
                D_00308C80[index].f14 = 0.0f;
                func_00505410(0x70011, D_00308C80[index].f14);
            }
            if (D_00308C80[index].f158 != -1) {
                func_00497780(&D_00308C80[index], 6);
            } else {
                func_00497780(&D_00308C80[index], 5);
            }
        }
        break;
    case 6:
        player->f3BA = 30;
        func_00498090(index, 30, 3);
        D_00308C80[index].flags |= 0x10;
        if (func_004ABFE8(D_00308C80[index].f16C) == 0 && func_004AC260(0x2000) == 0 && func_004AC260(0x4000) == 0 &&
            func_004AC260(0x8000) == 0 && func_004AC260(0x1000) == 0) {
            D_00308C80[index].f16C = -1;
        }
        if (func_004980B0(index, 3)) {
            if (player->f2F00->f1B4 & 0x10) {
                if (!(D_00308C80[index].f164 & 1)) {
                    func_004ABEA0(index);
                }
            } else if (player->f2F00->f1B4 & 0x20) {
                if (!(D_00308C80[index].f164 & 2)) {
                    func_004AC610(-1);
                }
            } else if (player->f2F00->f1B4 & 0x40) {
                if (D_00308C80[index].f16C >= 0) {
                    func_004AC610(D_00308C80[index].f16C);
                }
            } else if (player->f2F00->f1A4 & 0xF000) {
                if (func_004AC260(player->f2F00->f1A4 & 0xF000)) {
                    func_004985F0(0);
                }
            }
        }
        break;
    case 5:
        if (D_0021EE54 != 1) {
            func_0045E168(0x30AD, 0x6E7, 2);
            if (D_00308C80[index].f14 < 1.0f) {
                D_00308C80[index].f14 = fmin_asm(D_00308C80[index].f14 + 0.15f, 1.0f);
                func_00505410(0x70011, D_00308C80[index].f14);
            }
        }
        if ((player->f2F00->f1A4 & button) && func_004980B0(index, 3)) {
            if (((player->f2F00->f1A4 & 0x100) && (button & 0x100)) ||
                (fabs_asm(player->f2F00->f144) <= 0.0f && fabs_asm(player->f2F00->f140) <= 0.0f)) {
                func_00497780(&D_00308C80[index], 7);
            }
        }
        break;
    case 7:
        func_004985F0(6);
        func_00498560(index, 0x18);
        func_00497780(&D_00308C80[index], 8);
    case 8:
        D_00308C80[index].flags |= 1;
        if (D_0021EE54 != 1 && D_00308C80[index].f14 > 0.0f) {
            D_00308C80[index].f14 = fmax_asm(D_00308C80[index].f14 - 0.15f, 0.0f);
            func_00505410(0x70011, D_00308C80[index].f14);
        }
        if (slide(&D_00308C80[index].f10, 0) == 0.0f) {
            func_00497780(&D_00308C80[index], 2);
        }
        break;
    }
    if (D_00308C80[index].flags & 0x20) {
        func_004AD650();
    }
    if (D_00308C80[index].flags & 1) {
        func_004AD740();
    }
    if (D_00308C80[index].flags & 2) {
        func_004AC740(0);
    }
    if (D_00308C80[index].flags & 4) {
        func_004ACC90();
    }
    if (D_00308C80[index].flags & 8) {
        func_004ACD90();
    }
    if (D_00308C80[index].flags & 0x10) {
        func_004AC078();
    }
    D_00308C80[index].flags = 0;
}
