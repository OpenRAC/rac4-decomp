/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    s32 f0;
} Type3;

typedef struct {
    u8 pad0[0x10A];
    u8 f10A;
    u8 f10B;
    Type3 *f10C;
} Type4;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Type5;

typedef struct {
    s32 f0;
    s32 f4;
} Type6;

typedef struct {
    f32 f0;
    f32 f4;
} Type7;

typedef struct {
    u8 pad0[0x50];
    Type4 f50;
} Type8;

typedef struct {
    u8 pad0[0x83];
    u8 f83;
    u8 pad84[0xBC - 0x84];
    s32 fBC;
    u8 padC0[0x310 - 0xC0];
    vu0_q f310;
    void *f320;
    u8 pad324[0x468 - 0x324];
    s32 move_path;
    u8 pad46C[0x485 - 0x46C];
    u8 path_done;
    u8 pad486[0x590 - 0x486];
    vu0_q home;
    vu0_q goal;
    u8 pad5B0[0x10];
    vu0_q f5C0;
    u8 pad5D0[0x10];
    s16 timer;
    s16 mode_timer;
    s16 f5E4;
    s16 f5E6;
    u8 pad5E8[2];
    s16 attack;
    f32 f5EC;
    u8 pad5F0[8];
    f32 f5F8;
    f32 f5FC;
    u8 pad600[0x12];
    u8 f612;
} Type2;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 state;
    u8 pad21[3];
    Type5 *f24;
    u8 pad28[0x68 - 0x28];
    u8 f68;
    u8 mode;
    u8 pad6A[0x98 - 0x6A];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Type2 *vars;
    u8 padB0[0xE];
    u8 entered;
    u8 padBF;
    vu0_q fC0;
    vu0_q fD0;
    vu0_q fE0;
    u8 padF0[8];
    f32 yaw;
} Type1;

typedef struct {
    u8 f;
} Flag;
typedef s32 (*Callback)(void *, s32);

extern s32 timer_tick_short(s16 *);
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern f32 angle_distance(f32, f32);
extern f32 func_0046C940(void *);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern void func_00474368(void *, u8, s32);
extern Type6 *func_00476ED0(void *);
extern s32 func_00481888(void *);
extern s32 func_00481900(void *, s32, Callback, s32, s32, f32, s32);
extern s32 func_00481A48(void *, s32, s32);
extern u8 func_00483D08(void *);
extern u8 func_00483D30(void *);
extern vu0_q func_004FF948(void *, f32, f32);
extern s32 func_L00_00621580__pal(void *, vu0_q, f32, f32);
extern void func_L01_004B7F00(void *);
extern void func_L01_004B8290(void *);
extern void func_L01_004B84A0(void *, s32);
extern void func_L01_004B8520(void *);
extern void func_L01_004B8618(void *, s32);
extern void func_L01_004B8A78(void *);
extern void func_L01_004B8AD8(void *, vu0_q);
extern s32 func_L01_004B8D08(void *);
extern void func_L01_004B8DC8(void *, s64);
extern void func_L01_004B8E58(void *, f32);
extern s32 func_L01_004B8ED0(void *, vu0_q, f32);
extern vu0_q func_L01_004B9138(void *);
extern void func_L01_004B91E0(void *);
extern s32 func_L01_004B9298(void *);
extern void func_L01_004B92D0(void *, s32);
extern void func_L01_004B9320(void *);
extern void func_L01_004B9420(void *, f32);
extern void func_L01_004B9D88(void *);
extern void func_L01_0058BE08(void *, s32, vu0_q *);
extern s32 func_L01_005A72B8(void *, void *);
extern vu0_q func_L01_005ACBE0(void *, vu0_q, f32);
extern s32 func_L01_005AF6A8(void *, f32);
extern s32 func_L01_005AFA00(void *, s32, f32);
extern void func_L01_005B00B8(void *, f32, f32);
extern u8 func_L01_005B3880(void *);
extern void func_L01_005B9478(void *, s32);
extern u8 path_find_nearest_point(vu0_q, Type3 *, s32);
extern f32 func_L01_00653FD8(f32);
extern vu0_q projectile_lead_target(void *, void *, vu0_q, f32, f32);
extern vu0_q func_L01_006547B0(void *, void *, vu0_q, f32, f32, s32);
extern void func_L01_00656A28(vu0_q *);

extern s32 func_L01_004BA750(void *, s32);
extern s32 func_L01_004BA7B0(void *, s32);
extern s32 func_L01_004BA800(void *, s32);
extern s32 func_L01_004BA870(void *, s32);
extern s32 func_L01_004BA908(void *, s32);
extern s32 func_L01_004BA988(void *, s32);

extern Type7 D_L01_003AAD98[];
extern Type3 *level_splines[];
extern s32 D_00223220[2];

static __inline__ s32 first_frame(Type1 *o) {
    if ((o->entered ^ 1) & 1) {
        o->entered |= 1;
        return 1;
    }
    return 0;
}

static __inline__ s32 first_check(Type1 *o) {
    if (!(o->entered & 2)) {
        o->entered |= 2;
        return 1;
    }
    return 0;
}

/* Squared distance of two points in the xy plane. */
static __inline__ f32 dist2_xy(vu0_q b, vu0_q a) {
    vu0_q saved[1];
    vu0_q d;

    __asm__("vsub.xyz %0, %1, %2" : "=j"(d) : "0"(a), "j"(b));

    d = vu0_mul(d, d);
    d = vu0_sum_xy(d);
    saved[0] = d;
    return vec_x(d);
}

/* Dot product of two vectors. */
static __inline__ f32 dot_xyz(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q d = vu0_sum_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = d;
    return vec_x(d);
}

/* Heading from a to b. */
static __inline__ f32 heading(vu0_q a, vu0_q b) {
    return func_00454208(vec_x(b) - vec_x(a), vec_y(b) - vec_y(a));
}

/* Heading of a as seen from b. */
static __inline__ f32 heading_of(vu0_q a, vu0_q b) {
    return func_00454208(vec_x(a) - vec_x(b), vec_y(a) - vec_y(b));
}

/* Heading from the object's muzzle to its aim point. */
static __inline__ f32 heading_to_aim(Type1 *o, Type2 *s) {
    f32 x, y;

    x = vu0_lane_x(s->f310);
    x -= vec_x(func_L01_004B9138(o));
    y = vu0_lane_y(s->f310);
    y -= vec_y(func_L01_004B9138(o));
    return func_00454208(x, y);
}

/* Turn a vector into the object's own basis. */
static __inline__ vu0_q to_basis(Type1 *o, vu0_q *p) {
    vu0_q m[3];

    m[0] = o->fC0;
    m[1] = o->fD0;
    m[2] = o->fE0;
    func_L01_00656A28(m);
    return vu0_turn_xyz(*p, m);
}

/* Turn a vector into the object's own basis and return the squared xy distance from the object to its aim point. */
static __inline__ f32 to_basis_range(Type1 *o, Type2 *s, vu0_q *p) {
    vu0_q m[3];
    vu0_q saved[1];
    vu0_q d;

    m[0] = o->fC0;
    m[1] = o->fD0;
    m[2] = o->fE0;
    func_L01_00656A28(m);
    *p = vu0_turn_xyz(*p, m);
    __asm__("vsub.xyz %0, %1, %2" : "=j"(d) : "0"(o->f10), "j"(s->f310));
    d = vu0_mul(d, d);
    d = vu0_sum_xy(d);
    saved[0] = d;
    return vec_x(d);
}

/* Move the aim point towards the target, faster when the object is close to it. */
#define AIM(o, s) \
    if (s->f320) { \
        vu0_q v; \
        f32 speed = 0.0f; \
        f32 scale; \
        func_L01_0058BE08(o, 0, &v); \
        v = to_basis(o, &v); \
        if (dist2_xy(s->f310, o->f10) < s->f5FC * s->f5FC * 49.0f) speed = 100.0f; \
        scale = func_L01_00653FD8(0.8000001f); \
        s->f310 = func_L01_006547B0(o, s->f320, v, scale, speed, 3); \
    }

#define AIM_RANGE(o, s) \
    if (s->f320) { \
        vu0_q v; \
        f32 speed = 0.0f; \
        f32 scale; \
        func_L01_0058BE08(o, 0, &v); \
        if (to_basis_range(o, s, &v) < s->f5FC * s->f5FC * 49.0f) speed = 100.0f; \
        scale = func_L01_00653FD8(0.8000001f); \
        s->f310 = func_L01_006547B0(o, s->f320, v, scale, speed, 3); \
    }

static __inline__ void set_path(Type4 *p, Type3 *path, vu0_q *pos) {
    p->f10C = path;
    p->f10A = path_find_nearest_point(*pos, path, 1);
    p->f10B = path->f0 - 1;
}

/* Shorten the xy part of a vector to a length. */
static __inline__ vu0_q resize_xy(vu0_q v, f32 length) {
    vu0_q r, sum, scale;
    vu0_q saved[1];
    s32 bits;

    scale = vu0_move_x(length);
    r = vu0_copy(v);
    sum = vu0_mul(r, r);
    sum = vu0_sum_xy(sum);
    __asm__("vrsqrt Q, %1x, %2x\n\tqmfc2.ni %0, %2" : "=r"(bits) : "j"(scale), "j"(sum));
    saved[0] = sum;
    if (bits) {
        __asm__("vwaitq");
        r = v;
        __asm__("vmulq.xy %0, %0, Q" : "=j"(r) : "0"(r));
    } else {
        __asm__("vsub.xy %0, $vf0, $vf0" : "=j"(r) : "0"(r));
    }
    return r;
}


/* Updates a hovering gunner drone: its mode picks the behavior from the target it finds, and its
   state moves it, aims, fires its attacks and plays the matching actions. */
void func_L01_004B6130(Type1 *moby)
{
    Type2 *vars;

    if (!moby->mode && !moby->state) func_L01_004B7F00(moby);
    func_L01_004B8290(moby);
    vars = moby->vars;
    switch (moby->mode) {
    case 2:
        if (func_L01_005A72B8(moby, &vars->f310) && vars->f320 && dist2_xy(vars->f310, vars->home) > 49.0f)
            func_00474368(moby, 5, 4);
        break;
    case 3:
        if (first_check(moby)) vars->mode_timer = func_00472E70(100, 200);
        if (func_L01_005A72B8(moby, &vars->f310) && vars->f320) {
            func_00474368(moby, 6, 4);
        } else if (timer_tick_short(&vars->mode_timer)) {
            func_00474368(moby, 3, 2);
        }
        break;
    case 4:
        if (!func_L01_005A72B8(moby, &vars->f310) || !vars->f320) {
            if (vars->f83) {
                vars->fBC = 0;
                func_00481A48(moby, vars->f83, 0);
            }
            func_00474368(moby, 4, 3);
        }
        break;
    case 6:
        if (func_L01_005A72B8(moby, &vars->f310) && vars->f320) {
            if (!vars->path_done && vars->move_path != -1)
                func_00474368(moby, 0x15, 8);
            else
                func_00474368(moby, 0x17, 8);
        }
        break;
    case 7:
        if (first_check(moby)) {
            func_00481900(moby, 9, 0, 0, 0, 0.0f, 0);
            vars->mode_timer = func_00472E70(100, 200);
        }
        if (func_L01_005A72B8(moby, &vars->f310) && vars->f320) {
            func_00474368(moby, 0x17, 8);
        } else if (timer_tick_short(&vars->mode_timer)) {
            func_00474368(moby, 0x12, 6);
        }
        break;
    case 8:
        if (!func_L01_005A72B8(moby, &vars->f310) || !vars->f320) {
            if (vars->f83) {
                vars->fBC = 0;
                func_00481A48(moby, vars->f83, 0);
            }
            func_00474368(moby, 0x16, 7);
        }
        break;
    case 5:
    case 9:
    case 10:
        break;
    }

    switch (moby->state) {
    case 2:
    case 4:
    case 14:
    case 37:
        break;
    case 3:
        if (first_frame(moby)) {
            func_00481900(moby, 2, func_L01_004BA750, 1, 0, 0.0f, 0);
            vars->f5EC = 1.0f;
        }
        if (vars->f5EC > 0.0f) {
            vars->f5EC -= 0.036000002f;
            if (vars->f5EC <= 0.0f) vars->f5EC = 0.0f;
            func_L01_004B8E58(moby, vars->f5EC);
        }
        break;
    case 5:
        if (first_frame(moby)) {
            func_00481900(moby, 1, func_L01_004BA7B0, 1, 0, 0.0f, 0);
            moby->f98 = moby->f24->f10;
            vars->f5EC = 0.0f;
        }
        if (vars->f5EC < 1.0f) {
            vars->f5EC += 0.012f;
            if (vars->f5EC >= 1.0f) vars->f5EC = 1.0f;
            func_L01_004B8E58(moby, vars->f5EC);
        }
        break;
    case 6: {
        f32 h;
        Flag ok;

        if (first_frame(moby)) {
            f32 angle;
            vu0_q offset;
            f32 length;

            if (vars->attack == -1) vars->attack = func_L01_004B8D08(moby);
            length = func_00472EB8(D_L01_003AAD98[vars->attack].f0, D_L01_003AAD98[vars->attack].f4);
            angle = heading_of(vars->home, vars->f310);
            angle = func_00454328(angle, func_00472EB8(-0.7853982f, 0.7853982f));
            offset = func_004FF948(D_00223220, length * vars->f5F8, angle);
            vars->goal = vu0_add_xyz(vars->home, offset);
        }
        if (vars->attack == -1 || vars->attack == 3)
            h = heading_of(vars->home, vars->goal);
        else
            h = heading_to_aim(moby, vars);
        ok.f = 0;
        if (func_L01_004B8ED0(moby, vars->goal, h)) ok.f = vars->f5E4 == 0;
        if (ok.f) func_L01_004B8DC8(moby, vars->attack);
        break;
    }
    case 7:
        AIM(moby, vars)
        if (first_frame(moby)) func_00481900(moby, 4, func_L01_004BA800, 0, 0, 0.0f, 0);
        func_L01_004B8ED0(moby, vars->goal,
            heading_to_aim(moby, vars));
        break;
    case 8:
        AIM_RANGE(moby, vars)
        if (first_frame(moby)) vars->timer = 25;
        func_L01_004B8ED0(moby, vars->goal,
            heading_to_aim(moby, vars));
        if (timer_tick_short(&vars->timer)) func_00474368(moby, 9, -1);
        break;
    case 9: {
        vu0_q pos;

        AIM_RANGE(moby, vars)
        if (first_frame(moby)) {
            vars->f5E6 = 3;
            func_00481900(moby, 5, func_L01_004BA870, 0, 0, 0.0f, 0);
            func_L01_005B9478(moby, 1);
        }
        pos = func_L01_004B9138(moby);
        func_L01_004B8ED0(moby, pos, heading(pos, vars->f310));
        break;
    }
    case 10: {
        vu0_q pos = func_L01_004B9138(moby);

        func_L01_004B8ED0(moby, pos, heading(pos, vars->f310));
        if (first_frame(moby)) func_00481900(moby, 10, func_L01_004BA908, 0, 0, 0.0f, 0);
        break;
    }
    case 11: {
        vu0_q pos;

        if (first_frame(moby)) func_L01_004B9320(moby);
        pos = func_L01_004B9138(moby);
        func_L01_004B8ED0(moby, pos, heading(pos, vars->f5C0));
        func_L01_004B9420(moby, 1.0f - vars->timer / 25.0f);
        if (timer_tick_short(&vars->timer)) func_00474368(moby, 12, -1);
        break;
    }
    case 12: {
        vu0_q pos;

        if (first_frame(moby)) {
            func_00481900(moby, 12, 0, 0, 0, 0.0f, 0);
            vars->f5EC = 0.0f;
            vars->timer = 250;
        }
        pos = func_L01_004B9138(moby);
        func_L01_004B8ED0(moby, pos, heading(pos, vars->f5C0));
        func_L01_004B9420(moby, 1.0f);
        if (timer_tick_short(&vars->timer) || dot_xyz(vu0_sub_xyz(vars->f310, moby->f10), moby->fC0) < 0.0f)
            func_00474368(moby, 13, -1);
        break;
    }
    case 13:
        if (first_frame(moby)) func_00481900(moby, 14, 0, 0, 0, 0.0f, 0);
        if (func_00483D08(moby) != 14) func_L01_004B8A78(moby);
        break;
    case 15:
        if (first_frame(moby)) {
            func_00481900(moby, 7, func_L01_004BA988, 1, 0, 4.5f, 0);
            func_L01_005B00B8(moby, 0.16000001f, 0.24000001f);
            func_L01_004B91E0(moby);
        }
        break;
    case 16:
        if (first_check(moby)) {
            vars->f5E4 = 0;
            vars->attack = -1;
        }
        if (!func_00483D30(moby)) func_00474368(moby, 6, 4);
        func_L01_004B8ED0(moby, func_L01_004B9138(moby), moby->yaw);
        break;
    case 17:
        if (first_frame(moby)) {
            func_L01_004B8618(moby, 0);
            return;
        }
        break;
    case 18:
        if (first_frame(moby)) vars->timer = func_00472E70(100, 250);
        func_L01_005AF6A8(moby, moby->yaw);
        if (timer_tick_short(&vars->timer)) func_00474368(moby, 0x13, -1);
        break;
    case 19:
        if (first_frame(moby)) vars->goal = func_L01_005ACBE0(moby, vars->home, 8.0f);
        func_L00_00621580__pal(moby, vars->goal, 0.120000005f, heading(moby->f10, vars->goal));
        if ((func_00476ED0(moby)->f4 & 4) || (func_00476ED0(moby)->f4 & 0x200) || (func_00476ED0(moby)->f4 & 0x400)) {
            if (func_00472E40(4))
                func_00474368(moby, 0x12, -1);
            else
                func_00474368(moby, 0x14, -1);
        }
        break;
    case 20:
        if (first_frame(moby)) func_00481900(moby, 8, 0, 0, 0, 0.0f, 0);
        if (func_00483D08(moby) != 8) func_00474368(moby, 0x12, -1);
    case 21:
        if (first_frame(moby)) {
            if (vars->move_path >= 0) set_path(&((Type8 *)vars)->f50, level_splines[vars->move_path], &moby->f10);
        }
        if (func_L01_005AFA00(moby, vars->move_path, 0.20000002f) || dist2_xy(vars->f310, moby->f10) < 36.0f) {
            vars->path_done = 1;
            func_00474368(moby, 0x17, 8);
        }
        break;
    case 22:
        func_L01_005AF6A8(moby, moby->yaw);
        break;
    case 23:
        if (first_frame(moby)) vars->f612 = func_L01_004B9298(moby);
        func_L01_005AF6A8(moby, heading_of(vars->f310, moby->f10));
        if (!vars->f5E4) func_L01_004B92D0(moby, vars->f612);
        break;
    case 24:
        if (first_frame(moby)) {
            vu0_q offset;
            f32 length = func_00472EB8(0.0f, 5.0f) + 20.0f;
            f32 angle = heading_of(moby->f10, vars->f310);

            angle = func_00454328(angle, func_00472EB8(-0.7853982f, 0.7853982f));
            offset = func_004FF948(D_00223220, length, angle);
            vars->goal = vu0_add_xyz(vars->f310, offset);
        }
        func_L00_00621580__pal(moby, vars->goal, 0.120000005f, heading(moby->f10, vars->f310));
        if ((func_00476ED0(moby)->f4 & 4) || (func_00476ED0(moby)->f4 & 0x200)) func_00474368(moby, 0x19, -1);
        break;
    case 25:
        if (vars->f320) {
            vu0_q v;
            f32 scale;

            func_L01_0058BE08(moby, 0, &v);
            v = to_basis(moby, &v);
            scale = func_L01_00653FD8(0.8000001f);
            vars->f310 = projectile_lead_target(moby, vars->f320, v, scale, 0.0f);
        }
        if (first_frame(moby)) func_00481900(moby, 4, func_L01_004BA800, 0, 0, 0.0f, 0);
        func_L01_004B8AD8(moby, vars->f310);
        func_L01_005AF6A8(moby, moby->yaw);
        break;
    case 26:
        AIM_RANGE(moby, vars)
        if (first_frame(moby)) vars->timer = 25;
        func_L01_004B8AD8(moby, vars->f310);
        func_L01_005AF6A8(moby, moby->yaw);
        if (timer_tick_short(&vars->timer)) {
            func_00474368(moby, 0x1B, -1);
        } else if (dist2_xy(vars->f310, moby->f10) < 36.0f) {
            func_00474368(moby, 0x22, -1);
        }
        break;
    case 27:
        AIM_RANGE(moby, vars)
        if (first_frame(moby)) {
            vars->f5E6 = 3;
            func_L01_005B9478(moby, 0);
            func_00481900(moby, 5, func_L01_004BA870, 0, 0, 0.0f, 0);
        }
        func_L01_004B8AD8(moby, vars->f310);
        func_L01_005AF6A8(moby, moby->yaw);
        break;
    case 28:
        if (first_frame(moby)) {
            vu0_q offset;
            f32 length = func_00472EB8(0.0f, 3.0f) + 15.0f;
            f32 angle = heading_of(moby->f10, vars->f310);

            angle = func_00454328(angle, func_00472EB8(-0.5235988f, 0.5235988f));
            offset = func_004FF948(D_00223220, length, angle);
            vars->goal = vu0_add_xyz(vars->f310, offset);
        }
        func_L00_00621580__pal(moby, vars->goal, 0.120000005f, heading(moby->f10, vars->f310));
        if ((func_00476ED0(moby)->f4 & 4) || (func_00476ED0(moby)->f4 & 0x200)) func_00474368(moby, 0x1D, -1);
        break;
    case 29:
        func_L01_004B8AD8(moby, vars->f310);
        func_L01_005AF6A8(moby, moby->yaw);
        if (first_frame(moby)) func_00481900(moby, 10, func_L01_004BA908, 0, 0, 0.0f, 0);
        break;
    case 30:
        if (first_frame(moby)) func_L01_004B9320(moby);
        func_L01_004B8AD8(moby, vars->f5C0);
        func_L01_005AF6A8(moby, moby->yaw);
        func_L01_004B9420(moby, 1.0f - vars->timer / 25.0f);
        if (timer_tick_short(&vars->timer)) func_00474368(moby, 0x1F, -1);
        break;
    case 31:
        if (first_frame(moby)) {
            func_00481900(moby, 12, 0, 0, 0, 0.0f, 0);
            if (moby->f68 != 0x20) {
                vars->f5EC = 0.0f;
                vars->timer = 250;
            }
        }
        func_L01_005AF6A8(moby, moby->yaw);
        func_L01_004B8AD8(moby, vars->f5C0);
        func_L01_004B9420(moby, 1.0f);
        if (timer_tick_short(&vars->timer)) {
            func_00474368(moby, 0x21, -1);
        } else {
            vu0_q pos = moby->f10;
            Flag ok;

            ok.f = 0;
            if (dist2_xy(vars->f310, pos) < 64.0f || angle_distance(moby->yaw, heading(pos, vars->f310)) > 1.0471976f) ok.f = 1;
            if (ok.f) func_00474368(moby, 0x20, -1);
        }
        break;
    case 32: {
        vu0_q pos;
        vu0_q dest;

        if (first_frame(moby)) func_00481900(moby, 13, 0, 0, 0, 0.0f, 0);
        pos = vars->f310;
        dest = pos;
        dest = vu0_add_xyz(dest, resize_xy(vu0_sub_xyz(moby->f10, pos), 15.0f));
        func_L00_00621580__pal(moby, dest, 0.20000002f, heading_of(pos, moby->f10));
        func_L01_004B8AD8(moby, vars->f5C0);
        func_L01_004B9420(moby, 1.0f);
        if (timer_tick_short(&vars->timer)) {
            func_00474368(moby, 0x21, -1);
        } else {
            Flag ok;

            ok.f = 0;
            pos = moby->f10;
            if (dist2_xy(vars->f310, pos) > 144.0f && angle_distance(moby->yaw, heading(pos, vars->f310)) < 0.5235988f) ok.f = 1;
            if (ok.f) {
                func_00474368(moby, 0x1F, -1);
            } else if (dist2_xy(vars->f310, moby->f10) < 36.0f) {
                func_00474368(moby, 0x22, -1);
            }
        }
        break;
    }
    case 33:
        if (first_frame(moby)) func_00481900(moby, 14, 0, 0, 0, 0.0f, 0);
        if (func_00483D08(moby) != 14) func_L01_004B8A78(moby);
        break;
    case 34:
        if (first_frame(moby)) func_00481900(moby, 15, 0, 0, 0, 0.0f, 0);
        if (func_L01_005B3880(moby) == 15) {
            f32 frame = func_0046C940(moby);

            if (frame >= 16.0f && frame <= 20.0f) func_L01_004B9D88(moby);
        }
        func_L01_005AF6A8(moby, moby->yaw);
        if (func_00483D08(moby) != 15) func_L01_004B8A78(moby);
        break;
    case 35:
        if (first_check(moby)) vars->f5E4 = 0;
        if (!func_00483D30(moby)) func_00474368(moby, 0x12, 6);
        func_00481888(moby);
        break;
    case 36:
        if (first_frame(moby)) func_L01_004B8618(moby, 0);
        break;
    }
    func_L01_004B84A0(moby, 1);
    func_L01_004B8520(moby);
}
