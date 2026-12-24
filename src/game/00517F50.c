/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xC];
    u8 f2C;
    u8 pad2D[0x8B];
    Moby *fB8;
    s16 fBC;
};

typedef struct {
    u8 pad0[0x20];
    Moby *f20;
    s32 f24;
    u8 pad28[0x18];
} Hit;

typedef struct {
    u8 pad0[0x26];
    s16 f26;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[8];
} WeaponData;

typedef struct {
    s32 f0, f4;
} Load;

typedef struct {
    u8 pad0[0x150];
    vu0_q f150;
    u8 pad160[0x23C];
    s16 f39C;
    u8 pad39E[0x3C];
    s16 f3DA;
    u8 pad3DC[0x38];
    s16 f414;
    s16 f416;
    u8 pad418[2];
    s16 f41A;
    u8 pad41C[0x16C4];
    s32 f1AE0;
    u8 pad1AE4[0xAE8];
    s32 f25CC;
    u8 pad25D0[0x82C];
    Moby *f2DFC;
    u8 pad2E00[4];
    u8 f2E04;
    u8 pad2E05[0xEB];
    Moby *f2EF0;
    u8 pad2EF4[0xCC];
    f32 f2FC0;
} Hero;

extern s32 D_0021DDB8;
extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
s32 D_00220BB8 = 1;
extern s32 D_00221280[2];
extern Hit D_002397C0[];
extern u8 *D_00270918[];

extern s32 func_00453508(s16 *);
extern void func_0044E588(void *, Moby *, vu0_q, s32, f32);
extern void func_0044E7C8(void *, Moby *, vu0_q, s32, s32, s32, s32, f32);
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern void func_00472798(vu0_q *, f32, f32);
extern void func_00474580(Moby *, Moby *, s32, vu0_q, vu0_q, f32);
extern Load *func_00476690(Moby *);
extern void func_00476F88(Moby *, s32, s32, s32);
extern void func_00477120(Moby *, void *);
extern vu0_q func_0047DED8(Moby *, s32);
extern u8 *func_004945C0(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_00517BB0(Hero *, Moby *, s32);
extern WeaponData *func_00549B00(s32);

/* The last object up the chain of parents, eight steps at most. */
static __inline__ Moby *root_of(Moby *m) {
    Moby *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;

    return (p1 = m->fB8) == 0 ? m
         : (p2 = p1->fB8) == 0 ? p1
         : (p3 = p2->fB8) == 0 ? p2
         : (p4 = p3->fB8) == 0 ? p3
         : (p5 = p4->fB8) == 0 ? p4
         : (p6 = p5->fB8) == 0 ? p5
         : (p7 = p6->fB8) == 0 ? p6
         : (p8 = p7->fB8) == 0 ? p7 : p8;
}

/* Runs the hero's burning and shock timers with their sparks and damage, then starts the short pause after a hit. */
void func_00517F50(Hero *hero) {
    WeaponData data;
    s32 flag;
    s32 allowed;
    Moby *top;

    if (!func_00453508(&hero->f41A)) {
        func_0044E7C8(D_00221280, hero->f2EF0, 0, 0xFFFF, 0xFF204080, 2, 3, 1.0f);
    }
    if (hero->f416 > 0.0f) {
        if (!func_00453508(&hero->f416)) {
            hero->f2FC0 = 0.65f;
            data = *func_00549B00(3);
            func_00476F88(hero->f2EF0, 5, 0x80804000, 0);
            func_0044E588(D_00221280, hero->f2EF0, hero->f150, 0xFFFF, 1.0f);
        } else {
            hero->f2FC0 = 1.0f;
            func_00477120(hero->f2EF0, 0);
        }
    }
    if (!func_00453508(&hero->f414)) {
        f32 damage = 0.0f;
        Load *load;

        data = *func_00549B00(7);
        load = func_00476690(hero->f2EF0);
        if (load != 0) {
            damage = load->f4 * data.f2C / (data.f26 / 30.0f - 1.0f);
        }
        if (((s32)hero->f2EF0 + D_0021DDB8) % 20 == 0) {
            vu0_q speed, place;
            vu0_q reach = vu0_const_x(0x41200000);
            Moby *moby;
            u8 *spark;
            s32 i, k;

            func_00476F88(hero->f2EF0, 1, 0x80308010, 0);
            func_00474580(hero->f2EF0, hero->f2DFC, 0xA01, hero->f2EF0->f10, 0, damage);
            moby = hero->f2EF0;
            hero->f2E04 = 1;
            place = func_0047DED8(moby, -1);
            for (i = 0; i < 48; i++) {
                func_00472798(&speed, 0.05f, 0.075f);
                place = vu0_add_xyz(vu0_scale_xyz(speed, reach), moby->f10);
                spark = func_004945C0(&place, &speed, func_00472590(10, 30), 0x5A182, func_00472590(-1, -3), 0x70, 0,
                                      105000.0f, 210000.0f, 0.0016666667f, 0);
                if (spark != 0) {
                    spark[3] = func_00472560(2) ? 0x48 : 0x44;
                    spark[2] = D_00270918[23][0];
                }
            }
            for (k = 0; k < 48; k++) {
                func_00472798(&speed, 0.015f, 0.06f);
                place = vu0_add_xyz(vu0_scale_xyz(speed, reach), moby->f10);
                spark = func_004945C0(&place, &speed, func_00472590(10, 30), 0x5A182, func_00472590(-1, -3), 0x40, 0,
                                      81900.0f, 58800.0f, 0.0016666667f, 0);
                if (spark != 0) {
                    spark[3] = func_00472560(2) ? 0x48 : 0x44;
                    spark[2] = D_00270918[105][0];
                }
            }
        }
    }
    if (hero->f2EF0->f2C != 0xFF) {
        flag = (&D_002397C0[0] + hero->f2EF0->f2C)->f24 >> 3;
        flag &= 1;
    } else {
        flag = 0;
    }
    if (D_00220BB8) {
        if (hero->f2EF0->f2C == 0xFF) {
            return;
        }
        if (!func_00517BB0(hero, (&D_002397C0[0] + hero->f2EF0->f2C)->f20, flag) && !flag) {
            return;
        }
    }
    if (hero->f2EF0->f2C == 0xFF) {
        return;
    }
    if ((hero->f25CC == 1 || hero->f25CC == 0x1D || hero->f1AE0 == 2) && !flag && !hero->f39C) {
        allowed = 1;
        if (D_0021EDD4 == 0 && D_0021EDD8 == 1) {
            top = root_of((&D_002397C0[hero->f2EF0->f2C])->f20);
            if (top != 0 && top->fBC == 0x23F7) {
                allowed = 0;
            }
        }
        if (allowed && !hero->f3DA) {
            hero->f3DA = 0x12;
        }
    }
}
