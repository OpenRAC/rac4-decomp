/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x58];
    u8 f58;
    u8 pad59[0xB7];
    vu0_q f110;
    u8 pad120[0x478];
    f32 radius;
    u8 pad59C[0x14];
    s32 f5B0;
    s32 f5B4;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 f20;
    u8 pad21[0x8B];
    Vars *vars;
    u8 padB0[0xC];
    s16 fBC;
    u8 padBE[2];
    vu0_q basis[3];
};

typedef struct {
    union {
        vu0_q q;
        f32 f[4];
    } f00;
    Moby *f10;
    s32 f14;
    u8 f18;
    u8 f19;
    s16 f1A;
    f32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
} Damage;

typedef struct {
    u8 pad0[0x18];
    Moby *f18;
} Contact;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *f1C;
} Sound;

extern Contact D_00242440;
extern Moby *D_00247900[];
extern void func_004EF038(s32);
extern void func_004EF188(void);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, vu0_q *, f32);
extern void func_00474368(Moby *, s32, s32);
extern void moby_damage_queue(Moby *, Damage *);
extern void func_004E0E88(s32 *, Moby *, s32);
extern s32 func_00453CE8(s32 *);
extern Sound *sound_from_handle(s16);
extern void sound_stop_handle(s32);

/* Whether the thing that was touched is one of the two kinds that react. */
static __inline__ s32 reacts(Contact *contact) {
    Moby *moby = contact->f18;
    s32 valid = 0;

    if (moby != 0 && moby->f20 != 0xFE && moby->f20 != 0xFD && (moby->fBC == 0x186D || moby->fBC == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

static __inline__ f32 dotp(vu0_q a, vu0_q *b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b[1]), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}
static __inline__ vu0_q *matrix(Moby *moby) { return moby->basis; }
/* Burns everything within an object's reach, pushing it to the side it stands on, and keeps the sound of a hit going. */
void func_L01_004DFB98(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q *center = &vars->f110;
    f32 reach = vars->radius;
    s32 count;
    s32 i;

    func_004EF038(-1);
    count = coll_test_sphere(center, 9, moby, 0, reach);
    if (count != 0) {
        if (reacts(&D_00242440)) {
            Moby *touched = D_00242440.f18;

            if ((u8)(touched->f20 ^ 3) == 0) {
                func_00474368(touched, 4, -1);
            }
        }
    }
    func_004EF188();
    for (i = 0; i < count; i++) {
        Moby *target = D_00247900[i];

        if (target != moby) {
            Damage damage;

            damage.f10 = moby;
            damage.f14 = 0x20001;
            damage.f1C = vars->f58;
            damage.f18 = 2;
            damage.f19 = 1;
            damage.f1A = moby->fBC;
            damage.f20 = 0x20001;
            damage.f28 = 0;
            if (dotp(vu0_sub_xyz(target->position, moby->position), moby->basis) < 0.0f) {
                damage.f00.q = vu0_neg_xyz(matrix(moby)[1]);
                vu0_unit_xy(&damage.f00.q);
                damage.f00.f[2] = 1.0f;
                damage.f00.f[3] = 5627.925f;
            } else {
                damage.f00.q = matrix(moby)[1];
                vu0_unit_xy(&damage.f00.q);
                damage.f00.f[2] = 1.0f;
                damage.f00.f[3] = 5627.925f;
            }
            if (damage.f1C > 0.0f) {
                moby_damage_queue(D_00247900[i], &damage);
                if (D_00247900[i]->fBC == 0x23F7 || D_00247900[i]->fBC == 0x268B) {
                    vars->f5B4 = 50;
                }
            }
        }
    }
    if (vars->f5B4 != 0) {
        func_004E0E88(&vars->f5B0, moby, 3);
        func_00453CE8(&vars->f5B4);
    } else {
        Sound *sound = sound_from_handle(vars->f5B0);

        if (sound != 0 && moby == sound->f1C && sound->f10 != 0) {
            sound_stop_handle(vars->f5B0);
            vars->f5B0 = -1;
        }
    }
}
