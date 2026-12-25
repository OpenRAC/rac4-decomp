/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10C];
    f32 f10C;
    u8 pad110[0x24];
    f32 f134;
    u8 pad138[0x1D8];
    vu0_q f310;
    Moby *f320;
    u8 pad324[0x20];
    f32 f344;
    f32 f348;
    u8 pad34C[0xE4];
    vu0_q f430;
    Moby *f440;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 f21;
    u8 pad22[0x47];
    u8 f69;
    u8 pad6A[0x42];
    Vars *fAC;
    u8 padB0[0xC];
    s16 fBC;
    u8 fBE;
    u8 padBF[0x41];
};

extern Moby *D_00222994;
extern s32 D_002229E0;
extern s16 *D_00288DA0[];

extern void func_00474368(Moby *, s32, s32);
extern s32 func_00481900(Moby *, s32, s32, s32, s32, s32, f32);
extern s32 func_00483D08(Moby *);
extern void moby_motion_update(Moby *);
extern void func_00489398(Moby *, f32, f32, f32, f32, f32, f32, f32);
extern void func_00489438(Moby *, f32, f32, f32);
extern void func_L00_005FCB68(Moby *, s32, s32);
extern s32 func_L01_005A72B8(Moby *, vu0_q *);
extern void func_L01_005AF830(Moby *, vu0_q, f32);
extern void func_L01_005AF998(Moby *, vu0_q);
extern s32 func_L01_005B94F0(Moby *, s32, s32);
extern void func_L10_004D5A98(Moby *);
extern Moby *func_L10_004D5E10(Moby *);
extern void func_L10_004D5ED8(Moby *, s32);
extern void func_L10_004D5F10(Moby *, s32);
extern void func_L10_004D5FA0(Moby *);
extern void func_L10_004D6430(Moby *);
extern void func_L10_004D6E68(Moby *, Vars *);
extern Moby *func_L10_004D6FA8(Moby *, f32);

/* True the first time it is asked in a state. */
static __inline__ s32 entered(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* The square of the distance of two points in xy. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sub_xyz(a, b);

    sum = vu0_mul(sum, sum);
    sum = vu0_sum_xy(sum);
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* How much of a speed is added at a distance: all of it close by, nothing at the limit. */
static __inline__ f32 nearness(f32 square, f32 limit) {
    return 1.0f - sqrt_asm(square / limit);
}

/* True while an object is under a height above its floor. */
static __inline__ s32 sunk(Moby *moby, f32 floor) {
    return vec_z(moby->f10) - 0.5f < floor;
}

/* Takes the target of the closest leader of the object's group. */
static __inline__ void follow(Moby *moby, Vars *vars) {
    f32 best = 1600.0f;
    s16 *p;

    for (p = D_00288DA0[moby->f21];
         moby->f21 != 0xFF && moby->f21 <= D_002229E0 && p != 0 && (p[-1] >= 0 || p == D_00288DA0[moby->f21]);
         p++) {
        Moby *other = &D_00222994[*p & 0x7FFF];

        if (other == 0) {
            break;
        }
        if (other->f20 == 0xFE) {
            continue;
        }
        if (other->f20 == 0xFD) {
            continue;
        }
        if (other->fBC == 0x209A && other->f69 != 0 && other != moby) {
            f32 square = distance2(moby->f10, other->f10);

            if (square < best) {
                Vars *theirs = other->fAC;

                if (other->f69 == 2 && theirs->f320 != 0) {
                    vars->f440 = theirs->f320;
                    best = square;
                }
            }
        }
    }
}

/* Update of a flying enemy: picks a target alone or with its group, flies to it, attacks and stays above its floor. */
void func_L10_004D51B8(Moby *moby) {
    Vars *vars = moby->fAC;
    s32 i;

    if (vars == 0) {
        return;
    }
    if (moby->f20 == 0) {
        func_L10_004D5A98(moby);
        return;
    }
    if (moby->f69 == 2) {
        vars->f344 = 40.0f;
    } else {
        vars->f344 = 20.0f;
    }
    vars->f348 = 100.0f;
    if (moby->f20 != 1) {
        func_L10_004D5FA0(moby);
    }
    vars->f440 = 0;
    switch (moby->f69) {
    case 1:
        if (func_L01_005A72B8(moby, &vars->f310)) {
            vars->f440 = vars->f320;
        } else {
            follow(moby, vars);
        }
        if (vars->f440 != 0) {
            func_00474368(moby, 3, 2);
        }
        break;
    case 2:
        if (vars->f320 != 0) {
            vars->f440 = vars->f320;
        } else {
            follow(moby, vars);
        }
        if (vars->f440 == 0) {
            func_00474368(moby, 2, 1);
        }
        break;
    }
    switch (moby->f20) {
    case 2: {
        f32 speed;
        Moby *target;

        if (entered(moby)) {
            func_L01_005B94F0(moby, 1, 1);
        }
        speed = 15.0f;
        target = func_L10_004D6FA8(moby, 1600.0f);
        if (target != 0) {
            f32 square;

            speed = target->fAC->f10C;
            square = distance2(moby->f10, target->f10);
            if (square < 1600.0f) {
                speed += nearness(square, 1600.0f) * 40.0f;
            }
        }
        for (i = 0; i >= 0; i--) {
            func_L10_004D6430(moby);
            func_L01_005AF830(moby, vars->f430, speed * 0.020000001f);
        }
        if (func_L10_004D5E10(moby) != 0) {
            func_00474368(moby, 3, -1);
            func_00481900(moby, 1, 0, 0, 0, 0, 20.0f);
        }
        break;
    }
    case 3: {
        f32 heading;

        if (entered(moby)) {
            func_00489438(moby, 0.041887905f, 0.041887905f, 3.4906588f);
            func_00489398(moby, 0.040000003f, 0.040000003f, 0.14000002f, 0.14000002f, 0.080000006f, 0.080000006f, 1000.0f);
            func_L01_005B94F0(moby, 1, 1);
        }
        heading = ((f32 *)&vars->f430)[3];
        if (func_L10_004D5E10(moby) == 0) {
            func_00474368(moby, 2, -1);
        } else {
            vars->f430 = func_L10_004D5E10(moby)->f10;
            if (func_00483D08(moby) == 0) {
                func_00474368(moby, 4, -1);
            }
        }
        for (i = 0; i >= 0; i--) {
            func_L01_005AF998(moby, vars->f430);
        }
        vars->f430 = vu0_set_w(vars->f430, vu0_w_float(heading));
        break;
    }
    case 4: {
        f32 speed;
        Moby *target;

        speed = 15.0f;
        if (func_L10_004D5E10(moby) == 0) {
            func_00474368(moby, 2, -1);
        } else {
            f32 square = distance2(moby->f10, func_L10_004D5E10(moby)->f10);

            if (square < 1600.0f) {
                speed = nearness(square, 1600.0f) * 35.0f + speed;
            }
        }
        target = func_L10_004D6FA8(moby, 1600.0f);
        if (target != 0) {
            f32 square;

            speed = target->fAC->f10C;
            square = distance2(moby->f10, target->f10);
            if (square < 1600.0f) {
                speed += nearness(square, 1600.0f) * 40.0f;
            }
        }
        for (i = 0; i >= 0; i--) {
            func_L10_004D6430(moby);
            func_L01_005AF830(moby, vars->f430, speed * 0.020000001f);
        }
        break;
    }
    case 5:
        func_L10_004D5F10(moby, 0);
        break;
    }
    if (moby->f20 != 1) {
        moby_motion_update(moby);
        if ((u8)sunk(moby, vars->f134)) {
            moby->f10 = vu0_set_z(moby->f10, vu0_float_x(vars->f134 + 0.5f));
        }
        func_L00_005FCB68(moby, 0x11, -1);
        func_L10_004D6E68(moby, vars);
    }
    func_L10_004D5ED8(moby, 1);
}
