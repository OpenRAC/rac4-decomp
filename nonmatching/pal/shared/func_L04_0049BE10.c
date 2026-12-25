/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 -G16 */
/* PAL near miss. SIZE ours 8912 / disc 8928.
 * Check: python3 tools/check_func.py --version pal func_L04_0049BE10 nonmatching/pal/shared/func_L04_0049BE10.c --diff */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef union {
    vu0_q q;
    vu0_f4 f;
} Quad;

typedef struct Moby Moby;
typedef struct Player Player;

typedef struct {
    s64 x0;
    u8 pad8[0x10 - 8];
    void *x10;
    u8 pad14[0x45 - 0x14];
    u8 x45;
    u8 x46;
} MobyClass;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[4];
    MobyClass *mclass;
    u8 pad28[0x67 - 0x28];
    u8 x67;
    u8 pad68[0x98 - 0x68];
    void *x98;
    u8 pad9C[0xAC - 0x9C];
    struct Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 xBC;
    u8 padBE[2];
    vu0_q rows[3];
    f32 rot[4];
};

typedef struct {
    u8 pad0[0x100];
    f32 x100, x104, x108, x10C;
    u8 pad110[0x1A0 - 0x110];
    s32 x1A0;
} Pad;

typedef struct {
    s32 x0;
    u8 *x4;
    u8 pad8[0x14 - 8];
    s32 x14;
} Seat;

struct Player {
    u8 pad0[0x3BA];
    s16 x3BA;
    u8 pad3BC[0x17A0 - 0x3BC];
    f32 x17A0;
    u8 pad17A4[0x266D - 0x17A4];
    u8 x266D;
    u8 pad266E[0x2EF0 - 0x266E];
    Moby *x2EF0;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    Pad *x2F00;
    f32 x2F04, x2F08, x2F0C;
    s32 x2F10;
    u8 pad2F14[0x2F28 - 0x2F14];
    Seat *x2F28;
};

typedef struct {
    u8 pad0[0x1B0];
    vu0_q m1B0[4];
    vu0_q x1F0;
    vu0_q x200;
    u8 pad210[0x250 - 0x210];
    vu0_q x250;
    u8 pad260[8];
    f32 x268;
    u8 pad26C[0x2B8 - 0x26C];
    Player *x2B8;
    Player *x2BC;
    u8 pad2C0[0x2D8 - 0x2C0];
    s32 x2D8;
    u8 pad2DC[4];
    u8 x2E0;
    u8 pad2E1;
    s16 x2E2;
    u8 pad2E4[0x2F0 - 0x2E4];
    f32 x2F0;
    u8 pad2F4[0x338 - 0x2F4];
    f32 x338;
} Body;

typedef struct Vars {
    u8 pad0[0x2D0];
    Body *body;
    u8 pad2D4[3];
    u8 x2D7;
    f32 x2D8;
    f32 x2DC;
    f32 x2E0;
    f32 x2E4;
    u8 pad2E8[0x308 - 0x2E8];
    s16 x308;
    u8 pad30A[0x312 - 0x30A];
    u8 x312;
    u8 x313;
    u16 x314;
    u8 pad316;
    u8 x317;
    u8 pad318[2];
    s16 x31A;
    s16 x31C;
    s16 x31E;
    f32 x320;
    u8 pad324[0x330 - 0x324];
    s16 x330;
    u8 pad332[0x337 - 0x332];
    u8 x337;
    u8 pad338[0x354 - 0x338];
    s32 x354[7];
    vu0_q x370;
    f32 x380[4];
    vu0_q leg[4];
    vu0_q x3D0;
    u8 pad3E0[0x726 - 0x3E0];
    u8 x726;
} Vars;

typedef struct {
    f32 x0;
    s32 x4;
} Health;

typedef struct {
    u8 pad0[0x14];
    f32 x14, x18;
} Speeds;

extern u8 *D_0021E078;
extern s32 D_0021E714;
extern s32 D_0021E718;
extern s32 D_0021DE98;
extern u8 D_0021DEBE;
extern Moby *D_00222814[1];
extern u8 D_00171DB8[];
extern s32 D_00171EF8[][10];
extern f32 D_002234D0[4];
extern Speeds D_003A4830;
extern Moby *D_00244400[];
extern vu0_q D_0023EF60[];
extern s32 D_00247920[];
extern s16 D_0024794C[];
extern u16 D_001F2BB4[];

extern vu0_q D_003A4680[4];
vu0_q *D_00221B18 = D_003A4680;
f32 D_00221B30[4] = {-0.5f, 0.0f, 0.54f, 1.0f};
vu0_q *D_00221B40 = (vu0_q *)D_00221B30;
f32 D_00221B70[4] = {0.8f, 0.0f, 0.75f, 1.0f};
vu0_q *D_00221B80 = (vu0_q *)D_00221B70;
f32 D_00221B90[4] = {-1.0f, 0.0f, 0.75f, 1.0f};
vu0_q *D_00221BA0 = (vu0_q *)D_00221B90;

extern void func_L01_006B8778(Moby *);
extern void func_L01_006B8838(Moby *);
extern void func_00453D80(u8 *);
extern void func_L04_0049BDD0(Moby *);
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern f32 func_00454410(f32, f32);
extern f32 func_004761C8(f32 *position, f32 *velocity, f32 target, f32 acceleration, f32 damping, f32 limit);
extern f32 func_00475FB0(f32 first, f32 last, f32 fraction);
extern f32 func_004743C8(f32);
extern f32 func_00476080(f32 *, f32, f32);
extern f32 func_00476678(f32 *position, f32 *velocity, s32 mode, f32 target, f32 acceleration, f32 damping, f32 limit);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern vu0_q func_004FF098(vu0_q, f32);
extern vu0_q func_004FF0F0(vu0_q, f32);
extern s32 func_L00_00698B90(vu0_q, f32);
extern s32 func_L00_00698C48(vu0_q, f32);
extern s32 func_L00_005A81B0(vu0_q *, s32, Moby *, vu0_q *, f32);
extern s32 func_00478000(Moby *);
extern void func_00474E58(Moby *, Moby *, s32, f32, vu0_q, vu0_q);
extern s32 func_L01_00595A80(Moby *);
extern Health *func_00476F70(Moby *);
extern void func_L00_005EAF80(Moby *, Moby *, s32, vu0_q, f32);
extern vu0_q func_0047B378(Moby *, vu0_q, vu0_q *);
extern void func_004E2EF0(s32, s32, void *);
extern s32 func_00511D80(Moby *);
extern f32 func_00472EB8(f32, f32);
extern void func_L00_005CABB0(s32, s32, s32, s32);
extern s32 func_L04_0049B048(Moby *, vu0_q *, vu0_q *, vu0_q *, s32 *, s32, f32, f32);
extern void func_L04_0049A638(Vars *);
extern void func_L01_0058BD08(Moby *, s32, vu0_q *);
extern void func_L04_00666330(Body *, f32);

#define DT 0.020000001f
#define DT2 0.00040000002f
#define RATE 1.44f

static inline f32 min_f(f32 a, f32 b)
{
    return a > b ? b : a;
}

static inline f32 max_f(f32 a, f32 b)
{
    return a < b ? b : a;
}

/* A speed in units per second as a step for one frame. */
static inline f32 per_frame(f32 speed)
{
    return speed * DT;
}

/* How far value is on the way from first to last. */
static inline f32 portion(f32 value, f32 first, f32 last)
{
    return (value - first) / (last - first);
}

static inline f32 ratio(f32 value, f32 whole)
{
    return value / whole;
}

static inline void ease(f32 *value, f32 target, f32 rate)
{
    func_00476080(value, target, rate * RATE);
}

static inline s32 held(Pad *pad, s32 mask)
{
    return pad->x1A0 & mask;
}

static inline void push_to(Body *body, Vars *vars, f32 target, f32 acceleration, f32 damping, f32 limit)
{
    func_004761C8(&body->x2F0, &vars->x2E0, target, acceleration * RATE, damping * RATE, limit * DT2);
}

static inline vu0_q dot3(vu0_q a, vu0_q b)
{
    s32 acc;

    return vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
}

static inline f32 dot(vu0_q a, vu0_q b)
{
    Quad r;

    r.q = dot3(a, b);
    return vu0_read_x(r.q);
}

static inline f32 length(vu0_q v)
{
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt_into(dot3(v, v), saved, v));
}

static inline vu0_q unit_of(vu0_q v)
{
    vu0_normalize(&v);
    return v;
}

static inline void accelerate(Body *body, Vars *vars, f32 target, f32 acceleration, f32 damping, f32 limit)
{
    push_to(body, vars, target * DT, acceleration, damping, limit);
}

static inline void row_matrix(vu0_q *m, vu0_q *rows)
{
    m[0] = rows[0];
    m[1] = rows[1];
    m[2] = rows[2];
    m[3] = vu0_unit_r();
    vu0_transpose(m, m);
}
static inline u8 still(vu0_q *v, f32 limit, f32 low)
{
    s32 inside = 0;

    if (func_L00_00698B90(*v, limit)) {
        inside = func_L00_00698C48(*v, low) != 0;
    }
    return inside;
}

static inline vu0_q scaled_up(f32 k)
{
    Quad up;

    up.q = vu0_rotated_axis();
    return vu0_scale_xyz(up.q, vu0_float_x(k));
}

/* More damage than the health that is left. */
static inline f32 fatal(f32 extra, Health *health)
{
    return health->x4 + extra;
}

/* The state bits, and the frames of the running turn, by address. */
static inline u16 *flags(Vars *vars)
{
    return &vars->x314;
}

static inline s16 *turning(Vars *vars)
{
    return &vars->x31C;
}

/* How far the legs lift for a turn. */
static inline f32 leaning(f32 turn)
{
    return turn * -0.3f;
}

/* Updates the walker for one frame: reads the driver's stick and buttons, turns and moves it, hurts what it runs into,
   places its four legs and settles its body on them. */
void func_L04_0049BE10(Moby *self)
{
    Vars *vars = self->vars;
    Body *body = vars->body;
    Player *driver = body->x2B8;
    Quad c;
    f32 stick[4];
    f32 *turn = NULL;
    f32 yaw = self->rot[2];
    s32 landed = 0;
    s32 back = 0;
    s32 show = 1;
    f32 throttle, mag, top, speed, k, g;
    f32 push, brake, slope, half, rate, value, reach, kick, fade, share;
    f32 step, grip;
    f32 rest = 0.0f;
    s32 buttons;
    s32 i;
    vu0_q v;

    if ((self->x67 == 11 || self->x67 == 9) && (*flags(vars) & 8)) {
        return;
    }
    func_L01_006B8778(self);
    if (driver && !driver->x266D && driver->x2F28 && !(driver->x2F28->x14 & 4)) {
        driver = NULL;
    }
    if (driver && driver->x3BA) {
        driver = NULL;
    }
    if (D_0021E078 && !((s8 *)D_0021E078)[9]) {
        show = 0;
    }

    if (show) {
        for (i = 0; i < 7; i++) {
            if (vars->x354[i] != -1) {
                Moby *m = &D_00222814[0][vars->x354[i]];

                m->x98 = m->mclass->x10;
            }
        }
    }
    throttle = 0.0f;
    buttons = 0;
    if (driver) {
        Pad *pad = driver->x2F00;
        s32 seat = driver->x2F10;
        s32 mode = D_00171DB8[seat + 0xA8];
        f32 x;

        turn = &driver->x17A0;
        buttons = pad->x1A0;
        if (mode == 0) {
            throttle = pad->x104;
            x = pad->x108;
        } else {
            buttons &= ~0xC0;
            throttle = pad->x10C;
            x = pad->x100;
        }
        *(vu0_q *)stick = 0;
        stick[0] = x;
        if (mode != 0) {
            if (driver->x266D) {
                stick[0] = D_00171EF8[mode][seat] ? -x : x;
            } else if (driver->x2F28 && driver->x2F28->x4) {
                if (*(s32 *)(driver->x2F28->x4 + mode * 4 + 0x64)) {
                    x = -x;
                }
                stick[0] = x;
            }
        }
        stick[1] = -pad->x104;
        mag = max_f(fabs_asm(stick[0]), fabs_asm(stick[1]));
        if (D_0021E714 == 1) {
            if (vars->x726) {
                if (held(pad, 1) && held(pad, 0x40)) {
                    vars->x726 = vars->x726 - 1 > 0 ? vars->x726 - 1 : 1;
                } else {
                    func_00453D80(&vars->x726);
                }
            } else if (held(pad, 1) && held(pad, 0x40)) {
                func_L04_0049BDD0(self);
            }
            if (vars->x726) {
                throttle = 0.0f;
                buttons = 0;
            }
        }
    } else {
        *(vu0_q *)stick = 0;
        mag = throttle;
        vars->x726 = 0;
    }
    for (i = 0; i < 4; i++) {
        qzero(&vars->leg[i]);
    }
    top = 20.0f;
    if (driver) {
        yaw = *turn;
        step = stick[0] * mag * -4000.0f;
        if (body->x2E0) {
            step *= 0.15f;
        }
        *turn = func_00454328(self->rot[2], per_frame(step * 0.017453292f));
        if (!body->x2E0 && !(*flags(vars) & 8) && ((buttons & 0x40) || throttle < 0.0f)) {
            f32 acceleration = 0.015f;
            f32 damping = 0.25f;

            push = 1.0f;
            vars->x2D7++;
            if (!(buttons & 0x40)) {
                push = rest - throttle;
                top = push * top;
            }
            if (buttons & 4) {
                top *= 0.8f;
            }
            if (vars->x312) {
                acceleration = 0.12f;
                damping = 0.1f;
                top = 23.5f;
            }
            accelerate(body, vars, top, acceleration, damping, push * 20.0f);
        } else {
            if (vars->x2D7 >= 2) {
                vars->x2D7 -= 2;
            } else {
                vars->x2D7 = 0;
            }
        }
        if (((*(u8 *)flags(vars) ^ 1) & 1) && (buttons & 4) && fabs_asm(stick[0]) > 0.05f) {
            *flags(vars) |= 1;
            vars->x320 = self->rot[2];
            *turning(vars) = 0;
        }
        if (!body->x2E0) {
            if (!(*flags(vars) & 8) ? ((buttons & 0x80) || throttle > 0.0f) : body->x2F0 > 0.0f) {
                brake = 1.0f;
                if (!(*flags(vars) & 8) && !(buttons & 0x80) && throttle > 0.0f) {
                    brake = throttle;
                }
                if (body->x2F0 <= 0.0f) {
                    accelerate(body, vars, brake * -10.0f, brake * 0.027f, brake * 0.3f, brake * 60.0f);
                } else if (!(*flags(vars) & 8) && ((buttons & 0x40) || throttle < 0.0f)) {
                    accelerate(body, vars, func_00475FB0(1.0f, 0.6f, brake) * 20.0f, brake * 0.015f, brake * 0.25f, brake * 20.0f);
                } else {
                    accelerate(body, vars, 0.0f, brake * 0.1f, brake * 0.15f, brake * 20.0f);
                }
            }
        }
        if (!(buttons & 0xC0) && throttle == 0.0f) {
            accelerate(body, vars, 0.0f, 0.012f, 0.3f, 4.0f);
        }
        if (D_0021E714 == 1 && vars->x726) {
            accelerate(body, vars, 0.0f, 0.1f, 0.15f, 20.0f);
        }
    } else if (!body->x2E0) {
        accelerate(body, vars, 0.0f, 0.1f, 0.15f, 20.0f);
    }
    if (vars->x308 == 0 && fabs_asm(self->rot[1]) > 0.43633232f) {
        vars->x337++;
        vars->x337 = vars->x337 > 250 ? 250 : vars->x337;
    } else {
        if (vars->x337) {
            if (vars->x337 >= 3) {
                vars->x337 -= 2;
            } else {
                vars->x337 = 0;
            }
        }
    }
    if (vars->x337 >= 18) {
        slope = (fabs_asm(self->rot[1]) - 0.43633232f) * 10.0f;
        half = (slope + 1.0f) * 0.5f;
        if (slope > 0.01f) {
            if (self->rot[1] < 0.0f) {
                push_to(body, vars, func_00475FB0(body->x2F0, -0.20000002f, slope), half * 0.012f, half * 0.3f, slope * 4.0f);
            } else {
                push_to(body, vars, func_00475FB0(body->x2F0, 0.20000002f, slope), half * 0.012f, half * 0.3f, slope * 4.0f);
            }
        }
    }
    if (body->x2F0 < 0.0f) {
        back = 1;
        speed = -body->x2F0;
    } else {
        speed = body->x2F0;
    }
    if ((!back && body->x2F0 < 0.0018000002f) || (!driver && fabs_asm(body->x2F0) < 0.0030000003f)) {
        speed = 0.0f;
        body->x2F0 = speed;
    }
    g = min_f(speed / (top * DT), 1.0f);
    if (driver) {
        if (body->x2E0) {
            grip = 0.05f;
        } else {
            step = func_004743C8(fabs_asm(stick[0]));
            if (*flags(vars) & 1) {
                ++*turning(vars);
                grip = func_00475FB0(0.6f, 0.05f, step);
            } else if (vars->x31A < 17 && vars->x2DC < 0.007f) {
                grip = 0.045f;
            } else if (g > 0.5f) {
                grip = func_00475FB0(0.6f, 0.05f, step);
            } else {
                grip = 0.6f;
            }
        }
    } else {
        grip = 0.6f;
    }
    if (vars->x2D8 > grip) {
        ease(&vars->x2D8, grip, vars->x2DC * 5.0f);
    } else {
        ease(&vars->x2D8, grip, vars->x2DC);
    }
    k = 0.011520001f;
    if ((*flags(vars) & 1) && *turning(vars) >= 18 && (body->x2E2 >= 22 || g < 0.5f || vars->x2D8 >= 0.09f)) {
        step = func_00454410(self->rot[2], vars->x320);
        *flags(vars) &= 0xFFFE;
        if (*turning(vars) >= 9 && step > 0.43633232f) {
            *flags(vars) |= 2;
            vars->x31E = 25;
            do {
            } while (0);
        }
    }
    rate = func_00475FB0(0.08726647f, 0.03316126f, g);
    k *= min_f(1.0f - g + 1.0f, 1.9f);
    if (back) {
        rate *= 0.5f;
        k *= 0.5f;
        do {
        } while (0);
    }
    if (speed < 0.120000005f) {
        step = ratio(speed, 0.120000005f);
        if (vars->x313 & 0xF) {
            step = step * 0.6f + 0.4f;
        } else {
            step = step * 0.6f + 0.4f;
        }
        rate *= step;
    }
    if (*flags(vars) & 1) {
        rate *= 1.15f;
        k *= 1.15f;
    }
    func_00476080(&vars->x2E4, max_f(rate, 0.00034906587f), 0.0069813174f);
    if (driver) {
        if (body->x2E0) {
            if (yaw == *turn) {
                body->x268 -= body->x268 * 0.020000001f;
                if (fabs_asm(body->x268) < 0.001186824f) {
                    body->x268 = 0.0f;
                    do {
                    } while (0);
                }
                self->rot[2] = func_00454328(self->rot[2], body->x268);
            } else {
                step = body->x268;
                func_00476678(&self->rot[2], &step, 0, *turn, k, 0.14400001f, vars->x2E4);
                if (step != 0.0f) {
                    body->x268 = step;
                }
            }
        } else {
            func_00476678(&self->rot[2], &body->x268, 0, *turn, k, 0.14400001f, vars->x2E4);
        }
    } else {
        body->x268 -= body->x268 * 0.020000001f;
        if (fabs_asm(body->x268) < 0.005235988f) {
            body->x268 = 0.0f;
        } else {
            self->rot[2] = func_00454328(self->rot[2], body->x268);
        }
    }
    row_matrix(body->m1B0, self->rows);
    if (!body->x2E0) {
        if (body->x268 > 0.0f) {
            step = leaning(-body->x268) * body->x2F0;
            v = scaled_up(step);
            vars->leg[0] = vu0_add_xyz(vars->leg[0], v);
            vars->leg[2] = vu0_add_xyz(vars->leg[2], v);
            v = vu0_scale_xyz(v, vu0_const_x(0x3ECCCCCD));
            vars->leg[1] = vu0_sub_xyz(vars->leg[1], v);
            vars->leg[3] = vu0_sub_xyz(vars->leg[3], v);
        } else {
            step = leaning(body->x268) * body->x2F0;
            v = scaled_up(step);
            vars->leg[1] = vu0_add_xyz(vars->leg[1], v);
            vars->leg[3] = vu0_add_xyz(vars->leg[3], v);
            v = vu0_scale_xyz(v, vu0_const_x(0x3ECCCCCD));
            vars->leg[0] = vu0_sub_xyz(vars->leg[0], v);
            vars->leg[2] = vu0_sub_xyz(vars->leg[2], v);
        }
        step = fabs_asm(body->x268 * body->x2F0) * 0.5f;
        v = scaled_up(step);
        body->x250 = vu0_add_xyz(body->x250, v);
    }
    step = 0.0f;
    if (body->x2E0) {
        value = func_00454208(vec_x(body->x250), vec_y(body->x250));
    } else {
        step = -self->rot[1];
        if (back) {
            value = func_00454328(self->rot[2], 3.1415927f);
        } else {
            value = self->rot[2];
        }
    }
    {
        v = func_004FF8C0(D_002234D0, speed, value, step);

        v = vu0_scale_xyz(v, vu0_load_x(vars->x2D8));
        body->x250 = vu0_add_xyz(body->x250, v);
    }
    if (body->x2E0) {
        value = 36.0f;
        if (vars->x312) {
            value = 9.0f;
        }
        body->x250 = vu0_sub_z(body->x250, vu0_float_x(value * DT2));
        body->x250 = func_004FF098(body->x250, speed);
    } else {
        body->x250 = vu0_sub_z(body->x250, vu0_const_x(0x3C2A64C4));
        body->x250 = vu0_max_z(body->x250, vu0_const_x(0xBFC7AE15));
        body->x250 = func_004FF0F0(body->x250, speed);
    }
    {
        vu0_q drop = vu0_scale_here(vars->x3D0, vu0_const_x(0x3DF5C290));

        vars->x370 = body->x250;
        vars->x3D0 = vu0_sub_xyz(vars->x3D0, drop);
    }
    value = 0.001f;
    if (still(&vars->x3D0, value, -0.001f)) {
        if (fabs_asm(vec_x(vars->x3D0)) < value) {
            vars->x3D0 = vu0_set_x(vars->x3D0, vu0_const_x(0));
        }
        if (fabs_asm(vec_y(vars->x3D0)) < value) {
            vars->x3D0 = vu0_set_y(vars->x3D0, vu0_const_x(0));
        }
        if (fabs_asm(vec_z(vars->x3D0)) < value) {
            vars->x3D0 = vu0_set_z(vars->x3D0, vu0_const_x(0));
            do {
            } while (0);
        }
    }
    do {
    value = length(body->x250);
    if (value > D_003A4830.x14) {
        vu0_q m[4];
        s32 damage = 0x820;
        vu0_q dir, point, shove;
        s32 hurt, n;

        if (D_0021E714 != 1 && D_0021DEBE) {
            damage = 0xC20;
        }
        value = portion(value, D_003A4830.x14, D_003A4830.x18);
        value = max_f(min_f(value, 1.0f), 0.0f);
        value = func_00475FB0(2.0f, 20.0f, value) * body->x338;
        dir = unit_of(body->x250);
        {
            vu0_q *rows = self->rows;
            f32 ahead = dot(dir, rows[0]);

            row_matrix(m, rows);
            point = vu0_turn_point(ahead > 0.0f ? *D_00221B80 : *D_00221BA0, rows, self->pos);
        }
        point = vu0_add_xyz(point, vu0_scale_xyz(body->x250, vu0_const_x(0x3F800000)));
        n = func_L00_005A81B0(&point, 0, self, 0, 1.8f);
        hurt = 0;
        for (i = 0; i < n; i++) {
            vu0_q delta = vu0_sub_xyz(D_00244400[i]->pos, self->pos);
            vu0_q unit = unit_of(delta);

            if (dot(dir, unit) < 0.5f) {
                continue;
            }
            {
                if (func_00478000(D_00244400[i])) {
                    if (dot(vu0_sub_xyz(D_00244400[i]->pos, self->pos), vu0_sub_xyz(D_00244400[i]->pos, self->pos)) < 4.0f) {
                        f32 pair[2];
                        f32 size = 0.2f;
                        s32 vf15;

                        vu0_sin_cos(self->rot[2], pair, vf15);
                        shove = vu0_set_xyz(shove, vu0_from_quad(vu0_pack(vu0_xy_floats(pair[1] * size, pair[0] * size), vu0_xy_zero())));
                        func_00474E58(D_00244400[i], self, 0x800, 1.0f, self->pos, shove);
                    }
                } else if (D_00244400[i]->xBC == 0x2073 || D_00244400[i]->xBC == 0x2639 || func_L01_00595A80(D_00244400[i])) {
                    Health *health = func_00476F70(D_00244400[i]);
                    f32 kill = health ? fatal(1.0f, health) : 9999.9f;

                    func_L00_005EAF80(D_00244400[i], self, 0x820, D_0023EF60[0], kill);
                } else if (D_00244400[i] && D_00244400[i]->mclass && D_00244400[i]->mclass->x46 == 0x16) {
                    vu0_q away = func_0047B378(self, delta, m);

                    if (vec_y(away) < 0.0f) {
                        away = vu0_set_xyz(away, vu0_pack(vu0_pair_const(0, 0xBF800000), vu0_pair_const(0, 0)));
                    } else {
                        away = vu0_set_xyz(away, vu0_pack(vu0_pair_const(0, 0x3F800000), vu0_pair_const(0, 0)));
                    }
                    away = vu0_turn_self(away, self->rows);
                    away = vu0_resize_at(&away, 0.20000002f);
                    away = vu0_set_z(away, vu0_const_x(0x3DA3D70B));
                    func_00474E58(D_00244400[i], self, 0x800, 9999.9f, D_0023EF60[0], away);
                    if (!hurt) {
                        func_004E2EF0(2, 0, self);
                        hurt = 1;
                    }
                } else if (!func_00511D80(D_00244400[i]) && D_00244400[i]->mclass && D_00244400[i]->mclass->x46 == 5 && (D_00244400[i]->mclass->x45 & 0x40)) {
                    vu0_q away = func_0047B378(self, delta, m);

                    if (vec_y(away) < 0.0f) {
                        away = vu0_set_xyz(away, vu0_pack(vu0_pair_const(0, 0xBF800000), vu0_pair_const(0, 0)));
                    } else {
                        away = vu0_set_xyz(away, vu0_pack(vu0_pair_const(0, 0x3F800000), vu0_pair_const(0, 0)));
                    }
                    away = vu0_turn_self(away, self->rows);
                    away = vu0_resize_at(&away, 0.16000001f);
                    away = vu0_set_z(away, vu0_const_x(0x3DA3D70B));
                    func_00474E58(D_00244400[i], self, damage, value, D_0023EF60[0], away);
                    if (!hurt) {
                        hurt = 1;
                        func_004E2EF0(2, 0, self);
                        if (D_0021E714 == 0 && D_0021E718 == 0 && D_0021DE98 == 13) {
                            Health *health = func_00476F70(D_00244400[i]);

                            if (health && health->x0 < value && vars->x330 == 0 && D_00247920[0] != 1 && D_0024794C[0] <= 0) {
                                if (D_001F2BB4[0] == 0 || health->x4 >= 4 || func_00472EB8(0.0f, 1.0f) < 0.25f) {
                                    func_L00_005CABB0(0x2871, 0x1EF, 3000, 2);
                                    vars->x330 = 250;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    } while (0);
    vars->x313 &= 0xF;
    {
        vu0_q ground;

        for (i = 0; i < 4; i++) {
            reach = 1.0f;
            if (i < 2) {
                reach = 0.8f;
            }
            vars->x313 |= func_L04_0049B048(self, &self->pos, &body->x250, &ground, &landed, i, fabs_asm(body->x2F0), reach) << (i + 4);
        }
    }
    func_L04_0049A638(vars);
    v = vars->x3D0;
    self->pos = vu0_add_xyz(self->pos, vu0_add_xyz(body->x250, v));
    if (body->x2E0) {
        if (!back) {
            Quad up;
            vu0_q v;

            up.q = vu0_rotated_axis();
            v = vu0_scale_xyz(up.q, vu0_const_x(0));
            vars->leg[1] = vu0_add_xyz(vars->leg[1], v);
            vars->leg[0] = vu0_add_xyz(vars->leg[0], v);
        }
        if (++body->x2E2 >= 18) {
            vars->x31A = 0;
        }
    } else {
        vars->x31A++;
        vars->x31A = vars->x31A > 1000 ? 1000 : vars->x31A;
        if (body->x2E2 >= 26) {
            vars->x2DC = 0.007f;
        }
        func_00476080(&vars->x2DC, 0.007f, 0.00012000001f);
        body->x2E2 = 0;
    }
    if ((body->x2BC || (D_0021E714 == 0 && D_0021E718 == 0 && body->x2B8)) && vars->x317 >= 43) {
        vu0_q m[4];

        kick = (50 - vars->x317) * 0.125f;
        func_L01_0058BD08(self, 12, m);
        {
            vu0_q ahead = m[0];
            vu0_q pos = m[3];
            vu0_q arm;

            ahead = vu0_scale_xyz(ahead, vu0_float_x(func_00475FB0(-0.024f, -0.012f, kick)));
            arm = vu0_sub_xyz(pos, *D_00221B40);
            c.q = vu0_cross_xyz(ahead, arm, ahead);
        }
        vars->x380[0] = func_00454328(vars->x380[0], c.f.x);
        vars->x380[1] = func_00454328(vars->x380[1], c.f.y);
        vars->x380[2] = func_00454328(vars->x380[2], c.f.z * func_00475FB0(-0.66f, -0.66f, kick));
        {
            vu0_q up = scaled_up(func_00475FB0(0.009000001f, 0.003f, kick));

            vars->x3D0 = vu0_sub_xyz(vars->x3D0, up);
        }
    }
    if (D_0021E714 == 1 && vars->x726 >= 18) {
        vu0_q up = scaled_up(func_00475FB0(0.024f, 0.048f, (vars->x726 - 17) * 0.5f));

        vars->x3D0 = vu0_sub_xyz(vars->x3D0, up);
    }
    fade = min_f(ratio(fabs_asm(body->x2F0), 0.40000004f), 1.0f);
    if (fade < 0.2f) {
        share = 0.0f;
    } else {
        share = portion(fade, 0.2f, 1.0f);
    }
    for (i = 0; i < 4; i++) {
        c.q = vu0_cross_xyz(*(vars->leg + i), vu0_sub_xyz(D_00221B18[i], *D_00221B40), *(vars->leg + i));
        c.f.z *= share;
        vars->x380[0] = func_00454328(vars->x380[0], c.f.x);
        vars->x380[1] = func_00454328(vars->x380[1], c.f.y);
        vars->x380[2] = func_00454328(vars->x380[2], c.f.z);
    }
    vars->x380[0] -= vars->x380[0] * 0.26917645f;
    if (fabs_asm(vars->x380[0]) < 0.0005235988f) {
        vars->x380[0] = 0.0f;
    }
    vars->x380[1] -= vars->x380[1] * 0.26917645f;
    if (fabs_asm(vars->x380[1]) < 0.0005235988f) {
        vars->x380[1] = 0.0f;
    }
    vars->x380[2] -= vars->x380[2] * 0.123948276f;
    if (fabs_asm(vars->x380[2]) < 0.0005235988f) {
        vars->x380[2] = 0.0f;
    }
    self->rot[0] = func_00454328(self->rot[0], vars->x380[0]);
    self->rot[1] = func_00454328(self->rot[1], vars->x380[1]);
    self->rot[2] = func_00454328(self->rot[2], vars->x380[2]);
    if (fabs_asm(self->rot[0]) > 0.87266463f) {
        if (self->rot[0] < -0.87266463f) {
            self->rot[0] = -0.87266463f;
            vars->x380[0] = max_f(vars->x380[0], 0.0f);
        } else if (self->rot[0] > 0.87266463f) {
            self->rot[0] = 0.87266463f;
            vars->x380[0] = min_f(vars->x380[0], 0.0f);
        }
    }
    if (fabs_asm(self->rot[1]) > 0.87266463f) {
        if (self->rot[1] < -0.87266463f) {
            self->rot[1] = -0.87266463f;
            vars->x380[1] = max_f(vars->x380[1], 0.0f);
        } else if (self->rot[1] > 0.87266463f) {
            self->rot[1] = 0.87266463f;
            vars->x380[1] = min_f(vars->x380[1], 0.0f);
        }
    }
    if (driver) {
        driver->x2EF0->pos = self->pos;
        *(vu0_q *)driver->x2EF0->rot = *(vu0_q *)self->rot;
    }
    if (body->x2BC) {
        body->x2BC->x2EF0->pos = self->pos;
        *(vu0_q *)body->x2BC->x2EF0->rot = *(vu0_q *)self->rot;
    }
    func_L04_00666330(body, 50.0f);
    if (body->x2D8 & 4) {
        if (driver && driver->x266D) {
            driver->x2F04 = ((f32 *)&self->pos)[0];
            driver->x2F08 = ((f32 *)&self->pos)[1];
            driver->x2F0C = ((f32 *)&self->pos)[2];
        }
        if (body->x2BC && body->x2BC->x266D) {
            body->x2BC->x2F04 = ((f32 *)&self->pos)[0];
            body->x2BC->x2F08 = ((f32 *)&self->pos)[1];
            body->x2BC->x2F0C = ((f32 *)&self->pos)[2];
        }
        body->x1F0 = self->pos;
        body->x200 = *(vu0_q *)self->rot;
    }

    if (show) {
        for (i = 0; i < 7; i++) {
            if (vars->x354[i] != -1) {
                D_00222814[0][vars->x354[i]].x98 = 0;
            }
        }
    }
    func_L01_006B8838(self);
}
