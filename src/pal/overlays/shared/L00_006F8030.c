/* cflags: @divpad -mvu0-use-vf0-vf3 -G16 */
#include "common.h"
#include "vu0.h"

typedef struct Hero Hero;
typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x3C];
    s32 (*f3C)(Hero *, s32, s32, s32, s32);
    u8 pad40[0x58 - 0x40];
    s32 (*f58)(Hero *, s32);
} HeroVt;

struct Hero {
    u8 pad0[0x14];
    HeroVt *f14;
    u8 pad18[0xA0 - 0x18];
    vu0_q fA0;
    u8 padB0[0x3BA - 0xB0];
    s16 f3BA;
    u8 pad3BC[0x25CC - 0x3BC];
    s32 f25CC;
    u8 pad25D0[0x2662 - 0x25D0];
    u8 f2662;
    u8 pad2663[0x2E20 - 0x2663];
    f32 f2E20;
    u8 pad2E24[0x2F14 - 0x2E24];
    s32 f2F14;
};

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x46 - 0x14];
    u8 f46;
} MobyClass;

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
} PadVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x24 - 0x21];
    MobyClass *f24;
    u8 pad28[0x2C - 0x28];
    u8 f2C;
    u8 pad2D[0x34 - 0x2D];
    u16 f34;
    u8 pad36[0x67 - 0x36];
    u8 f67;
    u8 pad68[0x6A - 0x68];
    u16 f6A;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    PadVars *fAC;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
    u8 padBE[0xF0 - 0xBE];
    vu0_q fF0;
};

typedef struct {
    u8 pad0[8];
    f32 f8;
    u8 padC[0x2C - 0xC];
    f32 f2C;
    u8 pad30[0x8C - 0x30];
    void (*f8C)(Moby *);
    void (*f90)(Moby *);
    u8 pad94[0xA8 - 0x94];
    void (*fA8)(Moby *);
} Kind;

typedef struct {
    u8 pad0[0x20];
    vu0_q f20[(0x210 - 0x20) / 16];
    vu0_q f210;
    vu0_q f220;
    u8 pad230[0x270 - 0x230];
    vu0_q f270;
    vu0_q f280;
    u8 pad290[0x2B0 - 0x290];
    Moby *f2B0;
    u8 pad2B4[0x2B8 - 0x2B4];
    Hero *f2B8;
    Hero *f2BC;
    u8 pad2C0[0x2CC - 0x2C0];
    s32 f2CC;
    s32 f2D0;
    s32 f2D4;
    s32 f2D8;
    u8 pad2DC[0x2E8 - 0x2DC];
    f32 f2E8;
    u8 pad2EC[0x2F8 - 0x2EC];
    s32 f2F8;
    u8 f2FC;
    u8 f2FD;
    u8 f2FE;
    u8 pad2FF;
    s32 f300;
    s32 f304;
    u8 pad308[0x30C - 0x308];
    s32 f30C;
    u8 pad310[0x320 - 0x310];
    s32 f320;
    Kind *f324;
    u8 pad328[0x330 - 0x328];
    Moby *f330;
    Moby *f334;
    u8 pad338[0x340 - 0x338];
} Vehicle;

typedef struct {
    u8 pad0[0x218];
    s32 f218;
    u8 pad21C[0x250 - 0x21C];
    u8 f250;
    u8 pad251[3];
    s32 f254;
    u8 pad258[0x63C - 0x258];
    s16 f63C;
} Game;

typedef struct {
    u8 pad0[0x32];
    u8 f32;
} Rules;

extern Game D_001721E0;
extern Vehicle D_00345CC0[];
extern Hero *D_003367B8[];
extern Moby *D_L01_00247900[];
s32 D_00220E40 = 0;
extern s32 D_0021DE98;
extern s32 D_0021EE54;
extern Rules *D_0021E078;
extern vu0_q D_L00_00222390;
extern s32 D_221280;

extern void func_L00_006F68C8(u8 *);
extern void func_L00_006F7D78(Vehicle *);
extern s32 func_00453CE8(s32 *);
extern s32 func_00540958(Hero *);
extern void func_00474E58(Moby *, Moby *, f32, s32, vu0_q, vu0_q);
extern s32 func_00513820(Hero *);
extern void func_L00_006F7A78(Vehicle *, s32);
extern void func_0053E0A0(Vehicle *, u32, u16, s32);
extern Moby *func_L00_005B6FD8(s32 *, Moby *, Moby *, s32);
extern s32 func_L00_005A81B0(vu0_q *, f32, s32, Moby *, s32);
extern void *func_0046DD08(s32, s32, s32);
extern void func_0054C578(vu0_q *, vu0_q *, s32);
extern void func_00540998(Vehicle *);
extern void func_004778A8(Moby *, s32, s32, s32);
extern void func_00477AD0(Moby *, s32);
extern void func_0053F568(Vehicle *);
extern void func_L00_006F77E8(Vehicle *, s32);
extern void func_L00_006F6DA0(Vehicle *, u8 *);
extern void func_L00_006F7C50(Vehicle *);
extern void func_0053E800(Vehicle *, Hero *, s32, s32);
extern void func_0053E310(Vehicle *, Hero *, s32, s32);
extern void func_0051AA80(Hero *, s32);
extern void func_L00_006F7230(Hero *, s32);

/* Whether the player is alive and in a state that lets him act. */
#define CAN_ACT(h) \
    (!((h)->f2E20 <= 0.0f) && \
     (h)->f25CC != 0x39 && \
     (h)->f25CC != 0x68 && \
     (h)->f25CC != 0x6A && \
     (h)->f25CC != 0x76 && \
     (h)->f25CC != 0x7A && \
     (h)->f25CC != 0x7B && \
     (h)->f25CC != 0x7E && \
     (h)->f25CC != 0x7F && \
     (h)->f25CC != 0x94 && \
     (h)->f25CC != 0x99 && \
     func_00540958(h) == 0)

/* Whether the level is one that seats its players at once. */
static __inline__ s64 is_arena(void) {
    s32 arena = 0;

    if (D_0021DE98 == 0 || D_0021DE98 >= 0x28) {
        arena = 1;
    }
    return arena;
}

/* The distance between two points squared. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Hides a wreck. */
static __inline__ void hide(Vehicle *vehicle) {
    vehicle->f2B0->f98 = 0;
    vehicle->f2B0->f34 |= 0x41;
}

static __inline__ void set_mark(Hero *hero, s32 mark) {
    hero->f2662 = mark;
}

/* Per-frame update of all vehicles: keeps riders in the seated state, colours by team, sends unused vehicles that strayed back after two minutes, brings wrecks back, runs damage, movement and seats, then updates every player. */
void func_L00_006F8030(void) {
    u8 done = 0;
    s32 now = D_001721E0.f218;
    Vehicle *vehicle;
    Kind *kind;
    Hero *hero, *rider;
    Moby *moby;
    s32 i, k;

    func_L00_006F68C8(&done);
    for (i = 0; i < D_00220E40; i++) {
        vehicle = &D_00345CC0[i];
        if (vehicle == 0 || vehicle->f2B0 == 0) {
            continue;
        }
        if (vehicle->f2B0->f20 == 0xFE) {
            continue;
        }
        if (vehicle->f2B0->f20 == 0xFD) {
            continue;
        }
        kind = vehicle->f324;
        vehicle->f320 = vehicle->f320 + 1 <= 100 ? vehicle->f320 + 1 : 100;
        func_L00_006F7D78(vehicle);
        if (vehicle->f2B8 != 0 && (vehicle->f2FC == 0 || vehicle->f2B0->f67 == 0xB)) {
            vehicle->f2B8->f3BA = 2;
        }
        if (vehicle->f2BC != 0 && (vehicle->f2FD == 0 || vehicle->f2B0->f67 == 0xB)) {
            vehicle->f2BC->f3BA = 2;
        }
        if (vehicle->f320 > 60 && vehicle->f2E8 <= 0.0f && vehicle->f304 != 0 && vehicle->f2B0->f67 != 9 &&
            vehicle->f2B0->f67 != 10 && vehicle->f2B0->f67 != 11 && vehicle->f2B0->f67 != 7 && vehicle->f2B0->f67 != 8) {
            if (vehicle->f2B8 != 0) {
                vehicle->f2B8->f3BA = 2;
            }
            if (vehicle->f2BC != 0) {
                vehicle->f2BC->f3BA = 2;
            }
        }
        if (D_001721E0.f250 != 0) {
            func_00453CE8(&vehicle->f2F8);
            func_00453CE8(&vehicle->f300);
        }
        vehicle->f30C = 10;
        if (is_arena()) {
            if (vehicle->f2B8 != 0 && vehicle->f2B8->f25CC != 0x31 && vehicle->f2B0->fBC != 0x10C2 && CAN_ACT(vehicle->f2B8)) {
                vehicle->f2B8->f14->f3C(vehicle->f2B8, 0x31, 1, 0, 1);
                if (!(vehicle->f2D8 & 0x4800000)) {
                    vehicle->f2B8->f2662 = 1;
                }
            }
            if (vehicle->f2BC != 0 && vehicle->f2BC->f25CC != 0x31 && CAN_ACT(vehicle->f2BC)) {
                vehicle->f2BC->f14->f3C(vehicle->f2BC, 0x31, 1, 0, 1);
                if (!(vehicle->f2D8 & 0x4000000)) {
                    vehicle->f2BC->f2662 = 1;
                }
            }
        }
        if (D_0021EE54 == 1 && D_0021E078->f32 != 0 &&
            ((vehicle->f2B8 != 0 && vehicle->f2B8->f2F14 == 1) || (vehicle->f2BC != 0 && vehicle->f2BC->f2F14 == 1))) {
            f32 amount = 1.0f;

            if (vehicle->f2E8 > 5.0f) {
                amount = vehicle->f2E8 - 5.0f;
            }
            func_00474E58(vehicle->f2B0, 0, amount, 0x801, vehicle->f2B0->f10, D_L00_00222390);
        }
        if (vehicle->f2B8 != 0 || vehicle->f2BC != 0) {
            if (D_0021EE54 == 1) {
                s32 team = vehicle->f2B8 != 0 ? vehicle->f2B8->f2F14 : vehicle->f2BC->f2F14;

                func_L00_006F7A78(vehicle, vehicle->f2B8 != 0 ? func_00513820(vehicle->f2B8) : func_00513820(vehicle->f2BC));
                vehicle->f30C = team;
            } else {
                func_L00_006F7A78(vehicle, 0);
                vehicle->f30C = 0;
            }
            vehicle->f2CC = 0;
        } else {
            if (D_0021EE54 == 1) {
                if (vehicle->f2D8 & 0x400) {
                    if (vehicle->f2D8 & 0x100) {
                        func_L00_006F7A78(vehicle, 0);
                        vehicle->f30C = 0;
                    } else if (vehicle->f2D8 & 0x200) {
                        func_L00_006F7A78(vehicle, 1);
                        vehicle->f30C = 1;
                    } else {
                        func_L00_006F7A78(vehicle, 10);
                    }
                } else {
                    func_L00_006F7A78(vehicle, 10);
                }
            } else {
                func_L00_006F7A78(vehicle, 0);
                if (vehicle->f2B0->fBC != 0x263E) {
                    vehicle->f30C = 0;
                } else {
                    vehicle->f30C = 10;
                }
            }
            if (D_001721E0.f63C == 0 && vehicle->f2B0->f67 == 0 && D_0021EE54 == 1 &&
                distance2(vehicle->f270, vehicle->f2B0->f10) > 10.0f) {
                if (++vehicle->f2CC > 6000) {
                    vehicle->f2E8 = 0.0f;
                    func_0053E0A0(vehicle, 0xFFFFFFFF, 6, D_001721E0.f254);
                }
            }
        }
        moby = vehicle->f2B0;
        if (moby->f67 == 7) {
            func_00453CE8(&vehicle->f2D0);
            if (vehicle->f2D0 <= 0 && !(vehicle->f2D8 & 0x20000000)) {
                if (vehicle->f334 != 0 && vehicle->f330 == 0) {
                    vehicle->f330 = func_L00_005B6FD8(&D_221280, vehicle->f2B0, vehicle->f334, vehicle->f30C);
                    if (vehicle->f330 != 0) {
                        vehicle->f2D0 = 200;
                        if (kind->f8C != 0) {
                            kind->f8C(vehicle->f2B0);
                        } else {
                            hide(vehicle);
                        }
                    }
                }
                if (vehicle->f2D0 <= 0) {
                    s32 hit = 0;

                    if (vehicle->f330 == 0) {
                        if (D_0021EE54 == 1) {
                            hit = func_L00_005A81B0(&vehicle->f270, kind->f8 + 1.5f, 1, vehicle->f334, 0);
                        } else {
                            hit = func_L00_005A81B0(&vehicle->f270, kind->f8 + 1.0f, 1, vehicle->f334, 0);
                        }
                    }
                    if (hit == 0 || (hit == 1 && (func_0046DD08(D_L01_00247900[0]->fBC, 7, 12) != 0 ||
                                                 (D_L01_00247900[0]->f24 != 0 &&
                                                  (D_L01_00247900[0]->f24->f46 == 0 || D_L01_00247900[0]->f24->f46 == 0x16))))) {
                        vehicle->f2B0->f10 = vehicle->f270;
                        vehicle->f2B0->fF0 = vehicle->f280;
                        vehicle->f210 = vehicle->f270;
                        vehicle->f220 = vehicle->f280;
                        vehicle->f2B0->f98 = vehicle->f2B0->f24->f10;
                        vehicle->f2B0->f34 &= 0xFFBE;
                        vehicle->f2B0->f67 = 0;
                        vehicle->f304 = 0;
                        vehicle->f2B0->f2C = 0xFF;
                        func_0054C578(vehicle->f20, &vehicle->f2B0->f10, D_001721E0.f218);
                        vehicle->f2D8 |= 8;
                        func_00540998(vehicle);
                        if (kind->f90 != 0) {
                            kind->f90(vehicle->f2B0);
                        }
                        if (vehicle->f2D8 & 0x300) {
                            vehicle->f2D8 |= 0x400;
                        }
                        if (vehicle->f330 != 0) {
                            func_004778A8(vehicle->f2B0, 6, vehicle->f330->fAC->f1C, 0);
                            func_00477AD0(vehicle->f2B0, 0);
                        }
                    } else if (kind->f8C != 0) {
                        kind->f8C(vehicle->f2B0);
                    } else {
                        hide(vehicle);
                    }
                }
            } else if (kind->f8C != 0) {
                kind->f8C(vehicle->f2B0);
            } else {
                hide(vehicle);
            }
        } else if (moby->f67 == 8) {
            if (kind->f8C != 0) {
                kind->f8C(moby);
            } else {
                moby->f98 = 0;
                vehicle->f2B0->f34 |= 0x41;
            }
        } else if (moby->f67 != 10) {
            func_0053F568(vehicle);
            if (vehicle->f2B0->f67 != 10) {
                func_L00_006F77E8(vehicle, now);
                func_L00_006F6DA0(vehicle, &done);
                func_L00_006F7C50(vehicle);
                if (kind->fA8 != 0) {
                    kind->fA8(vehicle->f2B0);
                }
                func_00477AD0(vehicle->f2B0, 0);
            }
        } else {
            s32 limit = 150;

            if (D_0021EE54 == 1) {
                limit = 50;
            }
            if (limit >= moby->f6A) {
                goto next;
            }
            moby->f67 = 7;
            vehicle->f2D0 = vehicle->f2D4;
            vehicle->f2B0->f6A = 0;
            rider = vehicle->f2B8;
            if (rider != 0) {
                hero = rider;
                if (!(vehicle->f2D8 & 0x4800000)) {
                    if (hero->f14->f58(hero, 0x94)) {
                        hero->f14->f3C(hero, 0x94, 0, 0, 0);
                    } else {
                        hero->f14->f3C(hero, 0x76, 0, 0, 0);
                    }
                    set_mark(rider, 2);
                }
                func_0053E800(vehicle, rider, 0, 0);
                if (!(vehicle->f2D8 & 0x4800000)) {
                    if (rider->f14->f58(rider, 0x94)) {
                        func_0051AA80(rider, 0);
                        set_mark(rider, 2);
                    } else {
                        rider->f14->f3C(rider, 0x76, 0, 0, 0);
                        set_mark(rider, 2);
                    }
                    if (vehicle->f2FE != 0) {
                        rider->fA0 = vu0_add_z(rider->fA0, vu0_float_x(kind->f2C * 0.9f));
                        vehicle->f2FE = 0;
                    }
                }
            }
            rider = vehicle->f2BC;
            if (rider != 0) {
                hero = rider;
                if (!(vehicle->f2D8 & 0x4000000)) {
                    if (hero->f14->f58(hero, 0x94)) {
                        hero->f14->f3C(hero, 0x94, 0, 0, 0);
                    } else {
                        hero->f14->f3C(hero, 0x76, 0, 0, 0);
                    }
                    set_mark(rider, 2);
                }
                func_0053E310(vehicle, rider, 0, 0);
                if (!(vehicle->f2D8 & 0x4000000)) {
                    if (rider->f14->f58(rider, 0x94)) {
                        func_0051AA80(rider, 0);
                        set_mark(rider, 2);
                    } else {
                        rider->f14->f3C(rider, 0x76, 0, 0, 0);
                        set_mark(rider, 2);
                    }
                }
            }
        }
    next:
        if (vec_z(vehicle->f2B0->f10) <= 0.1f) {
            vehicle->f2B0->f10 = vu0_set_z(vehicle->f2B0->f10, vu0_const_x(0x3DCCCCCD));
        }
        vehicle->f2B0->f6A++;
    }
    for (k = 0, hero = D_003367B8[0]; k < 10; hero = D_003367B8[++k]) {
        if (hero != 0) {
            func_L00_006F7230(hero, done);
        }
    }
}
