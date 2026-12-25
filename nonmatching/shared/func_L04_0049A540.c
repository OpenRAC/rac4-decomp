/* Not matching yet: BYTES 2201/8792 (710 words differ) (tools/try_func.py func_L04_0049A540 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} Vec4 __attribute__((aligned(16)));

typedef struct {
    u8 pad00[0x14];
    s32 buttons;
} Type1;

typedef struct {
    u8 pad00[4];
    u8 *f04;
    u8 pad08[0xC];
    s32 f14;
} Type2;

typedef struct {
    u8 pad000[0x100];
    f32 f100;
    f32 f104;
    f32 f108;
    f32 f10C;
    u8 pad110[0x90];
    s32 f1A0;
} Type3;

typedef struct Type6 Type6;

typedef struct {
    u8 pad0000[0x3BA];
    s16 f3BA;
    u8 pad03BC[0x17A0 - 0x3BC];
    f32 f17A0;
    u8 pad17A4[0x266D - 0x17A4];
    u8 f266D;
    u8 pad266E[0x2EF0 - 0x266E];
    Type6 *f2EF0;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    Type3 *f2F00;
    f32 f2F04;
    f32 f2F08;
    f32 f2F0C;
    s32 f2F10;
    u8 pad2F14[0x2F28 - 0x2F14];
    Type2 *f2F28;
} Type4;

typedef struct {
    u8 pad000[0x1B0];
    vu0_q f1B0[4];
    vu0_q f1F0;
    vu0_q f200;
    u8 pad210[0x40];
    vu0_q f250;
    u8 pad260[8];
    f32 f268;
    u8 pad26C[0x2B8 - 0x26C];
    Type4 *f2B8;
    Type4 *f2BC;
    u8 pad2C0[0x2D8 - 0x2C0];
    s32 f2D8;
    u8 pad2DC[4];
    u8 f2E0;
    u8 pad2E1;
    s16 f2E2;
    u8 pad2E4[0x2F0 - 0x2E4];
    f32 f2F0;
    u8 pad2F4[0x338 - 0x2F4];
    f32 f338;
} Type5;

typedef struct {
    u8 pad000[0x2D0];
    Type5 *f2D0;
    u8 pad2D4[3];
    u8 f2D7;
    f32 f2D8;
    f32 f2DC;
    f32 f2E0;
    f32 f2E4;
    u8 pad2E8[0x308 - 0x2E8];
    s16 f308;
    u8 pad30A[0x312 - 0x30A];
    u8 f312;
    u8 f313;
    u16 f314;
    u8 pad316;
    u8 f317;
    u8 pad318[2];
    s16 f31A;
    s16 f31C;
    s16 f31E;
    f32 f320;
    u8 pad324[0x330 - 0x324];
    s16 f330;
    u8 pad332[0x337 - 0x332];
    u8 f337;
    u8 pad338[0x354 - 0x338];
    s32 f354[7];
    vu0_q f370;
    f32 f380;
    f32 f384;
    f32 f388;
    f32 f38C;
    vu0_q f390[4];
    vu0_q f3D0;
    u8 pad3E0[0x726 - 0x3E0];
    u8 f726;
} Type7;

struct Type6 {
    u8 pad00[0x10];
    vu0_q f10;
    u8 pad20[4];
    u8 *f24;
    u8 pad28[0x67 - 0x28];
    u8 f67;
    u8 pad68[0x98 - 0x68];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Type7 *fAC;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
    u8 padBE[2];
    vu0_q fC0[3];
    f32 fF0;
    f32 fF4;
    f32 fF8;
    f32 fFC;
};

typedef struct {
    u8 pad00[0xA8];
    u8 fA8[0x98];
} Type8;

typedef struct {
    f32 f00;
    s32 f04;
} Type9;

typedef struct {
    u8 pad00[0x14];
    f32 f14;
    f32 f18;
} Type11;

extern Type8 D_00171D38;
extern s32 D_00171E78[][10];
extern s8 *D_0021DFF0;
extern u8 *D_00222714;
extern s32 D_0021E694;
extern s32 D_0021E698;
extern s32 D_0021DE10;
extern u8 D_0021DE30[8];
extern Type11 D_003A4830;
extern Type6 *D_00244300[];
extern vu0_q D_0023EE60[];
extern s32 D_00247820[];
extern s16 D_0024784C[];
extern u16 D_001F2B34[];
extern u8 D_002233D0[8];
vu0_q *D_00221A68 = 0;
vu0_q *D_00221A90 = 0;
vu0_q *D_00221AD0 = 0;
vu0_q *D_00221AF0 = 0;

extern s32 func_00453568(u8 *);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00453BF8(f32, f32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00473AE8(f32);
extern void func_00474580(void *, void *, s32, vu0_q, vu0_q, f32);
extern f32 func_004756D0(f32, f32, f32);
extern f32 func_004757A0(f32 *, f32, f32);
extern f32 func_004758E8(f32 *, f32 *, f32, f32, f32, f32);
extern f32 func_00475D98(f32 *, f32 *, s32, f32, f32, f32, f32);
extern Type9 *func_00476690(void *);
extern s32 func_004776D8(void *);
extern vu0_q func_0047AA40(void *, vu0_q, const vu0_q *);
extern s32 func_004E1F90(s32, s32, void *);
extern vu0_q func_004FE028(vu0_q, f32);
extern vu0_q func_004FE080(vu0_q, f32);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern s32 func_00510CA8(void *);
extern s32 func_L00_005A7230(vu0_q *, s32, void *, s32, f32);
extern void func_L00_005C98F0(s32, s32, s32, s32);
extern void func_L00_005E85D0(void *, void *, s32, vu0_q, f32);
extern s32 func_L00_00695490(vu0_q, f32);
extern s32 func_L00_006953D8(vu0_q, f32);
extern void func_L01_00587A28(void *, s32, vu0_q *);
extern s32 func_L01_005917A0(void *);
extern void func_L01_006B31B0(void *);
extern void func_L01_006B3270(void *);
extern void func_L04_00498D68(Type7 *);
extern s32 func_L04_00499778(void *, vu0_q *, vu0_q *, vu0_q *, f32, f32, s32 *, s32);
extern void func_L04_0049A500(void *);
extern void func_L04_00661558(void *, f32);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* Where value lies between low and high. */
static __inline__ f32 fraction(f32 low, f32 high, f32 value) {
    return (value - low) / (high - low);
}

static __inline__ f32 min_f(f32 a, f32 b) {
    return a < b ? a : b;
}

static __inline__ f32 max_f(f32 a, f32 b) {
    return a > b ? a : b;
}

static __inline__ f32 to_radians(f32 degrees) {
    return degrees * 0.017453292f;
}

/* A speed per second as a speed per frame. */
static __inline__ f32 per_frame(f32 speed) {
    return speed * 0.016666668f;
}

/* An acceleration per second as one per frame. */
static __inline__ f32 per_frame_squared(f32 acceleration) {
    return acceleration * 0.00027777779f;
}

/* Clears a vector. */
static __inline__ void clear(vu0_q *v) {
    qzero(v);
}

static __inline__ s32 held(Type3 *pad, s32 button) {
    return pad->f1A0 & button;
}

static __inline__ vu0_q set_x(vu0_q v, vu0_q x) {
    __asm__("vaddx.x %0, $vf0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q set_y(vu0_q v, vu0_q y) {
    __asm__("vaddx.y %0, $vf0, %1x" : "+j"(v) : "j"(y));
    return v;
}

static __inline__ vu0_q max_z(vu0_q v, vu0_q z) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(z));
    return v;
}

static __inline__ vu0_q set_xyz(vu0_q v, vu0_q xyz) {
    __asm__("vmove.xyz %0, %1" : "+j"(v) : "j"(xyz));
    return v;
}

/* The unit z axis, kept in saved. */
static __inline__ vu0_q z_axis(vu0_q *saved) {
    vu0_q v = vu0_rotated_axis();
    *saved = v;
    return v;
}

static __inline__ f32 dot(vu0_q *saved, vu0_q a, vu0_q b) {
    vu0_q sum = vu0_reduce_scheduled_xyz(vu0_mul(a, b), vu0_ones());
    *saved = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 length_squared(vu0_q *saved, vu0_q v) {
    vu0_q sum = vu0_reduce_scheduled_xyz(vu0_square(v), vu0_ones());
    *saved = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 length(vu0_q *saved, vu0_q v) {
    vu0_q sum = vu0_reduce_scheduled_xyz(vu0_square(v), vu0_ones());
    vu0_q root;
    __asm__("vsqrt Q, %0x" : : "j"(sum));
    saved[0] = sum;
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "m"(saved[0]));
    saved[1] = root;
    return vu0_read_x(root);
}

/* Scales *v to length one; a zero vector stays zero. */
static __inline__ void normalize(vu0_q *v, vu0_q *saved) {
    vu0_q sum = vu0_reduce_scheduled_xyz(vu0_square(*v), vu0_ones());
    if (vu0_begin_normalize(sum, &saved[0])) {
        *v = vu0_apply_unit_xyz(v);
    } else {
        vu0_q r;
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r));
        *v = r;
        saved[1] = r;
    }
}

/* v scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q resize(f32 size, vu0_q v, vu0_q *saved) {
    vu0_q sum, scale, from, r;
    s32 bits;
    scale = vu0_move_x(size);
    sum = vu0_reduce_scheduled_xyz(vu0_square(v), vu0_ones());
    from = vu0_copy(v);
    __asm__("vrsqrt Q, %1x, %2x\n\tqmfc2.ni %0, %2" : "=r"(bits) : "j"(scale), "j"(sum));
    *saved = sum;
    if (bits) {
        __asm__("vwaitq");
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(from));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r) : "0"(v));
    }
    return r;
}

static __inline__ vu0_q rotate(vu0_q v, vu0_q x, const vu0_q *m) {
    vu0_q r;
    s32 acc;
    __asm__("vmulax.xyzw ACC, %1, %2x" : "=r"(acc) : "j"(x), "j"(v));
    __asm__("vmadday.xyzw ACC, %1, %2y" : "=r"(acc) : "j"(m[1]), "j"(v), "0"(acc));
    __asm__("vmaddaz.xyzw ACC, %1, %2z" : "=r"(acc) : "j"(m[2]), "j"(v), "0"(acc));
    __asm__("vmaddw.xyzw %0, $vf0, %1w" : "=j"(r) : "j"(v), "r"(acc));
    return r;
}

static __inline__ vu0_q transform(const vu0_q *v, const vu0_q *m, const vu0_q *t) {
    vu0_q r, corner = *v;
    s32 acc;
    __asm__("vmulax.xyzw ACC, %1, %2x" : "=r"(acc) : "j"(m[0]), "j"(corner));
    __asm__("vmadday.xyzw ACC, %1, %2y" : "=r"(acc) : "j"(m[1]), "j"(corner), "0"(acc));
    __asm__("vmaddaz.xyzw ACC, %1, %2z" : "=r"(acc) : "j"(m[2]), "j"(corner), "0"(acc));
    __asm__("vmaddw.xyzw %0, %1, $vf0w" : "=j"(r) : "j"(*t), "r"(acc));
    return r;
}

/* The two results of the VU0 microprogram at 0xC60 for angle: its sine and cosine. */
static __inline__ void sine_cosine(f32 angle, f32 *x, f32 *y) {
    vu0_q pair;
    s32 busy;
    __asm__("qmtc2.ni %1, $vf15" : "=r"(busy) : "r"(angle) : "vf15");
    __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(pair) : "r"(busy) : "vf15");
    *x = vec_x(pair);
    *y = vec_x(__builtin_prot3w(pair));
}

/* Writes the inverse of a rotation as a 4x4 matrix. */
static __inline__ void transpose(vu0_q *dst, const vu0_q *src) {
    vu0_q a, b, c, d;
    vu0_q ab_low, ab_high, cd_low, cd_high;
    __asm__("qmfc2 %0, $vf0" : "=r"(d) : "m"(src[2]));
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = d;
    a = dst[0];
    b = dst[1];
    c = dst[2];
    ab_high = __builtin_pextuw(b, a);
    cd_high = __builtin_pextuw(d, c);
    ab_low = __builtin_pextlw(b, a);
    cd_low = __builtin_pextlw(d, c);
    dst[0] = pcpyld_asm(cd_low, ab_low);
    dst[1] = __builtin_pcpyud(ab_low, cd_low);
    dst[2] = pcpyld_asm(cd_high, ab_high);
    dst[3] = __builtin_pcpyud(ab_high, cd_high);
}

/* Takes share of *v off *v. */
static __inline__ void damp(vu0_q *v, vu0_q share) {
    vu0_q part = *v;
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(part) : "j"(share));
    *v = vu0_sub_xyz(*v, part);
}

/* True when every component of *v is within limit of zero. */
static __inline__ s32 above(const vu0_q *v, f32 limit) {
    return func_L00_00695490(*v, limit) != 0;
}

static __inline__ s32 near_zero(const vu0_q *v, f32 limit) {
    u8 result = 0;
    if (func_L00_006953D8(*v, limit)) {
        result = above(v, -limit);
    }
    return result;
}

/* Sets the components of *v that are within limit of zero to zero once all of them are. */
static __inline__ void settle(vu0_q *v, f32 limit) {
    u8 zero = near_zero(v, limit);
    if (zero) {
        if (fabs_asm(vec_x(*v)) < limit) {
            *v = set_x(*v, vu0_const_x(0));
        }
        if (fabs_asm(vec_y(*v)) < limit) {
            *v = set_y(*v, vu0_const_x(0));
        }
        if (fabs_asm(vec_z(*v)) < limit) {
            *v = vu0_set_z(*v, vu0_const_x(0));
        }
    }
}

/* What is left of a target's health, and a margin. */
static __inline__ f32 health_and(Type9 *health, f32 margin) {
    return (f32)health->f04 + margin;
}

static __inline__ f32 w1(Type9 *health, f32 margin) {
    return health_and(health, margin);
}

/* More damage than what is left of target's health, or a lot when it has none. */
static __inline__ f32 lethal_damage(void *target) {
    Type9 *health = func_00476690(target);
    return health ? w1(health, 1.0f) : 9999.9f;
}

/* The direction sideways off the body on the side of v. */
static __inline__ vu0_q off_body(vu0_q v, Type6 *o) {
    const vu0_q *m = o->fC0;
    if (vec_y(v) < 0.0f) {
        v = set_xyz(v, vu0_pack(vu0_pair_const(0, 0xBF800000), vu0_pair_const(0, 0)));
    } else {
        v = set_xyz(v, vu0_pack(vu0_pair_const(0, 0x3F800000), vu0_pair_const(0, 0)));
    }
    return rotate(v, o->fC0[0], m);
}

/* Drives the hovering vehicle for one frame: reads the pad, springs its speed and heading, rams what is in front of it,
 * collides its corners, and tilts the body by the push on each corner. */
void func_L04_0049A540(Type6 *moby) {
    Vec4 turn;
    Vec4 steer;
    vu0_q scratch[7];
    Vec4 tmp;
    vu0_q dir;
    vu0_q point;
    vu0_q to_target;
    vu0_q hit;
    s32 out;
    Type7 *vars;
    Type5 *vehicle;
    Type4 *driver;
    f32 *driver_yaw;
    s32 reversing;
    s32 attached;
    s32 buttons;
    s32 i;
    f32 old_yaw;
    f32 speed;
    f32 ratio;
    f32 top_speed;
    f32 throttle;
    f32 a;
    f32 b;
    f32 turn_rate;
    f32 size;
    f32 none = 0.0f;
    vu0_q v;

    reversing = 0;
    attached = 1;
    driver_yaw = 0;
    vars = moby->fAC;
    out = 0;
    vehicle = vars->f2D0;
    old_yaw = moby->fF8;
    driver = vehicle->f2B8;
    if ((moby->f67 == 0xB || moby->f67 == 9) && (vars->f314 & 8)) {
        return;
    }
    func_L01_006B31B0(moby);
    if (driver != 0 && driver->f266D == 0 && driver->f2F28 != 0 && !(driver->f2F28->f14 & 4)) {
        driver = 0;
    }
    if (driver != 0 && driver->f3BA != 0) {
        driver = 0;
    }
    if (D_0021DFF0 != 0 && D_0021DFF0[9] == 0) {
        attached = 0;
    }
    if (attached) {
        for (i = 0; i < 7; i++) {
            if (vars->f354[i] != -1) {
                u8 *e = D_00222714 + (vars->f354[i] << 8);
                *(s32 *)(e + 0x98) = *(s32 *)(*(u8 **)(e + 0x24) + 0x10);
            }
        }
    }
    throttle = 0.0f;
    buttons = 0;
    if (driver != 0) {
        s32 player = driver->f2F10;
        Type3 *pad = driver->f2F00;
        s32 scheme = D_00171D38.fA8[player];
        f32 x;

        driver_yaw = &driver->f17A0;
        buttons = pad->f1A0;
        if (scheme == 0) {
            throttle = pad->f104;
            x = pad->f108;
        } else {
            throttle = pad->f10C;
            x = pad->f100;
            buttons &= ~0xC0;
        }
        *(vu0_q *)&steer = 0;
        steer.x = x;
        if (scheme != 0) {
            if (driver->f266D != 0) {
                steer.x = D_00171E78[scheme][player] ? -x : x;
            } else if (driver->f2F28 != 0) {
                u8 *p = driver->f2F28->f04;
                if (p != 0) {
                    steer.x = *(s32 *)(p + scheme * 4 + 0x64) ? -x : x;
                }
            }
        }
        steer.y = -pad->f104;
        a = max_f(fabs_asm(steer.x), fabs_asm(steer.y));
        if (D_0021E694 == 1) {
            if (vars->f726 != 0) {
                if (held(pad, 1) && held(pad, 0x40)) {
                    s32 left = vars->f726 - 1;
                    if (left <= 0) {
                        left = 1;
                    }
                    vars->f726 = left;
                } else {
                    func_00453568(&vars->f726);
                }
            } else if (held(pad, 1) && held(pad, 0x40)) {
                func_L04_0049A500(moby);
            }
            if (vars->f726 != 0) {
                throttle = 0.0f;
                buttons = 0;
            }
        }
    } else {
        *(vu0_q *)&steer = 0;
        a = 0.0f;
        vars->f726 = 0;
    }
    for (i = 0; i < 4; i++) {
        clear(&vars->f390[i]);
    }
    top_speed = 20.0f;
    if (driver != 0) {
        old_yaw = *driver_yaw;
        tmp.x = steer.x * a * -4000.0f;
        if (vehicle->f2E0) {
            tmp.x = tmp.x * 0.15f;
        }
        *driver_yaw = func_00453B10(moby->fF8, per_frame(to_radians(tmp.x)));
        if (vehicle->f2E0 == 0 && !(vars->f314 & 8) && ((buttons & 0x40) || throttle < 0.0f)) {
            f32 k;
            vars->f2D7++;
            a = 0.015f;
            b = 0.25f;
            k = 1.0f;
            if (!(buttons & 0x40)) {
                k = none - throttle;
                top_speed = k * top_speed;
            }
            if (buttons & 4) {
                top_speed = top_speed * 0.8f;
            }
            if (vars->f312) {
                a = 0.12f;
                b = 0.1f;
                top_speed = 23.5f;
            }
            func_004758E8(&vehicle->f2F0, &vars->f2E0, per_frame(top_speed), a, b, per_frame_squared(k * 20.0f));
        } else if (vars->f2D7 >= 2) {
            vars->f2D7 -= 2;
        } else {
            vars->f2D7 = 0;
        }
        if (((*(u8 *)&vars->f314 ^ 1) & 1) && (buttons & 4) && 0.05f < fabs_asm(steer.x)) {
            vars->f314 |= 1;
            vars->f320 = moby->fF8;
            vars->f31C = 0;
        }
        if (vehicle->f2E0 == 0 &&
            ((!(vars->f314 & 8) && ((buttons & 0x80) || 0.0f < throttle)) || ((vars->f314 & 8) && 0.0f < vehicle->f2F0))) {
            a = 1.0f;
            if (!(vars->f314 & 8) && !(buttons & 0x80) && 0.0f < throttle) {
                a = throttle;
            }
            if (vehicle->f2F0 <= 0.0f) {
                func_004758E8(&vehicle->f2F0, &vars->f2E0, per_frame(a * -10.0f), a * 0.027f, a * 0.3f, per_frame_squared(a * 60.0f));
            } else if (!(vars->f314 & 8) && ((buttons & 0x40) || throttle < 0.0f)) {
                b = per_frame(func_004756D0(1.0f, 0.6f, a) * 20.0f);
                func_004758E8(&vehicle->f2F0, &vars->f2E0, b, a * 0.015f, a * 0.25f, per_frame_squared(a * 20.0f));
            } else {
                func_004758E8(&vehicle->f2F0, &vars->f2E0, 0.0f, a * 0.1f, a * 0.15f, per_frame_squared(a * 20.0f));
            }
        }
        if (!(buttons & 0xC0) && throttle == 0.0f) {
            func_004758E8(&vehicle->f2F0, &vars->f2E0, 0.0f, 0.012f, 0.3f, per_frame_squared(4.0f));
        }
        if (D_0021E694 == 1 && vars->f726 != 0) {
            func_004758E8(&vehicle->f2F0, &vars->f2E0, 0.0f, 0.1f, 0.15f, 0.0055555557f);
        }
    } else if (vehicle->f2E0 == 0) {
        func_004758E8(&vehicle->f2F0, &vars->f2E0, 0.0f, 0.1f, 0.15f, 0.0055555557f);
    }
    if (vars->f308 == 0 && 0.43633232f < fabs_asm(moby->fF4)) {
        vars->f337++;
        vars->f337 = MIN(vars->f337, 250);
    } else if (vars->f337 != 0) {
        if (vars->f337 >= 3) {
            vars->f337 -= 2;
        } else {
            vars->f337 = 0;
        }
    }
    if (vars->f337 > 20) {
        f32 slope = (fabs_asm(moby->fF4) - 0.43633232f) * 10.0f;
        f32 force = (slope + 1.0f) * 0.5f;
        if (0.01f < slope) {
            if (moby->fF4 < 0.0f) {
                b = func_004756D0(vehicle->f2F0, -0.16666667f, slope);
                func_004758E8(&vehicle->f2F0, &vars->f2E0, b, force * 0.012f, force * 0.3f, per_frame_squared(slope * 4.0f));
            } else {
                b = func_004756D0(vehicle->f2F0, 0.16666667f, slope);
                func_004758E8(&vehicle->f2F0, &vars->f2E0, b, force * 0.012f, force * 0.3f, per_frame_squared(slope * 4.0f));
            }
        }
    }
    if (vehicle->f2F0 < 0.0f) {
        reversing = 1;
        speed = -vehicle->f2F0;
    } else {
        speed = vehicle->f2F0;
    }
    if ((reversing == 0 && vehicle->f2F0 < 0.0015000001f) || (driver == 0 && fabs_asm(vehicle->f2F0) < 0.0025000002f)) {
        speed = 0.0f;
        vehicle->f2F0 = speed;
    }
    ratio = speed / (per_frame(top_speed));
    ratio = MIN(ratio, 1.0f);
    {
        f32 grip;
        if (driver != 0) {
            if (vehicle->f2E0) {
                grip = 0.05f;
            } else {
                tmp.x = func_00473AE8(fabs_asm(steer.x));
                if (vars->f314 & 1) {
                    vars->f31C++;
                    grip = func_004756D0(0.6f, 0.05f, tmp.x);
                } else if (vars->f31A < 20 && vars->f2DC < 0.007f) {
                    grip = 0.045f;
                } else if (0.5f < ratio) {
                    grip = func_004756D0(0.6f, 0.05f, tmp.x);
                } else {
                    grip = 0.6f;
                }
            }
        } else {
            grip = 0.6f;
        }
        if (grip < vars->f2D8) {
            func_004757A0(&vars->f2D8, grip, vars->f2DC * 5.0f);
        } else {
            func_004757A0(&vars->f2D8, grip, vars->f2DC);
        }
    }
    a = 0.008f;
    if ((vars->f314 & 1) && vars->f31C > 20) {
        if (vehicle->f2E2 >= 26 || ratio < 0.5f || 0.09f <= vars->f2D8) {
            tmp.x = func_00453BF8(moby->fF8, vars->f320);
            vars->f314 &= ~1;
            if (vars->f31C > 10 && tmp.x > 0.43633232f) {
                vars->f314 |= 2;
                vars->f31E = 30;
            }
        }
    }
    turn_rate = func_004756D0(0.072722055f, 0.027634382f, ratio);
    {
        f32 turn_scale = (1.0f - ratio) + 1.0f;
        a = a * min_f(turn_scale, 1.9f);
    }
    if (reversing) {
        a = a * 0.5f;
        turn_rate = turn_rate * 0.5f;
    }
    if (speed < 0.10000001f) {
        tmp.x = fraction(0.0f, 0.10000001f, speed);
        if (vars->f313 & 0xF) {
            tmp.x = tmp.x * 0.6f + 0.4f;
        } else {
            tmp.x = tmp.x * 0.6f + 0.4f;
        }
        turn_rate = turn_rate * tmp.x;
    }
    if (vars->f314 & 1) {
        a = a * 1.15f;
        turn_rate = turn_rate * 1.15f;
    }
    turn_rate = MAX(turn_rate, 0.00029088822f);
    func_004757A0(&vars->f2E4, turn_rate, 0.0058177644f);
    if (driver != 0) {
        if (vehicle->f2E0) {
            if (old_yaw == *driver_yaw) {
                vehicle->f268 -= vehicle->f268 * 0.016666668f;
                if (fabs_asm(vehicle->f268) < 0.00098902f) {
                    vehicle->f268 = 0.0f;
                }
                moby->fF8 = func_00453B10(moby->fF8, vehicle->f268);
            } else {
                tmp.x = vehicle->f268;
                func_00475D98(&moby->fF8, &tmp.x, 0, *driver_yaw, a, 0.1f, vars->f2E4);
                if (tmp.x != 0.0f) {
                    vehicle->f268 = tmp.x;
                }
            }
        } else {
            func_00475D98(&moby->fF8, &vehicle->f268, 0, *driver_yaw, a, 0.1f, vars->f2E4);
        }
    } else {
        vehicle->f268 -= vehicle->f268 * 0.016666668f;
        if (fabs_asm(vehicle->f268) < 0.0043633236f) {
            vehicle->f268 = 0.0f;
        } else {
            moby->fF8 = func_00453B10(moby->fF8, vehicle->f268);
        }
    }
    transpose(vehicle->f1B0, moby->fC0);
    if (vehicle->f2E0 == 0) {
        if (0.0f < vehicle->f268) {
            f32 lean = -vehicle->f268 * -0.3f;
            tmp.x = lean * vehicle->f2F0;
            v = z_axis(&scratch[0]);
            v = vu0_scale_xyz(v, vu0_float_x(tmp.x));
            vars->f390[0] = vu0_add_xyz(vars->f390[0], v);
            vars->f390[2] = vu0_add_xyz(vars->f390[2], v);
            v = vu0_scale_xyz(v, vu0_const_x(0x3ECCCCCD));
            vars->f390[1] = vu0_sub_xyz(vars->f390[1], v);
            vars->f390[3] = vu0_sub_xyz(vars->f390[3], v);
        } else {
            f32 lean = vehicle->f268 * -0.3f;
            tmp.x = lean * vehicle->f2F0;
            v = z_axis(&scratch[0]);
            v = vu0_scale_xyz(v, vu0_float_x(tmp.x));
            vars->f390[1] = vu0_add_xyz(vars->f390[1], v);
            vars->f390[3] = vu0_add_xyz(vars->f390[3], v);
            v = vu0_scale_xyz(v, vu0_const_x(0x3ECCCCCD));
            vars->f390[0] = vu0_sub_xyz(vars->f390[0], v);
            vars->f390[2] = vu0_sub_xyz(vars->f390[2], v);
        }
        tmp.x = fabs_asm(vehicle->f268 * vehicle->f2F0) * 0.5f;
        v = z_axis(&scratch[0]);
        v = vu0_scale_xyz(v, vu0_float_x(tmp.x));
        vehicle->f250 = vu0_add_xyz(vehicle->f250, v);
    }
    tmp.x = 0.0f;
    if (vehicle->f2E0) {
        a = func_004539F0(vec_x(vehicle->f250), vec_y(vehicle->f250));
    } else {
        tmp.x = -moby->fF4;
        if (reversing) {
            a = func_00453B10(moby->fF8, 3.1415927f);
        } else {
            a = moby->fF8;
        }
    }
    {
        vu0_q velocity;
        v = func_004FE850(D_002233D0, speed, a, tmp.x);
        v = vu0_scale_xyz(v, vu0_load_x(vars->f2D8));
        velocity = vu0_add_xyz(vehicle->f250, v);
        vehicle->f250 = velocity;
        if (vehicle->f2E0) {
            a = 36.0f;
            if (vars->f312) {
                a = 9.0f;
            }
            velocity = vu0_sub_z(velocity, vu0_float_x(per_frame_squared(a)));
            vehicle->f250 = velocity;
            vehicle->f250 = func_004FE028(velocity, speed);
        } else {
            vu0_q limited;
            velocity = vu0_sub_z(velocity, vu0_const_x(0x3BECA864));
            limited = max_z(velocity, vu0_const_x(0xBFA66667));
            vehicle->f250 = limited;
            vehicle->f250 = func_004FE080(limited, speed);
        }
    }
    vars->f370 = vehicle->f250;
    damp(&vars->f3D0, vu0_const_x(0x3DCCCCCE));
    settle(&vars->f3D0, 0.001f);
    size = length(&scratch[1], vehicle->f250);
    if (D_003A4830.f14 < size) {
        s32 flags = 0x820;
        s32 count;
        s32 shaken;
        vu0_q heading, side;
        f32 facing;

        if (D_0021E694 != 1 && D_0021DE30[6] != 0) {
            flags = 0xC20;
        }
        a = (size - D_003A4830.f14) / (D_003A4830.f18 - D_003A4830.f14);
        a = MIN(a, 1.0f);
        a = MAX(a, 0.0f);
        a = func_004756D0(2.0f, 20.0f, a) * vehicle->f338;
        dir = vehicle->f250;
        normalize(&dir, &scratch[0]);
        heading = dir;
        side = moby->fC0[0];
        facing = dot(&scratch[0], heading, side);
        transpose(&scratch[3], moby->fC0);
        {
            vu0_q ahead = transform(0.0f < facing ? D_00221AD0 : D_00221AF0, moby->fC0, &moby->f10);
            point = ahead;
            ahead = vehicle->f250;
            ahead = vu0_scale_xyz(ahead, vu0_const_x(0x3F800000));
            point = vu0_add_xyz(point, ahead);
        }
        count = func_L00_005A7230(&point, 0, moby, 0, 1.8f);
        shaken = 0;
        for (i = 0; i < count; i++) {
            vu0_q delta = vu0_sub_xyz(D_00244300[i]->f10, moby->f10);
            to_target = delta;
            normalize(&to_target, &scratch[0]);
            if (dot(&scratch[0], heading, to_target) < 0.5f) {
                continue;
            }
            if (func_004776D8(D_00244300[i])) {
                if (length_squared(&scratch[0], vu0_sub_xyz(D_00244300[i]->f10, moby->f10)) < 4.0f) {
                    vu0_q push;
                    f32 x, y;
                    sine_cosine(moby->fF8, &x, &y);
                    ((Vec4 *)&scratch[0])->x = x;
                    ((Vec4 *)&scratch[0])->y = y;
                    push = set_xyz(push, vu0_pack(vu0_pair_floats(y * 0.2f, x * 0.2f), vu0_xy_zero()));
                    func_00474580(D_00244300[i], moby, 0x800, moby->f10, push, 1.0f);
                }
            } else if (D_00244300[i]->fBC == 0x2073 || D_00244300[i]->fBC == 0x2639 || func_L01_005917A0(D_00244300[i])) {
                f32 damage = lethal_damage(D_00244300[i]);
                func_L00_005E85D0(D_00244300[i], moby, 0x820, D_0023EE60[0], damage);
            } else if (D_00244300[i] != 0 && D_00244300[i]->f24 != 0 && D_00244300[i]->f24[0x46] == 0x16) {
                vu0_q v = func_0047AA40(moby, delta, &scratch[3]), push;
                push = resize(0.16666667f, off_body(v, moby), &scratch[0]);
                push = vu0_set_z(push, vu0_const_x(0x3D888889));
                func_00474580(D_00244300[i], moby, 0x800, D_0023EE60[0], push, 9999.9f);
                if (!shaken) {
                    func_004E1F90(2, 0, moby);
                    shaken = 1;
                }
            } else if (!func_00510CA8(D_00244300[i])) {
                if (D_00244300[i]->f24 != 0 && (*(u64 *)(D_00244300[i]->f24 + 0x40) & 0xFF400000000000) == 0x5400000000000) {
                    vu0_q v = func_0047AA40(moby, delta, &scratch[3]), push;
                push = resize(0.13333334f, off_body(v, moby), &scratch[0]);
                push = vu0_set_z(push, vu0_const_x(0x3D888889));
                    func_00474580(D_00244300[i], moby, flags, D_0023EE60[0], push, a);
                    if (!shaken) {
                        Type9 *health;
                        func_004E1F90(2, 0, moby);
                        shaken = 1;
                        if (D_0021E694 == 0 && D_0021E698 == 0 && D_0021DE10 == 0xD) {
                            health = func_00476690(D_00244300[i]);
                            if (health != 0 && health->f00 < a && vars->f330 == 0 && D_00247820[0] != 1 && D_0024784C[0] <= 0 &&
                                (D_001F2B34[0] == 0 || health->f04 >= 4 || func_004725D8(0.0f, 1.0f) < 0.25f)) {
                                func_L00_005C98F0(0x2871, 0x1EF, 0xE10, 2);
                                vars->f330 = 300;
                            }
                        }
                    }
                }
            }
        }
    }
    vars->f313 &= 0xF;
    for (i = 0; i < 4; i++) {
        f32 share = i < 2 ? 0.8f : 1.0f;
        vars->f313 |= func_L04_00499778(moby, &moby->f10, &vehicle->f250, &hit, fabs_asm(vehicle->f2F0), share, &out, i) << (i + 4);
    }
    func_L04_00498D68(vars);
    v = vars->f3D0;
    moby->f10 = vu0_add_xyz(moby->f10, vu0_add_xyz(vehicle->f250, v));
    if (vehicle->f2E0) {
        if (!reversing) {
            v = z_axis(&scratch[0]);
            v = vu0_scale_xyz(v, vu0_const_x(0));
            vars->f390[0] = vu0_add_xyz(vars->f390[0], v);
            vars->f390[1] = vu0_add_xyz(vars->f390[1], v);
        }
        vehicle->f2E2++;
        if (vehicle->f2E2 > 20) {
            vars->f31A = 0;
        }
    } else {
        vars->f31A++;
        vars->f31A = MIN(vars->f31A, 1000);
        if (vehicle->f2E2 > 30) {
            vars->f2DC = 0.007f;
        }
        func_004757A0(&vars->f2DC, 0.007f, 0.000100000005f);
        vehicle->f2E2 = 0;
    }
    if (vehicle->f2BC != 0 || (D_0021E694 == 0 && D_0021E698 == 0 && vehicle->f2B8 != 0)) {
        if (vars->f317 > 50) {
            f32 t = fraction(0.0f, 10.0f, 60 - vars->f317);
            vu0_q push, arm;
            f32 k;
            func_L01_00587A28(moby, 12, &scratch[0]);
            push = scratch[0];
            arm = scratch[3];
            k = func_004756D0(-0.02f, -0.01f, t);
            push = vu0_scale_xyz(push, vu0_float_x(k));
            v = vu0_sub_xyz(arm, *D_00221A90);
            *(vu0_q *)&turn = vu0_cross_xyz(push, v, push);
            vars->f380 = func_00453B10(vars->f380, turn.x);
            vars->f384 = func_00453B10(vars->f384, turn.y);
            vars->f388 = func_00453B10(vars->f388, turn.z * func_004756D0(-0.55f, -0.55f, t));
            k = func_004756D0(0.0075f, 0.0025f, t);
            push = vu0_scale_xyz(z_axis(&scratch[4]), vu0_float_x(k));
            vars->f3D0 = vu0_sub_xyz(vars->f3D0, push);
        }
    }
    if (D_0021E694 == 1 && vars->f726 > 20) {
        f32 t = fraction(0.0f, 3.0f, vars->f726 - 20);
        vu0_q lift;
        t = func_004756D0(0.02f, 0.04f, t);
        lift = vu0_scale_xyz(z_axis(&scratch[0]), vu0_float_x(t));
        vars->f3D0 = vu0_sub_xyz(vars->f3D0, lift);
    }
    size = 0.33333334f;
    size = fabs_asm(vehicle->f2F0) / size;
    size = MIN(size, 1.0f);
    if (size < 0.2f) {
        a = 0.0f;
    } else {
        a = fraction(0.2f, 1.0f, size);
    }
    for (i = 0; i < 4; i++) {
        vu0_q push = ((vu0_q *)vars)[i + 0x39];
        v = vu0_sub_xyz(D_00221A68[i], *D_00221A90);
        *(vu0_q *)&turn = vu0_cross_xyz(push, v, push);
        turn.z *= a;
        vars->f380 = func_00453B10(vars->f380, turn.x);
        vars->f384 = func_00453B10(vars->f384, turn.y);
        vars->f388 = func_00453B10(vars->f388, turn.z);
    }
    vars->f380 -= vars->f380 * 0.33330000f;
    if (fabs_asm(vars->f380) < 0.00043633234f) {
        vars->f380 = 0.0f;
    }
    vars->f384 -= vars->f384 * 0.33330000f;
    if (fabs_asm(vars->f384) < 0.00043633234f) {
        vars->f384 = 0.0f;
    }
    vars->f388 -= vars->f388 * 0.1666f;
    if (fabs_asm(vars->f388) < 0.00043633234f) {
        vars->f388 = 0.0f;
    }
    moby->fF0 = func_00453B10(moby->fF0, vars->f380);
    moby->fF4 = func_00453B10(moby->fF4, vars->f384);
    moby->fF8 = func_00453B10(moby->fF8, vars->f388);
    if (0.87266463f < fabs_asm(moby->fF0)) {
        if (moby->fF0 < -0.87266463f) {
            moby->fF0 = -0.87266463f;
            vars->f380 = MAX(vars->f380, 0.0f);
        } else if (0.87266463f < moby->fF0) {
            moby->fF0 = 0.87266463f;
            vars->f380 = MIN(vars->f380, 0.0f);
        }
    }
    if (0.87266463f < fabs_asm(moby->fF4)) {
        if (moby->fF4 < -0.87266463f) {
            moby->fF4 = -0.87266463f;
            vars->f384 = MAX(vars->f384, 0.0f);
        } else if (0.87266463f < moby->fF4) {
            moby->fF4 = 0.87266463f;
            vars->f384 = MIN(vars->f384, 0.0f);
        }
    }
    if (driver != 0) {
        driver->f2EF0->f10 = moby->f10;
        *(vu0_q *)&driver->f2EF0->fF0 = *(vu0_q *)&moby->fF0;
    }
    if (vehicle->f2BC != 0) {
        vehicle->f2BC->f2EF0->f10 = moby->f10;
        *(vu0_q *)&vehicle->f2BC->f2EF0->fF0 = *(vu0_q *)&moby->fF0;
    }
    func_L04_00661558(vehicle, 50.0f);
    if (vehicle->f2D8 & 4) {
        if (driver != 0 && driver->f266D) {
            driver->f2F04 = ((Vec4 *)&moby->f10)->x;
            driver->f2F08 = ((Vec4 *)&moby->f10)->y;
            driver->f2F0C = ((Vec4 *)&moby->f10)->z;
        }
        if (vehicle->f2BC != 0 && vehicle->f2BC->f266D) {
            vehicle->f2BC->f2F04 = ((Vec4 *)&moby->f10)->x;
            vehicle->f2BC->f2F08 = ((Vec4 *)&moby->f10)->y;
            vehicle->f2BC->f2F0C = ((Vec4 *)&moby->f10)->z;
        }
        vehicle->f1F0 = moby->f10;
        vehicle->f200 = *(vu0_q *)&moby->fF0;
    }
    if (attached) {
        for (i = 0; i < 7; i++) {
            if (vars->f354[i] != -1) {
                *(s32 *)(D_00222714 + (vars->f354[i] << 8) + 0x98) = 0;
            }
        }
    }
    func_L01_006B3270(moby);
}
