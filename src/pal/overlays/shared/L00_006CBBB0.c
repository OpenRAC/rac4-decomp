/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct Hero Hero;
typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x3C];
    s32 (*f3C)(Hero *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*f4C)(Hero *);
} HeroVt;

typedef struct {
    u8 pad0[0x1C];
    s32 (*f1C)(void *, s32);
} ObjVt;

typedef struct {
    u8 pad0[0x14];
    ObjVt *f14;
} Obj510;

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} MobyClass;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x23 - 0x20];
    u8 f23;
    MobyClass *f24;
    u8 pad28[0x70 - 0x28];
    f32 f70;
    u16 f74;
    u8 pad76[0xB8 - 0x76];
    Moby *fB8;
    s16 fBC;
    u8 padBE[0xC0 - 0xBE];
    vu0_q fC0[3];
};

typedef struct {
    u8 pad0[0x1A0];
    s32 f1A0;
    u8 pad1A4[0x1D4 - 0x1A4];
    s32 f1D4;
} Sub2F00;

typedef struct {
    s32 w;
    u8 pad4[0xC];
} Timer16;

struct Hero {
    u8 pad0[0x14];
    HeroVt * f14;
    u8 pad18[0x8];
    vu0_q f20[4];
    u8 pad60[0x40];
    vu0_q fA0;
    u8 padB0[0x30];
    vu0_q fE0;
    vu0_q fF0;
    u8 pad100[0x10];
    vu0_q f110;
    u8 pad120[0x10];
    vu0_q f130;
    u8 pad140[0x10];
    vu0_q f150;
    u8 pad160[0x50];
    f32 f1B0;
    u8 pad1B4[0x10];
    f32 f1C4;
    u8 pad1C8[0x18];
    vu0_q f1E0;
    u8 pad1F0[0x1C];
    Moby * f20C;
    u8 pad210[0x70];
    vu0_q f280;
    u8 pad290[0x3C];
    f32 f2CC;
    u8 pad2D0[0x1C];
    Moby * f2EC;
    s32 f2F0;
    u8 pad2F4[0xA];
    s16 f2FE;
    u8 pad300[0x70];
    s32 f370;
    s32 f374;
    s32 f378;
    s32 f37C;
    s32 f380;
    s32 f384;
    s16 f388;
    s16 f38A;
    s32 f38C;
    s32 f390;
    s32 f394;
    s32 f398;
    s16 f39C;
    s16 f39E;
    s16 f3A0;
    s16 f3A2;
    u8 pad3A4[0x2];
    s16 f3A6;
    s16 f3A8;
    s16 f3AA;
    s16 f3AC;
    s16 f3AE;
    s16 f3B0;
    u8 pad3B2[0x2];
    s32 f3B4;
    s16 f3B8;
    s16 f3BA;
    s16 f3BC;
    s16 f3BE;
    s16 f3C0;
    s16 f3C2;
    s16 f3C4;
    s16 f3C6;
    s16 f3C8;
    s16 f3CA;
    s16 f3CC;
    s16 f3CE;
    s16 f3D0;
    s16 f3D2;
    s16 f3D4;
    s16 f3D6;
    s16 f3D8;
    s16 f3DA;
    u8 pad3DC[0x4];
    s16 f3E0;
    s16 f3E2;
    u8 pad3E4[0x4];
    s32 f3E8;
    f32 f3EC;
    s32 f3F0;
    s32 f3F4;
    u8 pad3F8[0x6];
    s16 f3FE;
    u8 pad400[0x2];
    s16 f402;
    s16 f404;
    s16 f406;
    s16 f408;
    s16 f40A;
    u8 pad40C[0x4];
    s16 f410;
    s16 f412;
    u8 pad414[0x4];
    s16 f418;
    u8 pad41A[0x2];
    s16 f41C;
    s16 f41E;
    s16 f420;
    s16 f422;
    u8 pad424[0x1D0];
    s16 f5F4;
    u8 pad5F6[0x14EA];
    s32 f1AE0;
    u8 pad1AE4[0xAE0];
    f32 f25C4;
    u8 pad25C8[0x4];
    s32 f25CC;
    u8 pad25D0[0x4];
    s32 f25D4;
    u8 pad25D8[0x81];
    u8 f2659;
    u8 f265A;
    u8 pad265B[0x8];
    u8 f2663;
    u8 pad2664[0x9];
    u8 f266D;
    u8 pad266E[0x4];
    u8 f2672;
    u8 pad2673[0x7D];
    vu0_q f26F0[32];
    u8 pad28F0[0x388];
    s32 f2C78;
    s32 f2C7C;
    u8 pad2C80[0x104];
    Timer16 f2D84[4];
    u8 pad2DC4[0x5C];
    f32 f2E20;
    f32 f2E24;
    f32 f2E28;
    u8 pad2E2C[0x28];
    s16 f2E54;
    u8 pad2E56[0x80];
    u8 f2ED6;
    u8 pad2ED7[0x9];
    s32 f2EE0;
    u8 pad2EE4[0xC];
    Moby * f2EF0;
    u8 pad2EF4[0xC];
    Sub2F00 * f2F00;
    u8 pad2F04[0xC];
    s32 f2F10;
    s32 f2F14;
    u8 pad2F18[0x34];
    Moby * f2F4C;
    u8 pad2F50[0x60];
    f32 f2FB0;
    s32 f2FB4;
    u8 f2FB8;
    u8 pad2FB9[0x7];
    f32 f2FC0;
    u8 f2FC4;
    u8 pad2FC5[0x4];
    u8 f2FC9;
    u8 f2FCA;
};

typedef struct {
    u8 pad0[0x12];
    s16 f12;
    u8 pad14[0x1E - 0x14];
    u8 f1E;
} PlayerXp;

typedef struct {
    u8 pad0[0x32];
    s8 f32;
    u8 pad33[1];
    s8 f34;
    s8 f35;
} Cfg;

typedef struct {
    u8 pad0[0x2F00];
    s32 f2F00;
} Player343;

typedef struct {
    u8 pad0[0x2B0];
    Moby *f2B0;
    u8 pad2B4[4];
    Hero *f2B8;
    u8 pad2BC[0x2F0 - 0x2BC];
    f32 f2F0;
} Vehicle;

typedef struct {
    s32 (*f0)(Moby *, Moby *, Hero *);
    u8 pad4[0x14 - 4];
    f32 f14;
    f32 f18;
    u8 pad1C[0x88 - 0x1C];
    Vehicle *(*f88)(Moby *);
} Hook;

extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern s32 D_L00_0021DE3C;
typedef struct { s32 v; } Word;
extern Word D_L00_0021DE40;
typedef struct { f32 rate; } Rate;
extern Rate D_L00_0021DE7C;
extern Cfg *D_L00_0021E078;
typedef struct { u8 pad0[4]; u8 f4; u8 pad5[3]; } Flags;
extern Flags D_L00_0021DEC0;
extern s32 D_L00_001DFCE0[];
extern PlayerXp D_L00_00171BC0;
typedef struct { u8 pad0[0xA8]; u8 fA8[8]; } Options;
extern Options D_L00_00171DB8;
extern Player343 *D_003367B8[];
extern s32 D_221280;
extern s32 D_L00_00222390;
typedef struct { u16 v; } Bits;
Bits D_L00_002205E0 = {0x1002};
Moby *D_L00_00220580 = 0;
s32 D_L00_00220584 = -1;

extern void func_L00_006C9FD0(Hero *);
extern void func_0047F490(Moby *, s32);
extern void func_L00_00621910(s32, s32);
extern void func_00462648(s32);
extern s32 func_00490330(s32, s32, void *, s32);
extern void func_L00_006D5840(Hero *);
extern s32 func_004902C0(s32);
extern void func_L00_00621580(s32, s32);
extern void func_L00_006215A0(s32, s32);
extern s32 func_00453D20(s16 *);
extern s32 func_00453CE8(s32 *);
extern s32 func_00453DB8(f32 *);
extern s32 func_004913B8(s32, s32);
extern void func_004E2F98(s32, s32, Moby *, s32);
extern void func_L00_006BF8A0(Hero *);
extern void func_0044F390(void *, Moby *, vu0_q, s32, f32, s32, s32);
extern void func_00524978(Hero *);
extern void func_00524BC0(Hero *);
extern void func_L00_006B1938(Hero *);
extern void func_L00_006B1978(Hero *);
extern void func_L00_006B19B8(Hero *);
extern void func_004E0E88(s32 *, Moby *, s32);
extern Obj510 *func_00511FB8(Moby *);
extern Hook *func_0046DD08(s32, s32, s32);
extern void func_00474E58(Moby *, Moby *, f32, s32, vu0_q, vu0_q);
extern vu0_q func_0047B378(Moby *, vu0_q, s32);
extern void func_L00_006CBAE8(Hero *, Moby *, f32);
extern void func_0045E168(s32, s32, s32);
extern s32 func_005167E8(Hero *);
extern f32 func_00525D80(Hero *, vu0_q *);
extern s32 func_L00_005A1078(void);
extern void func_0051AA80(Hero *, s32);
extern void func_L00_006CD0E0(Hero *);
extern void func_005253B8(Hero *, vu0_q *, vu0_q *, f32);

typedef struct { u8 f; } Flag;

static __inline__ vu0_q copy_xyz(vu0_q d, vu0_q s) {
    __asm__("vmove.xyz %0, %1" : "+j"(d) : "j"(s));
    return d;
}

static __inline__ f32 scaled(f32 rate, f32 value, f32 step) {
    return rate * value * step;
}

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

static __inline__ f32 times(f32 a, f32 b) {
    return a * b;
}

/* Length of a vector. */
static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    vu0_q ones, sum, root;

    ones = vu0_ones();
    sum = vu0_sum_xyz(vu0_square(v), ones);
    root = vu0_sqrt(sum, saved);
    return vu0_read_x(root);
}

/* a - b, with b read first. */
static __inline__ vu0_q sub_from(vu0_q b, vu0_q a) {
    return vu0_sub_xyz(a, b);
}

/* Length of a vector, summed in its square. */
static __inline__ f32 length_sum(vu0_q v) {
    vu0_q saved[2];
    vu0_q ones, sum, root;

    ones = vu0_ones();
    sum = vu0_reduce_xyz(vu0_square(v), ones);
    root = vu0_sqrt(sum, saved);
    return vu0_read_x(root);
}

/* Whether the player on this machine drives the hero in a multiplayer game. */
static __inline__ s32 is_local(Hero *hero) {
    s32 r = 0;
    if (D_0021EE54 == 1 && (u8)D_L00_0021E078->f32 != 0 && hero->f2F14 == 1) {
        r = 1;
    }
    return r;
}

/* Runs the hero's per-frame upkeep: counts down his timers, keeps his view and attachments up to date and watches for being stuck. */
void func_L00_006CBBB0(Hero *hero) {
    s32 press0;
    s32 press1;
    s32 i;

    if (hero->f2672 == 0) {
        func_L00_006C9FD0(hero);
    }
    if (D_0021EE54 != 1) {
        hero->f2EF0->f70 = hero->f2EF0->f24->f24 * 1.2f;
        if (hero->f418 != 0) {
            hero->f2EF0->f74 = 0;
            hero->f2EF0->f74 |= 0xFFE;
        } else {
            hero->f2EF0->f74 = 0;
            hero->f2EF0->f74 |= D_L00_002205E0.v;
        }
        if (hero->f2F10 == 0) {
            hero->f2F14 = 1;
        }
        func_0047F490(hero->f2EF0, hero->f2F14);
        if (D_L00_00171BC0.f1E + 1 >= 2) {
            func_L00_00621910(hero->f14->f4C(hero), D_L00_00171BC0.f1E + 1);
        }
        if (D_L00_0021DEC0.f4 != 0 && D_L00_001DFCE0[0] != 0x10) {
            func_00462648(0x10);
            hero->f2FCA = 1;
        }
        if (D_L00_0021DEC0.f4 == 0 && D_L00_001DFCE0[0] == 0x10) {
            func_00462648(D_L00_00171BC0.f12);
            hero->f2FCA = 0;
        }
    }
    if (D_0021EE54 == 0 && D_0021EE58 == 1 && hero->f2FB8 != 0) {
        if (func_00490330(0x200, 0x19, &press0, D_003367B8[0]->f2F00) != 0
            && func_00490330(0x200, 0x19, &press1, D_003367B8[1]->f2F00) != 0) {
            hero->f40A = 0x5DC;
            hero->f2FB0 = 4.0f;
            func_L00_006D5840(hero);
        } else if (func_00490330(0x400, 0x19, &press0, D_003367B8[0]->f2F00) != 0
            && func_00490330(0x400, 0x19, &press1, D_003367B8[1]->f2F00) != 0) {
            hero->f408 = 0x5DC;
            hero->f2FB4 = 3;
            func_L00_006D5840(hero);
        }
    }
    hero->f370 += hero->f25C4;
    hero->f374 += hero->f25C4;
    hero->f378 += hero->f25C4;
    hero->f37C += hero->f25C4;
    if (hero->f2EE0 != 0) {
        s32 bit = 1;
        if (D_L00_00171DB8.fA8[hero->f2F10] != 0) {
        } else {
            bit = 4;
        }
        if (!(func_004902C0((s32)hero->f2F00) & bit) || hero->f25CC == 2) {
            func_00453CE8(&hero->f2EE0);
        } else if (hero->f266D != 0) {
            hero->f2EE0 = 4;
            func_L00_00621580(hero->f14->f4C(hero), 4);
        }
    }
    func_00453D20(&hero->f3BA);
    func_00453D20(&hero->f3B8);
    func_00453D20(&hero->f39C);
    func_00453D20(&hero->f38A);
    func_00453D20(&hero->f3B0);
    func_00453D20(&hero->f3C4);
    func_00453D20(&hero->f3C6);
    func_00453CE8(&hero->f398);
    func_00453D20(&hero->f3A8);
    func_00453D20(&hero->f388);
    func_00453D20(&hero->f3C2);
    func_00453D20(&hero->f3A0);
    if (hero->f3EC < 0.015f) {
        hero->f3EC = 0.0f;
    }
    func_00453DB8(&hero->f3EC);
    func_00453D20(&hero->f3BC);
    func_00453D20(&hero->f3CA);
    func_00453D20(&hero->f3D2);
    func_00453D20(&hero->f3A6);
    func_00453D20(&hero->f3CC);
    func_00453D20(&hero->f3D0);
    func_00453D20(&hero->f3AA);
    func_00453D20(&hero->f3C8);
    func_00453D20(&hero->f3A2);
    func_00453D20(&hero->f3D4);
    func_00453D20(&hero->f3BE);
    func_00453D20(&hero->f3D6);
    func_00453D20(&hero->f3D8);
    func_00453D20(&hero->f3DA);
    func_00453D20(&hero->f3AE);
    func_00453D20(&hero->f39E);
    func_00453D20(&hero->f3E0);
    func_00453D20(&hero->f3AC);
    func_00453D20(&hero->f3E2);
    func_00453CE8(&hero->f3F4);
    func_00453CE8(&hero->f3E8);
    func_00453D20(&hero->f3FE);
    func_00453D20(&hero->f402);
    func_00453D20(&hero->f404);
    func_00453D20(&hero->f406);
    func_00453D20(&hero->f412);
    func_00453CE8(&hero->f390);
    func_00453CE8(&hero->f394);
    func_00453D20(&hero->f418);
    func_00453D20(&hero->f2E54);
    func_00453D20(&hero->f41C);
    if (hero->f41E != 0) {
        if (D_0021EE54 == 1 && hero->f41E == 0x19) {
            func_004E2F98(0x3C, 0, hero->f2EF0, 0x251C);
        }
        if (func_00453D20(&hero->f41E) != 0) {
            func_L00_006BF8A0(hero);
        }
    }
    func_00453D20(&hero->f420);
    func_00453D20(&hero->f422);
    if (D_0021EE54 == 1 && hero->f265A != 0 && hero->f422 != 0) {
        hero->f422 = 0;
    }
    if (hero->f2FC4 != 0 && hero->f25D4 != 0xF) {
        func_L00_006215A0(hero->f14->f4C(hero), 0);
        hero->f2FC4 = 0;
    }
    if (hero->f25CC == 0x66 || hero->f25CC == 0x64) {
        hero->f404 = 0x15;
    }
    if (D_0021EE54 == 0 && D_0021EE58 == 0 && hero->f390 == 0) {
        hero->f2FC0 = 1.0f;
        if (D_L00_0021DEC0.f4 != 0) {
            hero->f2FC0 = 1.2f;
        }
    }
    if (hero->f412 != 0) {
        func_0044F390(&D_221280, hero->f2EF0, *(vu0_q *)&D_L00_00222390, 0xFFFF, 1.0f, 0, 0);
    }
    if (func_00453D20(&hero->f408) != 0) {
        hero->f2FB4 = 0;
    }
    if (func_00453D20(&hero->f40A) != 0) {
        hero->f2FB0 = 1.0f;
    }
    if (hero->f25D4 != 0x14 && hero->f25CC != 0x7A) {
        hero->f3F0 += hero->f25C4;
    } else {
        hero->f3F0 = 0;
    }
    if (D_L00_0021DE3C == 2) {
        func_00524978(hero);
        hero->f2FC9 = 1;
        hero->f2663 = 1;
    }
    if (hero->f2FC9 != 0 && D_L00_0021DE3C != 2) {
        hero->f2FC9 = 0;
        hero->f2663 = 0;
        func_00524BC0(hero);
    }
    func_L00_006B1938(hero);
    if (D_0021EE54 == 1) {
        Flag hit;

        hit.f = 0;
        if (hero->f20C != 0 && hero->f20C->fBC == 0x1099 && vu0_lane_z(hero->f20C->f10) < vu0_lane_z(hero->fA0)) {
            hit.f = hero->f25CC != 7;
        }
        if (hit.f) {
            hero->f14->f3C(hero, 7, 1, 0, 1);
        }
        if (D_L00_0021E078->f32 != 0) {
            if (hero->f2F14 == 1 && hero->f2ED6 == 0) {
                func_L00_006B1978(hero);
                if (D_L00_00220580 != 0) {
                    D_L00_00220580->f10 = hero->f2EF0->f10;
                }
            }
            if (D_L00_00220580 != 0) {
                func_004E0E88(&D_L00_00220584, D_L00_00220580, 1);
            }
        }
        func_L00_006B19B8(hero);
        if ((u8)D_L00_0021E078->f32 != 0 && hero->f2F14 == 1) {
            if (D_L00_0021E078->f34 != 0) {
                f32 speed;
                s32 floor;
                s32 minimum;
                s32 level;

                speed = ratio(length_xyz(hero->f150), 0.16000001f);
                floor = 0xF;
                minimum = 0;
                if (hero->f266D != 0) {
                    minimum = floor;
                }
                level = speed * speed * 64.0f;
                if (speed > 0.01f && D_L00_0021E078->f35 == 0) {
                    if (level <= 7) {
                        level = 8;
                    }
                } else {
                    level = minimum;
                }
                if (level >= 0x81) {
                    level = 0x80;
                }
                if (hero->f2EF0->f23 < level) {
                    hero->f2EF0->f23 = level;
                    hero->f410 = (s32)times(level * 0.0078125f, 150.0f);
                } else {
                    func_00453D20(&hero->f410);
                    level = ratio(hero->f410, 150.0f) * 128.0f;
                    if (speed > 0.01f && D_L00_0021E078->f35 == 0) {
                        if (level <= 7) {
                            level = 8;
                        }
                    } else {
                        if (level <= minimum) {
                            level = minimum;
                        }
                    }
                    if (level >= 0x81) {
                        level = 0x80;
                    }
                    hero->f2EF0->f23 = level;
                }
            } else {
                hero->f2EF0->f23 = 0x80;
            }
        }
    }
    if (hero->f265A != 0) {
        hero->f38C += hero->f25C4;
    } else {
        hero->f38C = 0;
    }
    if (!(hero->f2F00->f1A0 & func_004913B8(4, hero->f2F10))) {
        hero->f3CE = 0;
    }
    if (hero->f2F00->f1D4 != 0) {
        hero->f380 = 0;
        hero->f384 += hero->f25C4;
    } else {
        hero->f384 = 0;
        hero->f380 += hero->f25C4;
    }
    if (hero->f20C != 0 && (hero->f3E8 == 0 || hero->f2F4C != hero->f20C)) {
        if (hero->f20C->fBC == 0x205E) {
            Moby *target;
            Obj510 *obj;
            Hook *hook;

            if (hero->f25CC == 0x37) {
                hero->f14->f3C(hero, 0x16, 1, 0, 1);
            }
            target = hero->f20C->fB8;
            obj = func_00511FB8(target);
            if (D_0021EE54 == 1 && (hero->f3E8 == 0 || hero->f2F4C != target)
                && (obj == 0 || obj->f14->f1C(obj, hero->f2F14) == 0)) {
                hook = func_0046DD08(target->fBC, 0, 0x48);
                if (hook != 0 && hook->f0(target, hero->f20C, hero) != 0) {
                    Vehicle *veh;
                    Moby *what;
                    vu0_q dir;

                    dir = vu0_set_z(vu0_sub_xyz(hero->fA0, target->f10), vu0_const_x(0));
                    dir = vu0_resize_at(&dir, scaled(D_L00_0021DE7C.rate, 10.0f, hero->f25C4));
                    dir = vu0_set_z(dir, vu0_float_x(scaled(D_L00_0021DE7C.rate, 4.0f, hero->f25C4)));
                    veh = func_0046DD08(target->fBC, 6, 0xD0)->f88(target);
                    what = veh->f2B0;
                    if (veh->f2B8 != 0) {
                        what = veh->f2B8->f2EF0;
                    }
                    if (D_0021EE54 == 1 && (u8)D_L00_0021E078->f32 != 0 && hero->f2F14 == D_0021EE54) {
                        func_00474E58(hero->f2EF0, what, 50.0f, 1, hero->f1E0, dir);
                    } else if (hero->f2F0 >= 9 && hero->f2EC != hero->f20C && hero->f2EC != target) {
                        hero->f3A0 = 2;
                        func_00474E58(hero->f2EF0, what, 1000.0f, 8, hero->f1E0, dir);
                    } else {
                        func_00474E58(hero->f2EF0, what, 5.0f, 1, hero->f1E0, dir);
                    }
                }
            }
        } else {
            Hook *hook;
            Obj510 *obj;

            hook = func_0046DD08(hero->f20C->fBC, 6, 0xD0);
            if (hook != 0) {
                if (hero->f25CC == 0x37) {
                    hero->f14->f3C(hero, 0x16, 1, 0, 1);
                }
                obj = func_00511FB8(hero->f20C);
                if (D_0021EE54 == 1 && (obj == 0 || obj->f14->f1C(obj, hero->f2F14) == 0)) {
                    if (hook->f14 > 0.0f) {
                        Moby *target = hero->f20C;
                        Vehicle *veh = hook->f88(target);
                        f32 speed = veh != 0 ? fabs_asm(veh->f2F0) : 0.0f;
                        if (hook->f14 < speed) {
                            vu0_q side;
                            vu0_q dir;
                            Moby *what;
                            s32 mine;
                            f32 amount;

                            side = func_0047B378(target, sub_from(target->f10, hero->fA0), 0);
                            if (vec_y(side) < 0.0f) {
                                side = copy_xyz(side, vu0_pack(vu0_pair_const(0, 0xBF800000), vu0_pair_const(0, 0)));
                            } else {
                                side = copy_xyz(side, vu0_pack(vu0_pair_const(0, 0x3F800000), vu0_pair_const(0, 0)));
                            }
                            side = vu0_turn_self(side, target->fC0);
                            side = vu0_resize_at(&side, scaled(D_L00_0021DE7C.rate, 10.0f, hero->f25C4));
                            dir = side;
                            dir = vu0_set_z(dir, vu0_float_x(scaled(D_L00_0021DE7C.rate, 4.0f, hero->f25C4)));
                            what = veh->f2B0;
                            if (veh->f2B8 != 0) {
                                what = veh->f2B8->f2EF0;
                            }
                            mine = is_local(hero);
                            if (mine == 0) {
                                if (hero->f2F0 >= 9 && hero->f2EC != target) {
                                    hero->f3A0 = 2;
                                    func_00474E58(hero->f2EF0, what, 1000.0f, 8, hero->f1E0, dir);
                                } else {
                                    amount = MIN(speed / hook->f18, 1.0f) * 4.0f + 2.0f;
                                    func_00474E58(hero->f2EF0, what, amount, 1, hero->f1E0, dir);
                                    if (amount < hero->f2E20) {
                                        func_L00_006CBAE8(hero, hero->f20C, 1.01f);
                                    }
                                }
                            } else {
                                amount = MIN(speed / hook->f18, 1.0f) * 25.0f + 10.0f;
                                func_00474E58(hero->f2EF0, what, amount, 1, hero->f1E0, dir);
                                func_L00_006CBAE8(hero, hero->f20C, 1.25f);
                            }
                        }
                    }
                } else if (obj != 0 && obj->f14->f1C(obj, hero->f2F14) != 0) {
                    func_L00_006CBAE8(hero, hero->f20C, 1.01f);
                }
            }
        }
    }
    if (D_0021EE54 == 1 && hero->f266D != 0 && hero->f2659 == D_0021EE54) {
        func_0045E168(0x2994, 0x30B, 2);
    }
    if (hero->f2659 != 0 && hero->f25D4 == 0 && hero->f2F0 != 0) {
        f32 limit = scaled(D_L00_0021DE7C.rate, 0.1f, hero->f25C4);
        if (hero->f1B0 < limit && hero->f1C4 < limit) {
            hero->fA0 = hero->f110;
        }
    }
    if ((hero->f5F4 != 0
         || (hero->f1AE0 == 1 && func_00490330(0x28, 2, 0, (s32)hero->f2F00) != 0
             && func_005167E8(hero) != 1 && func_005167E8(hero) != 0xF))
        && hero->f25CC != 0x10) {
        hero->f3B4 = 0;
    } else {
        hero->f3B4 += hero->f25C4;
    }
    for (i = 0; i < 4; i++) {
        func_00453CE8(&hero->f2D84[i].w);
    }
    if (hero->f25CC != 0x31 && hero->f25CC != 0x18 && hero->f25CC != 0x19 && hero->f25CC != 0x1A
        && hero->f2FE != 0 && func_00525D80(hero, &hero->f130) < -0.0001f) {
        if (hero->f2C7C == 0x20 && func_L00_005A1078() == 0) {
            vu0_q sum;
            vu0_q step;
            s32 count = 8;
            s32 j;
            s32 near;

            sum = vu0_zero();
            for (j = 0; j < count; j++) {
                s32 a = (hero->f2C78 - j + 31) % 32;
                s32 b = (hero->f2C78 - j + 30) % 32;
                step = sub_from(((vu0_q *)hero)[b + 0x26F], ((vu0_q *)hero)[a + 0x26F]);
                sum = vu0_add_xyz(sum, step);
            }
            sum = vu0_scale_xyz(sum, vu0_float_x(1.0f / count));
            near = length_sum(sum) < D_L00_0021DE7C.rate * hero->f25C4;
            if ((u8)near) {
                hero->f3C0++;
            } else {
                hero->f3C0 = 0;
            }
        }
    } else {
        hero->f3C0 = 0;
    }
    if ((hero->f25CC == 0x78 || hero->f25D4 == 2 || hero->f25D4 == 4) && hero->f3C0 >= 0xC9 && hero->f266D != 0) {
        func_0051AA80(hero, 0);
    }
    func_L00_006CD0E0(hero);
    {
        vu0_q p[1];

        hero->fF0 = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F333333, 0));
        p[0] = vu0_turn4(hero->fF0, hero->f20);
        hero->fF0 = p[0];
        hero->fF0 = vu0_add_xyz(hero->fF0, hero->fA0);
    }
    if ((D_L00_0021DE40.v & 3) == 0) {
        hero->f2E24 = 10.625f;
        hero->f2E28 = 5.625f;
    }
    if (hero->f41C != 0) {
        hero->f2E24 = 127.5f;
        hero->f2E28 = 67.5f;
    }
    if (hero->f2CC < 4.0f) {
        hero->fE0 = hero->f280;
        func_005253B8(hero, &hero->fE0, &hero->fE0, -0.6f);
    } else {
        hero->fE0 = hero->fF0;
    }
    if (vu0_lane_z(hero->fA0) < 1.0f) {
        hero->f14->f3C(hero, 0x76, 1, 0, 1);
        func_0051AA80(hero, 0);
    }
}
