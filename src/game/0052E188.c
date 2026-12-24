/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x18];
    s32 f18;
    u8 pad1C[0x2C - 0x1C];
} Attack;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Target;

typedef struct {
    u8 pad0000[0x20];
    vu0_q f20;
    u8 pad0030[0xA0 - 0x30];
    vu0_q position;
    u8 pad00B0[0x130 - 0xB0];
    vu0_q f130[2];
    vu0_q f150;
    u8 pad0160[0x2CC - 0x160];
    f32 f2CC;
    u8 pad02D0[0x2FE - 0x2D0];
    s16 f2FE;
    u8 pad0300[0x370 - 0x300];
    s32 f370;
    u8 pad0374[0x3BE - 0x374];
    s16 f3BE;
    u8 pad03C0[0x430 - 0x3C0];
    u64 f430;
    u8 pad0438;
    u8 f439;
    u8 pad043A[0x64C - 0x43A];
    s32 f64C;
    u8 pad0650[0x658 - 0x650];
    f32 f658;
    u8 pad065C[0x1780 - 0x65C];
    f32 f1780;
    f32 f1784;
    u8 pad1788[0x1790 - 0x1788];
    vu0_q f1790;
    f32 f17A0;
    u8 pad17A4[0x1810 - 0x17A4];
    vu0_q f1810;
    u8 pad1820[0x1834 - 0x1820];
    Target *target;
    s32 f1838;
    f32 f183C;
    u8 pad1840[0x184C - 0x1840];
    s16 f184C;
    u8 pad184E[2];
    f32 f1850;
    u8 pad1854[0x2309 - 0x1854];
    u8 f2309;
    u8 pad230A[0x25C4 - 0x230A];
    f32 f25C4;
    u8 pad25C8[0x26E4 - 0x25C8];
    s32 f26E4;
    u8 pad26E8[0x2EF0 - 0x26E8];
    void *f2EF0;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    s32 f2F00;
    u8 pad2F04[0x2FB0 - 0x2F04];
    f32 f2FB0;
} Hero;

typedef struct {
    vu0_q f0;
    u8 pad10[8];
    u8 f18;
    u8 f19;
    s16 f1A;
    u8 pad1C[0x30 - 0x1C];
} Damage;

typedef struct {
    f32 value;
} Rate;

extern Attack D_003D3A28[];
extern Rate D_0021DDEC;
extern Rate D_0021DDF4;
extern Rate D_0021DDF8;
extern s32 D_0021EE28;
extern f32 func_00524968(Hero *, vu0_q *);
extern void func_0051BEC0(Hero *, f32, f32);
extern void func_00524CA0(Hero *, vu0_q *, vu0_q *, f32);
extern void func_0051BB40(Hero *, s32, f32, f32, f32);
extern void func_0051EE38(Hero *, f32, f32, f32);
extern void func_005241C0(Hero *, vu0_q *, vu0_q *, f32);
extern f32 func_00548478(s32, s32, s32, s32);
extern void func_004742B0(Damage *, void *, s32, f32, vu0_q);
extern s32 func_00443A38(vu0_q *, f32, s32, void *, Damage *);
extern s32 func_0051B130(Hero *, f32);
extern s32 func_00438C90(s32, s32);
extern f32 func_00524B88(Hero *, vu0_q *);
extern f32 func_004757A0(f32 *, f32, f32);
extern void func_00524BF0(Hero *, vu0_q *, vu0_q *, f32);

static __inline__ f32 paced(f32 rate, f32 factor, f32 step) {
    return rate * factor * step;
}

/* Whether the hero falls with something below. */
static __inline__ s32 is_falling(Hero *hero) {
    s32 falling = 0;

    if (vu0_lane_z(hero->f150) < 0.0f) {
        falling = hero->f2FE != 0;
    }
    return (u8)falling;
}

/* The hero's jump attack: a leap at the target or straight ahead, a push up at first and a hard fall after it, a hit on
 * what is below and a rumble on landing. */
void func_0052E188(Hero *hero) {
    s32 full, late;
    f32 distance, rise, step;

    if (hero->f64C != 0 || hero->f658 < (f32)D_003D3A28[hero->f184C].f18) {
        hero->f2309 = 2;
    }
    hero->f1780 = 0.0f;
    full = 0;
    if ((hero->f430 & 0xFFFF0000000000) != 0 || hero->f439 != 0 || 4.0f < hero->f2CC) {
        full = 1;
    }
    if (hero->target != 0) {
        vu0_q away, push;

        away = vu0_sub_xyz(hero->target->position, hero->position);
        distance = func_00524968(hero, &away);
        if ((2.0f < distance && distance < 5.0f) || full) {
            hero->f1780 = paced(D_0021DDF4.value, 4.5f, hero->f25C4);
        }
        func_0051BEC0(hero, paced(D_0021DDF8.value, 25.0f, hero->f25C4), paced(D_0021DDF8.value, 25.0f, hero->f25C4));
        push = vu0_resize_at(&hero->f20, hero->f1784);
        func_00524CA0(hero, hero->f130, hero->f130, 0.0f);
        hero->f130[0] = vu0_add_xyz(hero->f130[0], push);
    } else {
        if (full && hero->f370 < 0x46) {
            hero->f1780 = paced(D_0021DDF4.value, 4.5f, hero->f25C4);
        }
        func_0051BEC0(hero, paced(D_0021DDF8.value, 15.0f, hero->f25C4), paced(D_0021DDF8.value, 15.0f, hero->f25C4));
        func_00524CA0(hero, hero->f130, hero->f130, hero->f1784);
    }
    if (hero->f1838 != 0 || hero->target != 0) {
        hero->f17A0 = hero->f183C;
        hero->f1790 = hero->f1810;
        func_0051BB40(hero, 0, paced(D_0021DDEC.value, 0.05f, hero->f25C4), paced(D_0021DDEC.value, 0.2f, hero->f25C4),
                      paced(D_0021DDF4.value, 16.929693f, hero->f25C4));
    } else if (hero->f658 < 25.0f) {
        func_0051EE38(hero, 8.0f, 1.0471976f, 1.0471976f);
    }
    rise = paced(D_0021DDF4.value, 7.7f, hero->f25C4);
    if (2.25f < hero->f2CC) {
        rise *= 0.5f;
    } else if (1.8f < hero->f2CC) {
        rise *= 0.7f;
    }
    step = paced(D_0021DDF8.value, 150.0f, hero->f25C4);
    if (hero->f64C == 0 && 23.5f < hero->f658 && is_falling(hero)) {
        Damage hit;
        vu0_q point, push;

        point = hero->position;
        func_005241C0(hero, &point, &point, 0.5f);
        push = vu0_resize_at(&hero->f20, 2.0f);
        func_004742B0(&hit, hero->f2EF0, 0x800, func_00548478(hero->f26E4, 1, 1, (s32)hero->f2FB0), push);
        hit.f0 = vu0_set_w(hit.f0, vu0_w_bits(0x45AFDF66));
        hit.f19 = 1;
        hit.f1A = 0x47;
        hit.f18 = 0;
        func_00443A38(&point, 0.4f, 0x1000, hero->f2EF0, &hit);
    }
    if (func_0051B130(hero, 25.7f)) {
        func_00438C90(0x19, hero->f2F00);
        hero->f3BE = 0x32;
    }
    late = 14;
    if (hero->f370 < 9) {
        f32 up = func_00524B88(hero, hero->f130);

        func_004757A0(&up, rise, step);
        func_00524BF0(hero, hero->f130, hero->f130, up);
    } else if (hero->f370 > late) {
        f32 lowest;

        func_005241C0(hero, hero->f130, hero->f130, paced(D_0021DDF8.value, 130.0f, hero->f25C4));
        if (func_00524B88(hero, hero->f130) < 0.0f) {
            hero->f1850 = 1.0f;
        }
        lowest = paced(D_0021DDF4.value, -37.0f, hero->f25C4);
        if (D_0021EE28 != 0) {
            lowest = paced(D_0021DDF4.value, -70.0f, hero->f25C4);
        }
        if (func_00524B88(hero, hero->f130) < lowest) {
            func_00524BF0(hero, hero->f130, hero->f130, lowest);
        }
    }
}
