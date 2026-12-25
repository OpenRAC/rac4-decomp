/* cflags: @divpad -G16 -ffast-math -mvu0-use-vf0-vf5 */
/* PAL near miss. SIZE ours 2588 / disc 2576.
 * Check: python3 tools/check_func.py --version pal func_L04_0049A638 nonmatching/pal/shared/func_L04_0049A638.c --diff */
#include "common.h"
#include "vu0.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x67 - 0x20];
    u8 state;
    u8 pad68[0xBC - 0x68];
    s16 classId;
    u8 padBE[2];
    Vec basis[3];
} Moby;

typedef struct {
    u8 pad0[0x1B0];
    vu0_q m[4];
    u8 pad1F0[0x2B0 - 0x1F0];
    Moby *moby;
    u8 pad2B4[4];
    void *riders[2];
    u8 pad2C0[0x2D8 - 0x2C0];
    s32 flags;
    u8 pad2DC[4];
    u8 airborne;
    u8 pad2E1;
    s16 airTime;
    u8 pad2E4[4];
    f32 f2E8;
} Vehicle;

typedef struct {
    u8 pad0[0x2D0];
    Vehicle *vehicle;
    u8 pad2D4[2];
    u8 f2D6;
    u8 pad2D7[0x2E0 - 0x2D7];
    f32 steer[4];
    u8 pad2F0[0x308 - 0x2F0];
    s16 f308;
    u8 pad30A[2];
    f32 sag;
    u8 lowered;
    u8 pad311;
    u8 landed;
    u8 contacts;
    u16 f314;
    u8 pad316[4];
    s16 f31A;
    u8 pad31C[0x336 - 0x31C];
    u8 count;
    u8 f337;
    u8 pad338[0x390 - 0x338];
    vu0_q push[4];
    vu0_q lift;
    vu0_q up;
    f32 height[4];
    u8 pad400[0x720 - 0x400];
    f32 water;
    u8 inWater;
} Wheels;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[4];
    vu0_q pos;
} Hit;

extern vu0_q D_L04_003A4680[4];
extern vu0_q D_L04_003A46C0[4];
extern vu0_q D_L04_003A4700[4];
vu0_q *D_L04_00221B18[3] = {D_L04_003A4680, D_L04_003A46C0, D_L04_003A4700};
f32 D_L04_00221B48[4] = {-0.5f, -0.5f, -0.5f, -0.5f};
f32 D_L04_00221B58[4] = {0.54f, 0.54f, 0.23f, 0.23f};
extern f32 D_L04_002237C0[];
extern s32 D_00223220[2];
extern Hit D_00239840;
extern vu0_q D_00239860[];
extern vu0_q D_00239880[];

extern s32 func_004416B0(vu0_q *, vu0_q *, s32, Moby *, s32);
extern s32 func_00445AB0(void);
extern f32 func_00475FB0(f32, f32, f32);
extern f32 func_00476080(f32 *, f32, f32);
extern vu0_q func_004FF558(void *, vu0_q, vu0_q, s32, f32, f32, s32);
extern void func_00519010(void *);
extern void func_0053E0A0(Vehicle *, u32, u16, s32);
extern f32 func_L00_00699630(void *, vu0_q, vu0_q, s32);

static __inline__ vu0_q up_axis(void) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    return up[0];
}

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vec_x(vu0_sqrt(vu0_dot_xyz(v, v), saved));
}

static __inline__ f32 dot_of(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_dot_xyz(a, b);
    return vec_x(saved[0]);
}

static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

static __inline__ vu0_q scaled_at(const vu0_q *v, vu0_q scale) {
    return vu0_scale_xyz(*v, scale);
}

static __inline__ vu0_q side_of(const Vec *m) {
    return m[1].q;
}

static __inline__ vu0_q up_of(const Vec *m) {
    return m[2].q;
}

static __inline__ f32 side_z(const Vec *m) {
    return m[1].f[2];
}

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ void add_to(vu0_q *sum, vu0_q v) {
    *sum = vu0_add_xyz(*sum, v);
}

static __inline__ u8 below(f32 a, f32 b) {
    if (a < b)
        return 1;
    return 0;
}

/* Sets the four wheels of a vehicle on the ground: height, push and tilt of each, and how far the body sags. */
void func_L04_0049A638(Wheels *w) {
    Vehicle *vehicle = w->vehicle;
    Moby *moby = vehicle->moby;
    s32 landed = w->landed;
    s32 driven = (vehicle->flags >> 2) & 1;
    vu0_q up = up_axis();
    vu0_q step = vu0_scale_xyz(up, vu0_lit_x(-0.003f));
    vu0_q start, end, normal, flat, v;
    s16 skipped;
    f32 sum = 0.0f;
    s32 i;

    w->up = func_004FF558(D_00223220, up, up_of(moby->basis), 1, 0.5f, 0.0f, 0);
    if (w->lowered) {
        moby->pos = vu0_add_z(moby->pos, vu0_word_x(*(s32 *)&w->sag));
        w->lowered = 0;
    }
    w->landed = 0;
    w->contacts &= 0xF0;
    vehicle->airborne = 1;
    w->count = 0;
    w->inWater = 0;
    if (driven)
        vehicle->flags |= 0x800;
    skipped = 0;
    for (i = 0; i < 4; i++) {
        f32 margin = 0.12f, none = 0.0f, one = 1.0f;
        vu0_q back, ahead;
v = D_L04_00221B18[0][i];
v = vu0_set_z(v, vu0_word_x(*(s32 *)&D_L04_00221B58[i]));
do {
end = vu0_turn_point(v, (vu0_q *)moby->basis, moby->pos);
} while (0);
do {
start = end;
start = vu0_sub_xyz(start, vu0_scale_xyz(w->up, vu0_word_x(*(s32 *)&D_L04_002237C0[i])));
} while (0);
end = vu0_add_xyz(end, vu0_scale_xyz(w->up, vu0_lit_x(1.0f)));
if (func_004416B0(&start, &end, 0xC26, moby, 0)) {
            s32 material, classId;
            s32 front;
            f32 f, height, ratio, force;
            vu0_q lean;

            w->count++;
            w->contacts |= 1 << i;
            material = func_00445AB0();
            classId = -1;
            if (D_00239840.moby != NULL) {
                classId = D_00239840.moby->classId;
                if (driven && classId != 0x1981 && classId != 0x261F && classId != 0x20E8 && classId != 0x20E9 &&
                    classId != 0x2075 && classId != 0x2554)
                    vehicle->flags &= 0xFFFFF7FF;
            }
            if (material == 0xE) {
                w->inWater |= 1 << i;
                w->water = ((Vec *)D_00239860)->f[2] + margin;
            }
            if ((moby->state == 9 || vehicle->f2E8 > none) && (material == 0xD || material == 3 || material == 0xB) &&
                (D_00239840.moby == NULL || classId != 0x10C4)) {
                skipped++;
                w->count--;
                continue;
            }
            v = D_00239880[0];
            normal = unit_of(v);
            if (vec_z(normal) < 0.7f)
                continue;
            vehicle->airborne = 0;
            v = vu0_sub_xyz(D_00239860[0], end);
            f = length_of(v) - one;
            if (f < none) {
do {
                moby->pos = vu0_sub_z(moby->pos, vu0_float_x(f));
} while (0);
                f = 0.0f;
            }
do {
            height = D_L04_00221B58[i] - f;
} while (0);
            lean = turned(normal, vehicle->m);
            if (vec_z(normal) > none)
                lean = vu0_scale_y(lean, vu0_float_x(one - vec_z(normal) * vec_z(normal) * 0.6f));
do {
front = i < 2;
            force = D_L04_002237C0[i] - f;
            ratio = force / D_L04_002237C0[i];
} while (0);
            force *= 0.0175f;
            if (w->landed && !front && w->f31A >= 0x26)
                force *= 0.5f;
            add_to(&w->push[i], v = vu0_scale_xyz(lean, vu0_float_x(force)));
do {
            force *= ratio * 0.2f * ratio;
} while (0);
            add_to(&w->lift, v = vu0_scale_xyz(up_axis(), vu0_float_x(force)));
            w->height[i] = height;
            if (!front) {
                flat = side_of(moby->basis);
                flat = vu0_set_z(flat, vu0_lit_x(0.0f));
                vu0_normalize(&flat);
                f = dot_of(side_of(moby->basis), normal);
                v = vu0_sub_xyz(side_of(moby->basis), vu0_scale_xyz(normal, vu0_float_x(f)));
                vu0_normalize(&v);
                force = one - ratio;
                f = func_L00_00699630(D_00223220, v, side_of(moby->basis), 1);
                force *= force;
                force = one - force;
                if (below(vu0_lane_z(v), side_z(moby->basis)))
                    f = -f;
                f = func_00475FB0(f, f * 0.75f, force);
                f = f > 0.34906584f ? 0.34906584f : f;
                f = f < -0.34906584f ? -0.34906584f : f;
                func_00476080(&w->steer[i], f, 0.041887905f);
            }
        } else {
            if (!landed || vehicle->airTime >= 9)
                add_to(&w->push[i], step);
            func_00476080(&w->height[i], D_L04_00221B48[i], 0.080000006f);
            if (i >= 2 && vehicle->airTime >= 0xD)
                func_00476080(&w->steer[i], 0.0f, 0.03141593f);
        }
        sum += (D_L04_002237C0[i] - w->height[i]) / D_L04_002237C0[i];
    }
    if (skipped >= 2 && w->count == 0) {
        w->f314 |= 8;
        if (moby->state != 9 && moby->state != 10) {
            if (vehicle->riders[0] != NULL)
                func_00519010(vehicle->riders[0]);
            if (vehicle->riders[1] != NULL)
                func_00519010(vehicle->riders[1]);
            if (driven)
                func_0053E0A0(vehicle, 0xFFFFFFFF, 0xD, -1);
        } else {
            w->f2D6 = 0x96;
        }
    }
    if (driven && w->count < 3 && w->f337)
        vehicle->flags &= 0xFFFFF7FF;
    if (landed && vehicle->airborne && vehicle->airTime < 0x25)
        w->landed = 1;
    if (w->f308 == 0) {
        w->lowered = 1;
        func_00476080(&w->sag, (1.0f - sum * 0.25f) * -0.4f, 0.040000003f);
        moby->pos = vu0_sub_z(moby->pos, vu0_word_x(*(s32 *)&w->sag));
    }
}
