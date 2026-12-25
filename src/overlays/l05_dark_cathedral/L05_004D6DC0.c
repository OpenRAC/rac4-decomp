/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

/* Puts a vector into the level plane. */
static __inline__ void clear_z(vu0_q *v) {
    *v = vu0_set_z(*v, vu0_const_x(0));
}

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Class;

typedef struct {
    u8 pad0[0x50];
    s32 flags;
    u8 pad54[0x80 - 0x54];
    u8 f80;
    u8 f81;
    u8 f82;
    u8 pad83[2];
    u8 f85;
    u8 pad86[0x288 - 0x86];
    u8 f288;
    u8 f289;
    u8 pad28A[0x310 - 0x28A];
    vu0_q aim;
    s32 f320;
    u8 pad324[0x530 - 0x324];
    Moby *f530;
    u8 pad534[4];
    s32 f538;
    s32 f53C;
    u8 pad540[8];
    u8 f548;
    u8 f549;
    u8 f54A;
    u8 pad54B;
    s32 f54C;
    u8 pad550[0x564 - 0x550];
    s32 f564;
    s32 f568;
    s32 f56C;
    s32 f570;
    s32 f574;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *class;
    u8 pad28[0x34 - 0x28];
    u16 flags;
    u8 pad36[0x48 - 0x36];
    f32 f48;
    u8 pad4C[0x54 - 0x4C];
    u8 anim;
    u8 animFlags;
    u8 pad56[0x69 - 0x56];
    u8 f69;
    u16 timer;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 once;
    u8 padBF[0xE0 - 0xBF];
    vu0_q up;
    u8 padF0[8];
    f32 yaw;
};

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
} Target;

typedef struct {
    u8 pad0[0x2E20];
    f32 health;
} Player;

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 render;
    u8 pad4[5];
    u8 f9;
    u8 alpha;
    u8 padB[0x20 - 0xB];
    u8 vars[0x10];
    vu0_q velocity;
} Particle;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[2];
    u8 fA;
    u8 fB;
} ParticleVars;

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    u8 pad30[0x40 - 0x30];
    f32 f40;
    u8 pad44[4];
    s32 f48;
} Shake;

extern s32 D_0021DDB4;
extern s32 D_0021DDB8;
extern s32 D_0021E694;
extern s32 D_0021E698;
extern s32 D_0021EA5C;
extern s32 D_00222950[2];
extern u8 *D_00222B14;
extern s32 D_002237D0[2];
extern s32 D_00223B20;
extern vu0_q D_0022D100;
extern Shake D_0022D1C0;
extern u8 *D_00295898[];
extern Player *D_00363038[];

extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00453BF8(f32, f32);
extern s32 func_0045D7B0(s16, s16, s16, s32, f32, f32, f32, f32);
extern void func_0046BDD0(void *);
extern f32 func_0046C060(void *);
extern void func_0046C978(void *, s32, vu0_q *);
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472630(f32, f32);
extern void func_004729D8(void *);
extern void func_00473868(void *, s32, s32, f32);
extern void func_00473A88(void *, s32, s32);
extern void func_00480EC8(void *, vu0_q, f32);
extern u8 func_004887D8(void *, s32);
extern Particle *func_00492368(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, u32, s32);
extern s32 func_004E1F90(s32, s32, void *);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern Target *func_L00_00508518(void);
extern s32 func_L00_005EE1D8(void *, f32);
extern void func_L00_0061E7D8(s32, s32, s32);
extern void func_L00_0061E8C8(s32);
extern void func_L01_0042D450(void *, vu0_q *, f32, f32, f32, f32, f32, s32, u8, u8, s16, s16, s32);
extern void *func_L01_00485B28(void *, void *, vu0_q *, f32, f32, f32, s32, f32);
extern void *func_L01_004DEDC0(void *, vu0_q *, vu0_q *, s32, f32);
extern s32 func_L01_0056CDB0(void *);
extern void func_L01_0056E7F8(void *);
extern void func_L01_0056FC88(s16, s32);
extern s32 func_L01_00593D50(void *, f32, f32, f32);
extern void func_L01_005A8928(void *);
extern void func_L01_005AB390(void *, vu0_q);
extern s32 func_L01_005AB608(void *, vu0_q);
extern s32 func_L01_005AB670(void *, s32, f32);
extern s32 func_L01_0064E8F0(void *);
extern void func_L05_004D1E30(vu0_q *, vu0_q *, s32, s32, s32);
extern s32 func_L05_004D5DA8(void *, vu0_q *, vu0_q *, s32, f32);
extern void func_L05_004D9FC8(void *);
extern s32 func_L05_004DA3E0(void *);
extern void func_L05_004DB540(void *, s32);
extern void func_L05_004DB588(void *);
extern void func_L05_004DB658(void *, s32);
extern void func_L05_004DBAF8(void *);
extern s32 func_L05_004DBBB0(void *);

/* The level direction of an angle. */
static __inline__ vu0_q heading(f32 angle) {
    f32 pair[2];
    s32 vf15;
    u64 zw = vu0_pair_const(0, 0);

    vu0_sin_cos(angle, pair, vf15);
    return vu0_pack(vu0_pair_floats(pair[1], pair[0]), zw);
}

/* Points a vector along an angle on the level; its w is left alone. */
static __inline__ void face(vu0_q *v, f32 angle) {
    *v = vu0_set_xyz(*v, heading(angle));
}

/* The squared distance of two points on the level. */
static __inline__ f32 distance2_xy(vu0_q a, vu0_q b) {
    vu0_q d = vu0_sub_xyz(a, b);
    vu0_q saved[1];

    saved[0] = d = vu0_sum_xy(vu0_square(d));
    return vu0_read_x(d);
}

/* The level angle of the way from one point to another, read in either order. */
static __inline__ f32 angle_to(vu0_q from, vu0_q to) {
    return func_004539F0(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

static __inline__ f32 angle_from(vu0_q to, vu0_q from) {
    return func_004539F0(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* The length of a vector on the level. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* The quaternion of a turn about an axis. */
static __inline__ void axis_turn(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = axis;

    vu0_normalize_line(&unit);
    *quat = vu0_axis_quat(unit, angle * 0.5f);
}

/* A vector turned about an axis. */
static __inline__ void turn_about(vu0_q *v, vu0_q axis, f32 angle) {
    vu0_q quat, r = *v;

    axis_turn(&quat, axis, angle);
    *v = vu0_spin_back(r, vu0_scale(quat, vu0_root2_q()));
}

/* Whether the state is new; notes that it has been seen. */
static __inline__ s32 first_frame(Moby *moby) {
    s32 first;

    if ((moby->once ^ 1) & 1) {
        moby->once |= 1;
        first = 1;
    } else {
        first = 0;
    }
    return first;
}

/* Starts an animation unless it runs already. */
static __inline__ void animate(Moby *moby, s32 anim, s32 blend) {
    if (moby->anim != anim) {
        func_00473868(moby, anim, blend, 0.0f);
    }
}

/*
 * Runs the boss: its states, attacks, sounds and death. The sparks of state 8 start at a point whose x, y and z are set one by one,
 * and flat gets only its x, y and z: both are read before they are set, as on the disc, and only their w is left.
 */
void func_L05_004D6DC0(Moby *moby) {
    Vars *vars = moby->vars;

    if (moby->state == 0) {
        func_L05_004D9FC8(moby);
    }
    if (func_L05_004DA3E0(moby)) {
        return;
    }
    if (D_0021DDB4 == 2) {
        moby->flags |= 0x41;
        if (vars->f530 != 0) {
            vars->f530->flags |= 0x41;
        }
        return;
    }
    switch (moby->f69) {
    case 0:
        moby->f98 = 0;
        if (func_L05_004DBBB0(moby)) {
            vars->f54A = 1;
            func_L00_0061E7D8(0, 0x400, 1);
            func_L00_0061E8C8(30128);
            moby->f98 = moby->class->f10;
            func_00473A88(moby, 4, 1);
            if (vars->f570 == 0) {
                vars->f56C = 2700;
                func_00472560(1);
                switch (vars->f549 & 3) {
                case 0:
                case 1:
                    func_0045D7B0(0x2AF5, 0x449, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    break;
                case 2:
                    func_0045D7B0(0x2AF6, 0x44A, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    vars->f568 = 15;
                    break;
                case 3:
                    func_0045D7B0(0x2AF7, 0x44B, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    break;
                case 4:
                    func_0045D7B0(0x2AFE, 0x452, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                    break;
                }
            }
            if (vars->f538 != -1) {
                func_00473A88(moby, 2, -1);
            }
        } else if (vars->f54C != -1 && func_L01_0064E8F0(D_00222B14 + (vars->f54C << 8)) && D_0021DDB8 < 30) {
            func_L05_004DB658(moby, 0);
            vars->f80 = 1;
        }
        break;
    case 1:
        if (vars->f320 == 0 && moby->state != 2 && moby->state != 3 && moby->state != 19) {
            vars->f570 = 1;
            func_00473A88(moby, 19, -1);
        }
        break;
    case 2:
        break;
    }
    switch (moby->state) {
    case 1:
        break;
    case 2:
        vars->f85 = 2;
        vars->f80 = 0;
        vars->flags |= 0x400;
        if (first_frame(moby)) {
            animate(moby, 24, 6);
        }
        if (func_L01_005AB670(moby, vars->f538, 0.16666667f)) {
            func_00473A88(moby, 4, -1);
            vars->f80 = 1;
        }
        break;
    case 3:
        func_L01_0056FC88(0x2AFA, 1);
        func_L01_0056FC88(0x2AF6, 1);
        func_L01_0056FC88(0x2AF1, 1);
        func_L01_0056FC88(0x2AF2, 1);
        func_L01_0056FC88(0x2AF8, 1);
        func_L01_0056FC88(0x2AFC, 1);
        func_L01_0056FC88(0x2AFE, 1);
        func_L01_0056FC88(0x2AF5, 1);
        func_L01_0056FC88(0x2AF6, 1);
        func_L01_0056FC88(0x2AF7, 1);
        vars->f85 = 2;
        vars->f570 = 1;
        vars->flags |= 0x400;
        vars->f80 = 0;
        vars->f82 = 0;
        moby->f98 = 0;
        animate(moby, 24, 6);
        if (func_L01_005AB670(moby, vars->f53C, 0.16666667f) || moby->timer > 1200) {
            func_L05_004DB658(moby, 0);
            vars->f80 = 1;
            return;
        }
        break;
    case 19:
        vars->f85 = 2;
        animate(moby, 0, 10);
        if (vars->f320 != 0) {
            moby->f98 = moby->class->f10;
            func_00473A88(moby, 4, 1);
            vars->f570 = 0;
        }
        if (D_00363038[0]->health <= 0.0f && vars->f574 == 0) {
            if (D_0021E694 == 0 && D_0021E698 == 1 && D_00363038[1]->health <= 0.0f) {
                if (vars->f549 >= 2) {
                    D_00223B20++;
                }
                vars->f574 = 1;
            } else if (D_0021E694 != 0 || D_0021E698 != 1) {
                if (vars->f549 >= 2) {
                    D_00223B20++;
                }
                vars->f574 = 1;
            }
        }
        break;
    case 4: {
        s32 ready = 0;

        func_00480EC8(moby, vars->aim, 0.16666667f);
        if (distance2_xy(moby->position, vars->aim) < 256.0f) {
            if (func_00453BF8(moby->yaw, angle_to(moby->position, vars->aim)) < 0.34906584f) {
                ready = 1;
            }
        }
        if ((u8)ready) {
            if (vars->f549 == 0 || vars->f549 == 2) {
                animate(moby, 8, 10);
                func_00473A88(moby, 9, -1);
            } else {
                animate(moby, 6, 4);
                func_00473A88(moby, 8, -1);
            }
            vars->f85 = 2;
        }
        break;
    }
    case 5:
        vars->f85 = 2;
        func_L05_004DBAF8(moby);
        if (moby->timer > 45) {
            animate(moby, 2, 10);
            func_00473A88(moby, 6, -1);
        }
        break;
    case 6:
        vars->f85 = 2;
        func_L05_004DBAF8(moby);
        if (moby->animFlags & 2) {
            func_00473A88(moby, 4, -1);
        }
        break;
    case 8: {
        vu0_q position;
        f32 size;
        f32 yaw;
        s32 side;
        s32 i;

        vars->f85 = 2;
        if (first_frame(moby)) {
            if (--vars->f564 <= 0 && moby->state != 3) {
                func_0045D7B0(0x2AFA, 0x44E, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                vars->f564 = 10;
                if (vars->f56C < 600) {
                    vars->f56C = 600;
                }
            }
        }
        if (moby->animFlags & 2) {
            if (vars->f549 == 1 || vars->f549 == 3) {
                animate(moby, 24, 10);
                func_00473A88(moby, 11, -1);
            } else {
                animate(moby, 8, 10);
                func_00473A88(moby, 9, -1);
            }
        }
        size = 0.75f;
        func_0046C978(moby, 2, &position);
        yaw = angle_to(moby->position, D_0022D100);
        side = 1;
        for (i = 4; i >= 0; i--) {
            vu0_q start, velocity;
            Particle *p;
            f32 offset, speed, pitch;

            side = -side;
            offset = vu0_lane_x(position);
            offset += func_00472630(0.0f, size);
            start = vu0_set_x(start, vu0_float_x(offset));
            offset = vu0_lane_y(position);
            offset += func_00472630(0.0f, size);
            start = vu0_set_y(start, vu0_float_x(offset));
            offset = vu0_lane_z(position);
            offset += func_00472630(0.0f, size);
            start = vu0_set_z(start, vu0_float_x(offset));
            speed = func_004725D8(size * 0.5f * 0.016666668f, size * 0.016666668f);
            pitch = func_00472630(0.0f, 1.3962634f);
            velocity = func_004FE850(D_002237D0, speed, func_00453B10(yaw, func_00472630(0.0f, 1.5707964f)), pitch);
            p = func_00492368(&start, 0.0f, 1.0f, 1.01f, size * 210000.0f, side, &velocity, 0x307F7F7F, 0);
            if (p != 0) {
                ParticleVars *pv;
                f32 spread;

                p->render = 0x48;
                *(s16 *)&p->alpha = func_00472590(10, 20);
                pv = (ParticleVars *)p->vars;
                p->f9 = 100;
                spread = func_00472590(1, 10);
                p->velocity = vu0_set_w(p->velocity, vu0_w_float(spread));
                pv->f4 = 3;
                pv->fA = 0x7F;
                pv->fB = p->alpha;
                p->texture = *D_00295898[91];
            }
        }
        if (func_L00_005EE1D8(moby, 43.0f)) {
            vu0_q point;

            func_0046C978(moby, 2, &point);
            func_L01_0042D450(moby, &point, 3.0f, 3.5f, 0.0f, 1.5f, 1.4f, 0, 0x7F, 0x30, 100, 75, 0);
            func_004E1F90(11, 0, moby);
        }
        if (func_L00_005EE1D8(moby, 44.0f)) {
            vu0_q point;

            D_0022D1C0.f40 = 0.1f;
            D_0022D1C0.f48 = 90;
            D_0022D1C0.f20 = 0.2f;
            D_0022D1C0.f28 = 60;
            D_0022D1C0.f2C = 0;
            func_0046C978(moby, 2, &point);
            point = vu0_add_z(point, vu0_const_x(0x3E800000));
            func_L01_00485B28(moby, D_00222950, &point, 3.0f, 22.5f, 40.0f, 0, 0.0f);
            func_L01_00485B28(moby, D_00222950, &point, 2.5f, 22.5f, 40.0f, 0, 0.0f);
        }
        {
            f32 frame = func_0046C060(moby);

            if (frame > 11.0f && frame < 38.0f) {
                func_L01_005AB390(moby, vars->aim);
            }
        }
        break;
    }
    case 9:
        vars->f85 = 2;
        moby->f48 = 1.5f;
        if (first_frame(moby)) {
            if (--vars->f568 <= 0 && moby->state != 3) {
                func_0045D7B0(0x2AF6, 0x44A, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
                vars->f568 = 15;
                if (vars->f56C < 600) {
                    vars->f56C = 600;
                }
            }
        }
        func_L05_004DBAF8(moby);
        if (moby->timer > 120) {
            if (vars->f549 == 0 || vars->f549 == 2) {
                func_00473A88(moby, 15, -1);
                animate(moby, 1, 10);
            } else {
                animate(moby, 24, 10);
                func_00473A88(moby, 11, -1);
            }
        }
        if (func_L00_005EE1D8(moby, 3.0f)) {
            vu0_q muzzle, flat, direction;
            Target *target;

            func_0046C978(moby, 3, &muzzle);
            func_004E1F90(3, 0, moby);
            target = func_L00_00508518();
            face(&flat, func_00453B10(angle_to(moby->position, target->position), -0.08726646f));
            direction = vu0_resize_at(&flat, func_004725D8(10.0f, 15.0f) * 0.016666668f);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_0046C978(moby, 4, &muzzle);
            target = func_L00_00508518();
            face(&flat, func_00453B10(angle_to(moby->position, target->position), 0.08726646f));
            direction = vu0_resize_at(&flat, func_004725D8(10.0f, 15.0f) * 0.016666668f);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
        }
        if (func_L00_005EE1D8(moby, 14.0f)) {
            vu0_q muzzle, flat, direction;
            Target *target;

            func_0046C978(moby, 5, &muzzle);
            func_004E1F90(3, 0, moby);
            target = func_L00_00508518();
            face(&flat, func_00453B10(angle_to(moby->position, target->position), -0.08726646f));
            direction = vu0_resize_at(&flat, func_004725D8(10.0f, 15.0f) * 0.016666668f);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_0046C978(moby, 6, &muzzle);
            target = func_L00_00508518();
            face(&flat, func_00453B10(angle_to(moby->position, target->position), 0.08726646f));
            direction = vu0_resize_at(&flat, func_004725D8(10.0f, 15.0f) * 0.016666668f);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
        }
        if (func_L00_005EE1D8(moby, 25.0f)) {
            vu0_q muzzle, flat, direction;
            Target *target;

            func_0046C978(moby, 7, &muzzle);
            func_004E1F90(3, 0, moby);
            target = func_L00_00508518();
            face(&flat, func_00453B10(angle_to(moby->position, target->position), -0.08726646f));
            direction = vu0_resize_at(&flat, func_004725D8(10.0f, 15.0f) * 0.016666668f);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_0046C978(moby, 8, &muzzle);
            target = func_L00_00508518();
            face(&flat, func_00453B10(angle_to(moby->position, target->position), 0.08726646f));
            direction = vu0_resize_at(&flat, func_004725D8(10.0f, 15.0f) * 0.016666668f);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
        }
        break;
    case 11:
        vars->f85 = 2;
        func_L01_005AB608(moby, vars->aim);
        if (moby->timer > 10) {
            animate(moby, 20, 10);
            moby->animFlags |= 0x10;
            func_00473A88(moby, 12, -1);
        }
        break;
    case 12:
        vars->f85 = 2;
        func_L01_005AB608(moby, vars->aim);
        if (moby->animFlags & 2) {
            animate(moby, 21, 10);
            moby->animFlags &= ~0x10;
            func_00473A88(moby, 13, -1);
        }
        break;
    case 13:
        vars->f85 = 2;
        func_L01_005AB608(moby, vars->aim);
        if (moby->timer > 300 && (moby->animFlags & 2)) {
            animate(moby, 22, 10);
            moby->animFlags |= 0x10;
            func_00473A88(moby, 14, -1);
        }
        if (func_L00_005EE1D8(moby, 2.0f)) {
            vu0_q start, path;
            f32 pitch;

            func_0046C978(moby, 10, &start);
            path = vu0_sub_xyz(vars->aim, start);
            pitch = func_004539F0(length_xy(path), vu0_lane_z(path));
            {
                f32 length = 0.13333334f;

                clear_z(&path);
                turn_about(&path, moby->up, -1.3089969f);
                path = vu0_set_z(path, vu0_float_x(-pitch));
                path = vu0_resize_at(&path, length);
            }
            func_L05_004D1E30(&start, &path, 0, 0, 0);
            func_0046C978(moby, 9, &start);
            path = vu0_sub_xyz(vars->aim, start);
            pitch = func_004539F0(length_xy(path), vu0_lane_z(path));
            {
                f32 length = 0.13333334f;

                clear_z(&path);
                turn_about(&path, moby->up, 1.3089969f);
                path = vu0_set_z(path, vu0_float_x(-pitch));
                path = vu0_resize_at(&path, length);
            }
            func_L05_004D1E30(&start, &path, 1, 0, 1);
        }
        break;
    case 14:
        vars->f85 = 2;
        func_004887D8(moby, 1);
        if (moby->animFlags & 2) {
            moby->animFlags &= ~0x10;
            func_00473A88(moby, 15, -1);
            animate(moby, 1, 10);
        }
        break;
    case 15:
        vars->f85 = 2;
        func_L05_004DBAF8(moby);
        if (moby->timer > 20) {
            animate(moby, 2, 10);
            func_00473A88(moby, 16, -1);
        }
        if (func_00453BF8(moby->yaw, angle_from(vars->aim, moby->position)) > 1.3962634f) {
            vars->f548 = 0;
            func_00473A88(moby, 10, -1);
            animate(moby, 3, 10);
        }
        if (func_L00_005EE1D8(moby, 3.0f)) {
            vu0_q muzzle, flat, direction;
            Target *target;

            func_0046C978(moby, 3, &muzzle);
            func_004E1F90(3, 0, moby);
            target = func_L00_00508518();
            face(&flat, func_00453B10(angle_to(moby->position, target->position), -0.08726646f));
            direction = vu0_resize_at(&flat, func_004725D8(10.0f, 15.0f) * 0.016666668f);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_0046C978(moby, 4, &muzzle);
            target = func_L00_00508518();
            face(&flat, func_00453B10(angle_to(moby->position, target->position), 0.08726646f));
            direction = vu0_resize_at(&flat, func_004725D8(10.0f, 15.0f) * 0.016666668f);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
        }
        if (func_L00_005EE1D8(moby, 14.0f)) {
            vu0_q muzzle, flat, direction;
            Target *target;

            func_0046C978(moby, 5, &muzzle);
            func_004E1F90(3, 0, moby);
            target = func_L00_00508518();
            face(&flat, func_00453B10(angle_to(moby->position, target->position), -0.08726646f));
            direction = vu0_resize_at(&flat, func_004725D8(10.0f, 15.0f) * 0.016666668f);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_0046C978(moby, 6, &muzzle);
            target = func_L00_00508518();
            face(&flat, func_00453B10(angle_to(moby->position, target->position), 0.08726646f));
            direction = vu0_resize_at(&flat, func_004725D8(10.0f, 15.0f) * 0.016666668f);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
        }
        if (func_L00_005EE1D8(moby, 25.0f)) {
            vu0_q muzzle, flat, direction;
            Target *target;

            func_0046C978(moby, 7, &muzzle);
            func_004E1F90(3, 0, moby);
            target = func_L00_00508518();
            face(&flat, func_00453B10(angle_to(moby->position, target->position), -0.08726646f));
            direction = vu0_resize_at(&flat, func_004725D8(10.0f, 15.0f) * 0.016666668f);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_0046C978(moby, 8, &muzzle);
            target = func_L00_00508518();
            face(&flat, func_00453B10(angle_to(moby->position, target->position), 0.08726646f));
            direction = vu0_resize_at(&flat, func_004725D8(10.0f, 15.0f) * 0.016666668f);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
        }
        break;
    case 16:
        vars->f85 = 2;
        func_L05_004DBAF8(moby);
        if (func_L00_005EE1D8(moby, 1.0f)) {
            vu0_q start, path;

            func_0046C978(vars->f530, 0, &start);
            path = vu0_sub_xyz(vars->aim, start);
            path = vu0_resize_at(&path, 0.8333334f);
            func_L01_004DEDC0(moby, &path, &start, 0, vars->f288);
            vars->f548++;
        }
        if (func_L00_005EE1D8(moby, 3.0f)) {
            vu0_q muzzle, flat, direction;
            Target *target;

            func_0046C978(moby, 3, &muzzle);
            func_004E1F90(3, 0, moby);
            target = func_L00_00508518();
            face(&flat, func_00453B10(angle_to(moby->position, target->position), -0.08726646f));
            direction = vu0_resize_at(&flat, func_004725D8(10.0f, 15.0f) * 0.016666668f);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_0046C978(moby, 4, &muzzle);
            target = func_L00_00508518();
            face(&flat, func_00453B10(angle_to(moby->position, target->position), 0.08726646f));
            direction = vu0_resize_at(&flat, func_004725D8(10.0f, 15.0f) * 0.016666668f);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
        }
        if (func_L00_005EE1D8(moby, 14.0f)) {
            vu0_q muzzle, flat, direction;
            Target *target;

            func_0046C978(moby, 5, &muzzle);
            func_004E1F90(3, 0, moby);
            target = func_L00_00508518();
            face(&flat, func_00453B10(angle_to(moby->position, target->position), -0.08726646f));
            direction = vu0_resize_at(&flat, func_004725D8(10.0f, 15.0f) * 0.016666668f);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_0046C978(moby, 6, &muzzle);
            target = func_L00_00508518();
            face(&flat, func_00453B10(angle_to(moby->position, target->position), 0.08726646f));
            direction = vu0_resize_at(&flat, func_004725D8(10.0f, 15.0f) * 0.016666668f);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
        }
        if (func_L00_005EE1D8(moby, 25.0f)) {
            vu0_q muzzle, flat, direction;
            Target *target;

            func_0046C978(moby, 7, &muzzle);
            func_004E1F90(3, 0, moby);
            target = func_L00_00508518();
            face(&flat, func_00453B10(angle_to(moby->position, target->position), -0.08726646f));
            direction = vu0_resize_at(&flat, func_004725D8(10.0f, 15.0f) * 0.016666668f);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_0046C978(moby, 8, &muzzle);
            target = func_L00_00508518();
            face(&flat, func_00453B10(angle_to(moby->position, target->position), 0.08726646f));
            direction = vu0_resize_at(&flat, func_004725D8(10.0f, 15.0f) * 0.016666668f);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
            func_L05_004D5DA8(moby, &muzzle, &direction, 0, vars->f289);
        }
        if (((moby->animFlags & 2) && vars->f548 >= 8) || func_00453BF8(moby->yaw, angle_from(vars->aim, moby->position)) > 1.3962634f) {
            vars->f548 = 0;
            func_00473A88(moby, 10, -1);
            animate(moby, 3, 10);
        }
        break;
    case 10:
        func_L05_004DBAF8(moby);
        vars->f85 = 2;
        if (moby->animFlags & 2) {
            func_00473A88(moby, 4, -1);
        }
        break;
    case 17:
        vars->f85 = 2;
        vars->f570 = 1;
        moby->animFlags |= 0x10;
        if (moby->animFlags & 2) {
            vu0_q point;

            func_0046C978(moby, 3, &point);
            D_0022D1C0.f40 = 0.05f;
            D_0022D1C0.f48 = 30;
            D_0022D1C0.f20 = 0.1f;
            D_0022D1C0.f28 = 20;
            D_0022D1C0.f2C = 0;
            func_004729D8(moby);
            func_L01_0056CDB0(moby);
            func_L01_0056E7F8(moby);
            func_L01_005A8928(moby);
            moby->flags &= ~0x41;
            func_0046BDD0(vars->f530);
            vars->f530 = 0;
            func_L00_0061E7D8(0, 0x400, 0);
            func_00473A88(moby, 18, 2);
            D_0021EA5C = 1;
            func_004E1F90(10, 0, moby);
            return;
        }
        break;
    }
    func_L05_004DB540(moby, 1);
    func_L05_004DB588(moby);
    func_L01_00593D50(moby, 32.0f, -1.0f, 0.0f);
}
