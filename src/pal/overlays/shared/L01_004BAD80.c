/* cflags: -mvu0-use-vf0-vf2 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef struct {
    vu0_q velocity;
    f32 yaw;
    f32 roll;
    f32 damage;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x6A - 0x21];
    s16 life;
    u8 pad6C[0xAC - 0x6C];
    Vars *vars;
    u8 padB0[8];
    struct Moby *owner;
    s16 kind;
} Moby;

typedef struct {
    u8 pad0000[0x412];
    s16 f412;
    u8 pad0414[0x2EF0 - 0x414];
    Moby *moby;
} Hero;

typedef struct {
    u8 pad00[0x18];
    Moby *moby;
    u8 pad1C[0x20];
} Hit;

extern Hit trace_result;
extern Hero *D_003367B8[];
extern u8 *D_00298A58[];
extern vu0_q D_L00_00222390;
extern s32 D_00221318;

extern void func_L01_00596FA8(void *, Moby *, s32, f32);
extern void func_00473078(vu0_q *, f32, f32);
extern s32 func_00472E70(s32, s32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_004EF038(s32);
extern void func_004EF188(void);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, void *);
extern void func_00474368(Moby *, s32, s32);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_0046C6B0(Moby *);
extern s32 func_00453D50(s16 *);
extern f32 func_00454328(f32, f32);
extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern void func_L01_004BB398(Moby *);

/* Whether the moby that was hit still exists and is of one of two kinds. */
static __inline__ s32 is_target(Hit *hit) {
    Moby *moby = hit->moby;
    s32 valid = 0;

    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD && (moby->kind == 0x186D || moby->kind == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

/* Looks for something between two points; the result is in `trace_result`. */
static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 flags, Moby *owner, void *damage) {
    func_004EF038(-1);
    return coll_test_line(from, to, flags, owner, damage);
}

/* Moves a point by a vector. */
static __inline__ void add_to(vu0_q *point, vu0_q *offset) {
    *point = vu0_add_xyz(*point, *offset);
}

/* Whether a moby is in state 3. */
static __inline__ s32 is_ready(Moby *moby) {
    return moby->state == 3;
}

/* Moves a shot, leaves three puffs behind it and lets it burst on what it hits or when its time is over. */
void func_L01_004BAD80(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q damage[3];
    vu0_q drift;
    vu0_q point;
    vu0_q previous;
    Moby *owner;
    s32 hit;
    s32 i;

    previous = moby->position;
    add_to(&moby->position, &vars->velocity);
    func_L01_00596FA8(damage, moby->owner, 0x801, vars->damage);
    for (i = 0; i < 3; i++) {
        s32 life, spin;
        u8 *particle;

        func_00473078(&drift, 0.025f, 0.05f);
        point = vu0_add_xyz(vu0_scale_xyz(drift, vu0_const_x(0x40A00000)), moby->position);
        life = (func_00472E70(10, 30) * 5 + 2) / 6;
        spin = func_00472E70(-1, -3);
        particle = func_L00_0061AB40(&point, &D_L00_00222390, life, 0x4080FF, spin, 0x7F, 0, 105000.0f, 210000.0f, 0.0024f, 0);
        if (particle != 0) {
            particle[3] = 0x48;
            particle[2] = D_00298A58[23][0];
        }
    }
    hit = trace(&previous, &moby->position, 0, moby->owner, damage);
    if (hit != 0) {
        if (is_target(&trace_result) && is_ready(trace_result.moby)) {
            func_00474368(trace_result.moby, 4, -1);
        }
    }
    func_004EF188();
    if (hit != 0) {
        if (trace_result.moby != 0 && trace_result.moby->kind == 0x23F7) {
            Hero *hero;
            s32 j;

            for (j = 0, hero = D_003367B8[0]; j < 10; j++, hero = D_003367B8[j]) {
                if (hero != 0 && hero->moby == trace_result.moby) {
                    hero->f412 = 0x21;
                }
            }
        }
        /* The disc looks at the moby once more here and does nothing with the answer. */
        is_target(&trace_result);
        explosion_spawn(moby->position, 0, 0x19, 0xA, 0x14, 0x14, 5, 1, 0.5f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0,
                      0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF,
                      0x3064FF, 0, 0, 0, D_L00_00222390);
        func_0046C6B0(moby);
    } else if (func_00453D50(&moby->life) != 0) {
        func_0046C6B0(moby);
    } else {
        vars->yaw = func_00454328(vars->yaw, 0.18849558f);
        vars->roll = func_00454328(vars->roll, -0.25132743f);
        func_00449A28(&D_00221318, func_L01_004BB398, moby);
    }
}
