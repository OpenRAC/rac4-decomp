/* cflags: @divpad -mvu0-use-vf0-vf4 */
/* PAL near miss. MATCH, only with the code marked FAKEMATCH.
 * Check: python3 tools/check_func.py --version pal func_L01_004DFB98 nonmatching/pal/shared/func_L01_004DFB98.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x58];
    u8 damage;
    u8 pad59[0x110 - 0x59];
    vu0_q center;
    u8 pad120[0x598 - 0x120];
    f32 radius;
    u8 pad59C[0x5B0 - 0x59C];
    s32 sound;
    s32 timer;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xC];
    s16 kind;
    u8 padBE[2];
    vu0_q basis[3];
};

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

typedef struct {
    Vec push;
    Moby *source;
    s32 flags;
    u8 type;
    u8 f19;
    s16 kind;
    f32 damage;
    s32 flags2;
    s32 f24;
    s32 f28;
} Damage;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
} Collision;

typedef struct {
    u8 pad0[0x10];
    u8 active;
    u8 pad11[0xB];
    Moby *owner;
} Sound;

extern Collision D_00239840;
extern Moby *D_L01_00247900[];

extern s32 func_00453CE8(s32 *);
extern Sound *func_004546C8(s16);
extern void func_00474368(Moby *, s32, s32);
extern void func_00474D60(Moby *, Damage *);
extern void func_004E0E88(s32 *, Moby *, s32);
extern void func_004E2A48(s32);
extern void func_004EF038(s32);
extern void func_004EF188(void);
extern s32 func_L00_005A81B0(vu0_q *, s32, Moby *, void *, f32);

static __inline__ s32 is_breakable(Collision *hit) {
    Moby *m = hit->moby;
    s32 result = 0;

    if (m != 0 && m->state != 0xFE && m->state != 0xFD && (m->kind == 0x186D || m->kind == 0x10A9)) {
        result = 1;
    }
    return (u8)result;
}

static __inline__ f32 side_of(vu0_q point, vu0_q origin, vu0_q axis) {
    vu0_q saved[1];
    vu0_q weight, sum;

    __asm__("vsub.xyz %0, %0, %1\n\tvmul.xyzw %0, %0, %2" : "+j"(point) : "j"(origin), "j"(axis));
    weight = vu0_ones();
    __asm__("vadday.x ACC, %0, %0y" : : "j"(point));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(point));
    saved[0] = sum;
    return vu0_read_x(saved[0]);
}

/* Hurts everything within the object's reach and pushes it away to the side it stands on; a hum plays for a second
 * after a vehicle or a hero was hit. */
void func_L01_004DFB98(Moby *moby) {
    Vars *vars = moby->vars;
    f32 radius = vars->radius;
    vu0_q *center = &vars->center;
    s32 count;
    s32 i;

    func_004EF038(-1);
    count = func_L00_005A81B0(center, 9, moby, 0, radius);
    if (count != 0) {
        if (is_breakable(&D_00239840)) {
            Moby *m = D_00239840.moby;

            if ((u8)(m->state ^ 3) == 0) {
                func_00474368(m, 4, -1);
            }
        }
    }
    func_004EF188();
    for (i = 0; i < count; i++) {
        if (D_L01_00247900[i] != moby) {
            Damage damage;
            const vu0_q *basis;

            damage.source = moby;
            damage.flags = 0x20001;
            damage.damage = vars->damage;
            /* FAKEMATCH: the same store again; reload_cse deletes it, but in the first scheduling pass it takes the cycle that lets
               damage be stored before flags2, as on the disc */
            damage.source = moby;
            damage.flags2 = 0x20001;
            damage.type = 2;
            damage.f19 = 1;
            damage.kind = moby->kind;
            damage.f28 = 0;
            basis = moby->basis;
            if (side_of(D_L01_00247900[i]->pos, moby->pos, basis[1]) < 0.0f) {
                damage.push.q = vu0_neg_xyz(basis[1]);
                vu0_unit_xy(&damage.push.q);
                damage.push.f[2] = 1.0f;
                damage.push.f[3] = 5627.9248f;
            } else {
                damage.push.q = basis[1];
                vu0_unit_xy(&damage.push.q);
                damage.push.f[2] = 1.0f;
                damage.push.f[3] = 5627.9248f;
            }
            if (damage.damage > 0.0f) {
                func_00474D60(D_L01_00247900[i], &damage);
                if (D_L01_00247900[i]->kind == 0x23F7 || D_L01_00247900[i]->kind == 0x268B) {
                    vars->timer = 50;
                }
            }
        }
    }
    if (vars->timer != 0) {
        func_004E0E88(&vars->sound, moby, 3);
        func_00453CE8(&vars->timer);
    } else {
        Sound *sound = func_004546C8(vars->sound);

        if (sound != 0 && moby == sound->owner && sound->active) {
            func_004E2A48(vars->sound);
            vars->sound = -1;
        }
    }
}
