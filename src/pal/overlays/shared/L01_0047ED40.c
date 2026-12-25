/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x20];
    s16 f20;
    u8 f22;
    u8 f23;
    f32 f24;
    f32 f28;
    u8 f2C;
    u8 f2D;
    u8 f2E;
    u8 f2F;
    u8 f30;
    u8 f31;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x13];
    u16 f34;
    u8 pad36[0x76];
    Vars *vars;
    u8 padB0[0xC];
    s16 class_id;
    u8 fBE;
} Moby;

typedef struct {
    vu0_q velocity;
    s32 owner;
    s32 flags;
    u8 pad18[0x18];
} Damage;

extern s32 game_frame_count;
extern vu0_q D_L01_00221AB0[];
extern vu0_q D_L01_00221AD0[];
vu0_q *D_L01_00221AC0 = D_L01_00221AB0;
vu0_q *D_L01_00221AE0 = D_L01_00221AD0;

extern s32 timer_tick_short(s16 *);
extern s32 func_00453D80(void *);
extern void func_0046C6B0(void *);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern void func_00474368(void *, s32, s32);
extern void moby_damage_queue(Moby *, Damage *);
extern s32 func_004E2EF0(s32, s32, void *);
extern vu0_q func_004FF150(vu0_q, vu0_q);
extern Moby **func_L01_004763C0(void);
extern s32 func_L00_005C9B30(void);
extern s32 func_L01_004763A0(void);
extern s32 func_L01_004763B8(void);
extern void func_L01_00476390(void);
extern vu0_q func_L01_004763A8(void);
extern void func_L01_0047C6C0(Moby *, Damage *, vu0_q);
extern void func_L01_0047C848(Moby *);
extern void moby_throw_sparks(Moby *);
extern void func_L01_0047CE28(Moby *, vu0_q);
extern void func_L01_0047ECE0(Moby *);

/* Whether this is the first time the object's state is run. */
static __inline__ s32 first(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* v scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones()), saved));
}

/* Runs a charge that is set, flashes, bursts and fades; in its last state its wave hurts every listed object it reaches. */
void func_L01_0047ED40(Moby *moby) {
    Vars *vars = moby->vars;

    switch (moby->state) {
    case 0:
        vars->f2D = 0;
        vars->f30 = 0;
        vars->f22 = 0xC;
        func_00474368(moby, 1, -1);
    case 1:
        if (!func_00453D80(&vars->f22)) {
            func_L01_0047ECE0(moby);
            break;
        }
        func_00474368(moby, 2, -1);
    case 2:
        if (first(moby)) {
            vars->f20 = 0x21;
        }
        if (!timer_tick_short(&vars->f20)) {
            func_L01_0047ECE0(moby);
            break;
        }
        func_00474368(moby, 3, -1);
    case 3: {
        vu0_q way = func_004FF150(vu0_scale_xyz(unit_of(*D_L01_00221AE0), vu0_lit_x(-1.0f)), *D_L01_00221AC0);

        if (first(moby)) {
            vars->f20 = 0x19;
            vars->f23 = 0x11;
            vars->f22 = 0xC;
            vars->f2F = 0xC;
            vars->f2D = 6;
            vars->f2E = 3;
            vars->f24 = func_00472F70();
            vars->f28 = func_00472EB8(3.5f, 6.0f);
            func_L01_0047C848(moby);
            func_L01_0047CE28(moby, way);
            moby_throw_sparks(moby);
            if (vars->f31 < 7) {
                func_004E2EF0(0, 0, moby);
            }
            if (vars->f31 < 7) {
                func_004E2EF0(1, 0, moby);
            }
        }
        func_00453D80(&vars->f22);
        func_00453D80(&vars->f23);
        func_00453D80(&vars->f2F);
        if (vars->f2E >= 6) {
            func_00453D80(&vars->f2D);
        } else {
            vars->f2D = vars->f2E = vars->f2E + 1;
        }
        func_L01_0047ECE0(moby);
        if (timer_tick_short(&vars->f20)) {
            func_00474368(moby, 4, -1);
        }
        break;
    }
    case 4:
        if (first(moby)) {
            vars->f20 = 0x19;
        }
        func_00453D80(&vars->f23);
        func_00453D80(&vars->f2F);
        func_L01_0047ECE0(moby);
        if (timer_tick_short(&vars->f20)) {
            func_00474368(moby, 5, -1);
        }
        break;
    case 5:
        if (first(moby)) {
            vars->f20 = 0x64;
        }
        func_00453D80(&vars->f23);
        func_00453D80(&vars->f2F);
        if (timer_tick_short(&vars->f20)) {
            if (vars->f2C) {
                func_00474368(moby, 6, -1);
            } else {
                func_00474368(moby, 7, -1);
            }
        } else {
            func_L01_0047ECE0(moby);
            break;
        }
    case 6:
        if (first(moby)) {
            vars->f20 = 0x19;
        }
        if (!timer_tick_short(&vars->f20)) {
            func_L01_0047ECE0(moby);
            break;
        }
        func_00474368(moby, 7, -1);
    case 7:
        func_0046C6B0(moby);
        break;
    case 8: {
        f32 reach;

        if (func_L00_005C9B30()) {
            break;
        }
        if (game_frame_count < func_L01_004763A0()) {
            func_L01_00476390();
            break;
        }
        reach = ((f32)game_frame_count - (f32)(func_L01_004763A0() + 0x3A)) / 29.0f;
        if (reach <= 0.0f) {
            break;
        } else {
            Damage damage;
            s32 gone;
            s32 count;
            s32 i;
            Moby **list;

            func_L01_0047C6C0(moby, &damage, 0);
            count = func_L01_004763B8();
            list = func_L01_004763C0();
            gone = 0;
            for (i = 0; i < count; i++) {
                Moby *other = list[i];

                if (other == 0 || other->state == 0xFE || other->state == 0xFD || !(other->f34 & 0x1000)) {
                    list[i] = 0;
                    gone++;
                } else {
                    f32 part = distance(other->position, func_L01_004763A8());

                    part /= 70.0f;
                    if (part > reach) {
                        continue;
                    }
                    damage.flags |= 0x2000000;
                    if (other->class_id == 0x20B5 || other->class_id == 0x20BE || other->class_id == 0x24BA || other->class_id == 0x2510 ||
                        other->class_id == 0x2606 || other->class_id == 0x260B || other->class_id == 0x260C) {
                        damage.flags &= ~0x2000000;
                    }
                    moby_damage_queue(other, &damage);
                    list[i] = 0;
                }
            }
            if (gone >= count) {
                func_L01_00476390();
                vars->f31 = 0;
            }
        }
        break;
    }
    }
}
