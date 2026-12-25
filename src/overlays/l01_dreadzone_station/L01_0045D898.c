/* cflags: @divpad -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"

typedef struct Player Player;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(Player *, s32, s32, s32, s32);
} PlayerVt;

typedef struct {
    u8 pad0[0x1A4];
    s32 f1A4;
} Pad;

typedef struct Moby Moby;

struct Player {
    u8 pad0[0x14];
    PlayerVt *vt;
    u8 pad18[0xA0 - 0x18];
    vu0_q fA0;
    u8 padB0[0x2EC - 0xB0];
    Moby *f2EC;
    u8 pad2F0[0x2FE - 0x2F0];
    s16 f2FE;
    u8 pad300[0x3BA - 0x300];
    s16 f3BA;
    u8 pad3BC[0x25CC - 0x3BC];
    s32 f25CC;
    u8 pad25D0[0x2662 - 0x25D0];
    u8 f2662;
    u8 pad2663[0x2EF0 - 0x2663];
    void *f2EF0;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    Pad *f2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 f2F10;
};

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0xC];
    f32 f14;
    f32 f18;
    f32 f1C;
    u8 pad20[4];
    f32 f24;
    s32 f28;
    s32 f2C;
    f32 f30;
    s32 f34;
    u8 pad38[4];
    s32 f3C;
    u8 pad40[4];
    f32 f44;
    f32 f48;
    f32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[8];
    f32 f60;
    u8 pad64[4];
    f32 f68;
    Player *f6C;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 f20;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31[0x60 - 0x31];
    s32 f60;
    u8 pad64[0xAC - 0x64];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
    u8 padBF[0xF0 - 0xBF];
    vu0_q rot;
};

typedef struct {
    vu0_q rows[3];
} Damage;

typedef struct {
    s32 f0;
    u8 pad4[0x18];
} Slot;

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
} View;

extern s32 D_0021DDB4;
extern s32 D_0021DE10;
extern s32 D_0021EBDC;
extern u8 D_00222A9C[4];
extern s32 D_00222B50[2];
extern Moby *D_00222D14;
extern View D_00230280;
extern Player *D_003660F8[];
extern Slot D_003B6F78[];
extern f32 D_00222A60;

extern void func_004493E8(void *, void (*)(Moby *), Moby *);
extern void func_004494E8(s32, s32);
extern s32 func_004534D0(s32 *);
extern f32 func_00453940(f32);
extern s32 func_00453C68(s32, s32, f32);
extern f32 func_00472690(void);
extern void func_00473A88(Moby *, s32, s32);
extern void func_004742B0(Damage *, Moby *, s32, vu0_q, f32);
extern f32 func_004757A0(f32 *, f32, f32);
extern s32 func_0047B7F8(s32, s32, s32);
extern s32 func_004E1F90(s32, s32, Moby *);
extern void func_0051FDC0(Player *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern s32 func_00525120(Player *);
extern s32 func_L00_005A7230(vu0_q *, s32, void *, Damage *, f32);
extern void func_L00_005CF6B8(s32, s32);
extern void func_L01_0045E510(Moby *);
extern void func_L01_0045E590(Player *, f32);
extern void func_L01_0045E690(Player *);
extern void func_L01_0045E718(Moby *);
extern void func_L01_0045E880(Moby *);
extern void func_L01_0045E9E8(Moby *, f32);
extern void func_L01_00591C18(Moby *, s32, s32);
extern void func_L01_005D72F8(s32, s32);
extern void func_L01_0068B198(Player *, vu0_q *, s32, f32);

/* Whether the teleporter leads to a place in the same part of the level. */
static __inline__ s32 stays_here(Vars *vars) {
    return vars->f2C < 0;
}

/* Marks the state as entered; whether it was not yet. */
static __inline__ s32 entered(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ void set_point(vu0_q *v, vu0_q to) {
    *v = to;
}

/* Raises a point. */
static __inline__ void add_to_z(vu0_q *v, vu0_q z) {
    *v = vu0_add_z(*v, z);
}

/* The distance between two points on the ground plane. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    a = vu0_sub_xyz(a, b);
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(a, a)), saved));
}

/* Updates a teleporter: waits for a player to step on it and press the button, fades the player out, moves the player to
 * the teleporter it leads to (after loading another part of the level when one is set) and fades the player in again. */
void func_L01_0045D898(Moby *moby) {
    Vars *vars = moby->vars;

    if (D_0021DDB4 == 2 && moby->f20 != 8) {
        func_L01_00591C18(moby, 1, -1);
    }
    switch (moby->f20) {
    case 0:
        moby->f30 = 255;
        func_00473A88(moby, 1, -1);
        break;
    case 1:
        if (vars->f44 >= 0.0f) {
            vars->f44 -= 0.05f;
            D_00222A60 = vars->f44;
        }
        if (vars->f0 != -1) {
            s32 i;
            Player *player;

            for (i = 0, player = D_003660F8[0]; i < 10; i++, player = D_003660F8[i]) {
                if (player != 0 && player->f2EC == moby && player->f2FE == 0 && player->f25CC != 20 &&
                    distance_xy(moby->pos, player->fA0) < 1.5f && player->f25CC != 125) {
                    func_0047B7F8(i, 12, 0x255B);
                    if ((player->f2F00->f1A4 & 0x10) && D_003B6F78[i].f0 == 12 && D_0021DDB4 != 2) {
                        Damage damage;

                        func_004E1F90(0, 0, moby);
                        vars->f48 = func_00472690();
                        vars->f4C = 0.029088823f;
                        vars->f14 = 0.3f;
                        vars->f60 = 0.8f;
                        vars->f18 = 0.8f;
                        vars->f1C = 1.0f;
                        vars->f68 = 1.0f;
                        func_L01_0068B198(player, &moby->pos, 0, *((f32 *)&moby->rot + 2));
                        func_004742B0(&damage, moby, 0x800, *(vu0_q *)D_00222B50, 20.0f);
                        func_L00_005A7230(&moby->pos, 0x800, player->f2EF0, &damage, 1.5f);
                        vars->f6C = player;
                        vars->f54 = 6;
                        func_00473A88(moby, 2, -1);
                    }
                }
            }
        }
        break;
    case 2: {
        s32 status = func_00525120(vars->f6C);

        vars->f6C->f3BA = 5;
        func_L01_005D72F8(vars->f6C->f2F10, 5);
        if (status == 2 || func_004534D0(&vars->f54)) {
            vars->f24 = 1.95f;
            vars->f50 = 60;
            func_00473A88(moby, 4, -1);
        } else if (status == 0) {
            func_00473A88(moby, 5, -1);
        }
        break;
    }
    case 4:
        vars->f6C->f3BA = 5;
        func_L01_005D72F8(vars->f6C->f2F10, 5);
        if (vars->f50 != 0) {
            func_004534D0(&vars->f50);
            if (vars->f50 % 10 == 0) {
                {
                    s32 i;

                    for (i = 0; i < 200; i++) {
                        func_L01_0045E718(moby);
                    }
                }
            }
            {
                s32 i;

                for (i = 0; i < (90 - vars->f50) / 8; i++) {
                    func_L01_0045E9E8(moby, 1.0f);
                }
            }
            func_L01_0045E9E8(moby, 1.0f);
            func_L01_0045E590(vars->f6C, vars->f50 / 60.0f);
            if (vars->f50 == 0) {
                vars->f44 = 0.6f;
                if (vars->f28 < 0 && vars->f2C < 0) {
                    D_00222A60 = 0.6f;
                }
                D_00230280.f20 = 0.1f;
                D_00230280.f28 = 40;
                D_00230280.f2C = 0;
                vars->f6C->f2662 = 1;
                vars->f6C->vt->f3C(vars->f6C, 0, 1, 0, 1);
                vars->f50 = 80;
                func_00473A88(moby, 3, -1);
            }
        }
        break;
    case 3:
        vars->f6C->f3BA = 5;
        func_L01_005D72F8(vars->f6C->f2F10, 5);
        if (vars->f44 >= 0.0f) {
            vars->f44 -= 0.05f;
            D_00222A60 = vars->f44;
        }
        if (vars->f50 != 0) {
            {
                s32 i;

                for (i = 0; i < (vars->f50 - 8) / 8; i++) { func_L01_0045E9E8(moby, vars->f50 / 80.0f); }
            }
            vars->f6C->vt->f3C(vars->f6C, 0, 1, 0, 1);
            vars->f6C->f2662 = 1;
            func_004534D0(&vars->f50);
        } else {
            vars->f6C->f2662 = 1;
            if (vars->f28 >= 0 || vars->f2C >= 0) {
                func_00473A88(moby, 6, -1);
                if (D_0021DE10 == 1 || D_0021DE10 == 21) {
                    /* FAKEMATCH: the disc tests the level here and does nothing with it. Only an insn in the arm keeps
                     * jump2 from sending the first branch past the arm's jump once cross-jumping has emptied the block. */
                    __asm__("");
                }
            } else {
                vu0_q pos;
                Moby *target = &D_00222D14[vars->f0];
                Vars *there;

                if (vars->f4 != -1) {
                    target = &D_00222D14[vars->f4];
                }
                there = target->vars;
                set_point(&pos, target->pos);
                func_004494E8(16, 0);
                pos = vu0_add_z(pos, vu0_const_x(0x3E4CCCCD));
                func_0051FDC0(vars->f6C, &pos, &target->rot, 0, 1, 1, 0, 1);
                vars->f24 = 1.95f;
                func_004E1F90(1, 0, target);
                there->f24 = 0.0f;
                there->f48 = vars->f48;
                there->f4C = vars->f4C;
                there->f60 = vars->f60;
                there->f14 = vars->f14;
                there->f18 = vars->f18;
                there->f1C = vars->f1C;
                there->f6C = vars->f6C;
                target->f20 = 5;
                target->vars->f50 = 60;
                func_L01_0045E690(vars->f6C);
                func_00473A88(moby, 1, -1);
            }
        }
        break;
    case 5:
        if (vars->f24 < 1.95f) {
            if (vars->f50 != 0) {
                vars->f6C->vt->f3C(vars->f6C, 0, 1, 0, 1);
                vars->f6C->f2662 = 1;
                func_004534D0(&vars->f50);
                if (vars->f50 % 10 == 0) {
                    {
                        s32 i;

                        for (i = 0; i < 200; i++) {
                            func_L01_0045E880(moby);
                        }
                    }
                }
                {
                    s32 i;

                    for (i = 0; i < (90 - vars->f50) / 8; i++) {
                        func_L01_0045E9E8(moby, 1.0f);
                    }
                }
                if (vars->f50 == 0) {
                    func_L01_0045E690(vars->f6C);
                    vars->f44 = 0.6f;
                    if (vars->f28 < 0 && vars->f2C < 0) {
                        D_00222A60 = 0.6f;
                    }
                    D_00230280.f20 = 0.1f;
                    D_00230280.f28 = 40;
                    D_00230280.f2C = 0;
                    vars->f6C->f2662 = 0;
                    vars->f6C->vt->f3C(vars->f6C, 0, 1, 0, 1);
                    func_00473A88(moby, 1, -1);
                }
            }
            func_004757A0(&vars->f24, 1.95f, 0.016666668f);
        } else {
            func_00473A88(moby, 1, -1);
        }
        break;
    case 7:
        vars->f6C->f3BA = 5;
        func_L01_005D72F8(vars->f6C->f2F10, 5);
        if (entered(moby)) {
            vars->f30 = 0.0f;
        }
        vars->f30 += 0.02f;
        vars->f6C->f2662 = 1;
        if (vars->f30 >= 1.2f) {
            vars->f6C->vt->f3C(vars->f6C, 0, 1, 0, 1);
            vars->f50 = 80;
            func_00473A88(moby, 5, -1);
            vars->f24 = 0.0f;
            func_004E1F90(1, 0, moby);
        }
        func_004493E8(D_00222A9C, func_L01_0045E510, moby);
        break;
    case 6:
        vars->f6C->f3BA = 5;
        func_L01_005D72F8(vars->f6C->f2F10, 5);
        if (entered(moby)) {
            vars->f30 = 1.0f;
            if (vars->f2C >= 0) {
                D_0021EBDC = 1;
                func_00473A88(moby, 8, -1);
                break;
            }
        }
        if (stays_here(vars)) {
            vars->f30 -= 0.02f;
            vars->f6C->f2662 = 1;
            if (vars->f30 <= -0.2f) {
                vu0_q pos;
                Moby *target = &D_00222D14[vars->f0];

                target->vars->f6C = vars->f6C;
                target->f20 = 7;
                func_00473A88(moby, 1, -1);
                vars->f24 = 1.95f;
                if (vars->f34 >= 0) {
                    if (vars->f28 >= 0) {
                        func_L00_005CF6B8(vars->f28, vars->f34);
                    }
                } else if (vars->f28 >= 0) {
                    func_L00_005CF6B8(vars->f28, 0);
                }
                pos = target->pos;
                add_to_z(&pos, vu0_const_x(0x3E4CCCCD));
                func_0051FDC0(vars->f6C, &pos, &target->rot, -1, 1, 1, 0, 1);
                func_00473A88(moby, 1, -1);
            }
            func_004493E8(D_00222A9C, func_L01_0045E510, moby);
        }
        break;
    }
    if (func_004534D0(&vars->f3C)) {
        vars->f3C = 60;
    }
    moby->f60 = func_00453C68(0x80B0B0B0, 0x80505050, func_00453940(vars->f3C * 6.2831855f / 60.0f) * 0.5f + 0.5f);
}
