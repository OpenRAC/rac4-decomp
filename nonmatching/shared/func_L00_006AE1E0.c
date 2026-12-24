/* Not matching yet: SIZE ours 10488 / disc 10676 (tools/try_func.py func_L00_006AE1E0 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q r[4];
} Mat;

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct Part {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[3];
    u8 f23;
    u8 pad24[0xE];
    s16 f32_;
    u8 pad34[0x2C];
    s32 f60;
    u8 pad64[0x5C];
    Mat fC0;
} Obj;

typedef struct {
    Obj *a;
    Obj *b;
    u8 pad8[0x48];
} Pair;

struct Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(struct Hero *);
} Methods;

typedef struct Hero {
    u8 pad0[0x14];
    Methods *f14;
    u8 pad18[0x88];
    vu0_q fA0;
    u8 padB0[0x40];
    vu0_q fF0;
    u8 pad100[0x50];
    vu0_q f150;
    u8 pad160[0x252];
    s16 f3B2;
    u8 pad3B4[0x26];
    s16 f3DA;
    u8 pad3DC[0x2C];
    s16 f408;
    s16 f40A;
    s32 f40C;
    u8 pad410[0x1824];
    s32 f1C34;
    u8 pad1C38[0x6B8];
    Pair f22F0[6];
    u8 pad24D0[0x10];
    u8 f24E0[0x80];
    u8 f2560[0x20];
    u8 f2580[0x20];
    u8 f25A0[0x20];
    s16 f25C0;
    u8 pad25C2[0xA];
    s32 f25CC;
    u8 pad25D0[0x9D];
    u8 f266D;
    u8 pad266E[0x7B2];
    f32 f2E20;
    u8 pad2E24[0xB2];
    u8 f2ED6;
    u8 pad2ED7[0x19];
    Obj *f2EF0;
    s32 f2EF4;
    u8 pad2EF8[0x18];
    s32 f2F10;
    s32 f2F14;
    u8 pad2F18[0xC];
    f32 f2F24;
    u8 pad2F28[0x88];
    f32 f2FB0;
    s32 f2FB4;
} Hero;

typedef struct {
    u8 pad0[0x32];
    s8 f32_;
    u8 pad33;
    s8 f34;
} Mode;

typedef struct {
    u8 pad0[8];
    s32 f8;
} Shell;

typedef struct {
    u8 pad0[0xD4];
    u8 *fD4;
} Textures;

typedef struct {
    u8 pad0[0xA8];
    u8 fA8;
} Options;

typedef struct {
    vu0_q a;
    vu0_q b;
} Segment;

vu0_q *D_002204FC = 0;
s32 D_00220500[2] = {0, 0};
vu0_q *D_00220520 = 0;
f32 D_00220534 = 0;

extern s32 D_0021DD9C;
extern s32 D_0021DDB8;
extern Mode *D_0021DFF0;
extern s32 D_0021E6B4;
extern s32 D_0021E6B8;
extern u8 D_00171D38[];
extern s32 D_001D3F40[];
extern s32 D_00222250;
extern s32 *D_00222254;
extern void *D_00222258;
extern s32 D_00222260;
extern s32 D_00222268;
extern vu0_q D_0022C9C0[];
extern Textures D_00276718;
extern vu0_q D_004B11D0[];
extern u8 D_004B1210[];
extern Shell D_004CEC40;

extern Hero *func_005112C8(Obj *);
extern s32 func_00525190(Hero *);
extern void func_L00_005F1778(Obj *, vu0_q *, s32);
extern vu0_q func_004756E0(vu0_q, vu0_q, f32);
extern f32 func_004756D0(f32, f32, f32);
extern s32 func_00453C68(s32, s32, f32);
extern s32 func_004756A8(s32, s32, f32);
extern void func_L00_005B7820(void *, void *, s32, s32, s32, s32, f32);
extern void func_0044E7C8(void *, Obj *, vu0_q, s32, s32, s32, s32, f32);
extern void func_0044EC80(void *, Obj *, vu0_q, s32, s32, s32, f32);
extern void func_0044DE80(void *, s32, s64, s32);
extern u64 func_00448F98(s32, s32);
extern void func_0044A080(s32, s32, s32, s32, s32, s32, s32, s32, u64, u64);
extern void func_L00_005B8420(void *, void *, void *, s32, f32);
extern s32 func_0046C590(Obj *, void *);
extern void func_00472798(vu0_q *, f32, f32);
extern f32 func_00472630(f32, f32);
extern f32 func_004725D8(f32, f32);
extern s32 func_00472590(s32, s32);
extern u8 *func_L00_00617B48(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern vu0_q func_00477B90(f32);
extern void func_0044D538(void *, s32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_00453718(void *, const void *, u32);
extern void func_0044DAB0(void *, s32);
extern s32 func_00452D98(void *, vu0_q *, f32, f32);
extern void func_0046C978(Obj *, s32, vu0_q *);
extern void func_L00_005F0630(s32, void *, void *, void *, void *);
extern f32 func_00453940(f32);
extern void func_00449BF8(s32, s32, s32, s32);

static __inline__ void vec_sub(vu0_q *out, vu0_q a, vu0_q b) {
    vu0_q *o = out;
    *o = vu0_sub_xyz(a, b);
}

static __inline__ void vec_add(vu0_q *out, vu0_q a, vu0_q b) {
    vu0_q *o = out;
    *o = vu0_add_xyz(a, b);
}

static __inline__ void vec_scale(vu0_q *out, vu0_q a, vu0_q scale) {
    vu0_q *o = out;
    *o = vu0_scale_xyz(a, scale);
}

static __inline__ void vec_cross(vu0_q *out, vu0_q a, vu0_q b) {
    vu0_q *o = out;
    *o = vu0_cross_xyz(b, a, b);
}

/* v scaled to a length; a zero vector stays zero. */
static __inline__ void vec_resize(vu0_q *out, vu0_q v, f32 length) {
    vu0_q r, product, weight, sum, scale;
    vu0_q saved[2];
    vu0_q *o = out;
    s32 bits;

    weight = vu0_ones();
    scale = vu0_move_x(length);
    __asm__("vmul.xyzw %0, %1, %1\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %3, %0z" : "=&j"(sum), "=&j"(r) : "1"(v), "j"(weight));
    __asm__("vrsqrt Q, %1x, %2x\n\tqmfc2.ni %0, %2" : "=r"(bits) : "j"(scale), "j"(sum));
    saved[0] = sum;
    if (bits) {
        __asm__("vwaitq");
        r = vu0_copy(v);
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    *o = r;
}

static __inline__ void vec_point(vu0_q *v) {
    __asm__("vmove.w %0, $vf0" : "=j"(*v) : "0"(*v));
}

static __inline__ void vec_lerp(vu0_q *out, vu0_q a, vu0_q b, f32 t) {
    vu0_q *o = out;
    *o = vu0_lerp_xyz(a, b, vu0_float_x(t));
}

/* The dot product of two directions. */
static __inline__ f32 dot_xyz(vu0_q a, vu0_q b) {
    vu0_q weight, product, sum;
    vu0_q saved[1];

    weight = vu0_ones();
    product = vu0_mul(a, b);
    __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[0]) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "m"(saved[0]));
    saved[0] = sum;
    return vec_x(sum);
}

static __inline__ vu0_q left_axis(void) {
    u64 xy;
    s32 x, y;
    __asm__("li %1, 0xBF800000\n\tli %2, 0\n\tpextlw %0, %2, %1" : "=r"(xy), "=r"(x), "=r"(y));
    return vu0_pack(xy, vu0_zw_const(0));
}

static __inline__ vu0_q half_turn(vu0_q axis, f32 angle) {
    vu0_q pair = vu0_mp_c60(angle);
    return vu0_sub_y_w(vu0_scale_xyz(axis, pair), vu0_clear(), pair);
}

static __inline__ vu0_q turn(vu0_q v, vu0_q q) {
    return vu0_rotate_quat(v, vu0_scale(q, vu0_scalar(0x3FB504F3)));
}

/* Draws a square of a size around a position, facing along n. */
static __inline__ void draw_quad(vu0_q *position, vu0_q n, vu0_q up, f32 size) {
    vu0_q m[5];
    s32 i;

    m[0] = up;
    if (fabs_asm(vec_z(n)) < 0.9f) {
        m[1] = n;
        m[2] = vu0_cross_xyz(n, up, n);
        m[3] = vu0_cross_xyz(m[2], n, m[2]);
    } else {
        m[1] = n;
        m[2] = vu0_cross_xyz(n, left_axis(), n);
        m[3] = vu0_cross_xyz(m[2], n, m[2]);
    }
    m[2] = vu0_scale_xyz(m[2], vu0_float_x(size));
    m[3] = vu0_scale_xyz(m[3], vu0_float_x(size));
    m[4] = vu0_set_w(*position, vu0_w_bits(0x3F800000));
    for (i = 0; i < 4; i++) {
        vu0_q corner = D_004B11D0[i];
        vu0_q r;
        vu0_q sum[1];

        __asm__("vmulax.xyzw ACC, %1, %2x\n\tvmadday.xyzw ACC, %3, %2y" : "=m"(sum[0]) : "j"(m[1]), "j"(corner), "j"(m[2]));
        __asm__("vmaddaz.xyzw ACC, %1, %2z" : "=m"(sum[0]) : "j"(m[3]), "j"(corner), "m"(sum[0]));
        __asm__("vmaddw.xyzw %0, %1, %2w" : "=j"(r) : "j"(m[4]), "j"(corner), "m"(sum[0]));
        m[0] = r;
        ((vu0_q *)D_00222250)[i] = r;
    }
    func_0044DAB0(&D_00222250, 1);
}

/* The same square, turned about n. */
static __inline__ void draw_quad_turned(vu0_q *position, vu0_q n, vu0_q up, f32 size, f32 angle) {
    vu0_q m[5];
    vu0_q q;
    s32 i;

    m[0] = up;
    q = half_turn(n, angle);
    if (fabs_asm(vec_z(n)) < 0.9f) {
        m[1] = n;
        m[2] = vu0_cross_xyz(n, up, n);
        m[3] = vu0_cross_xyz(m[2], n, m[2]);
    } else {
        m[1] = n;
        m[2] = vu0_cross_xyz(n, left_axis(), n);
        m[3] = vu0_cross_xyz(m[2], n, m[2]);
    }
    m[1] = turn(m[1], q);
    m[2] = vu0_scale_xyz(m[2], vu0_float_x(size));
    m[2] = turn(m[2], q);
    m[3] = vu0_scale_xyz(m[3], vu0_float_x(size));
    m[3] = turn(m[3], q);
    m[4] = vu0_set_w(*position, vu0_w_bits(0x3F800000));
    for (i = 0; i < 4; i++) {
        vu0_q corner = D_004B11D0[i];
        vu0_q r;
        vu0_q sum[1];

        __asm__("vmulax.xyzw ACC, %1, %2x\n\tvmadday.xyzw ACC, %3, %2y" : "=m"(sum[0]) : "j"(m[1]), "j"(corner), "j"(m[2]));
        __asm__("vmaddaz.xyzw ACC, %1, %2z" : "=m"(sum[0]) : "j"(m[3]), "j"(corner), "m"(sum[0]));
        __asm__("vmaddw.xyzw %0, %1, %2w" : "=j"(r) : "j"(m[4]), "j"(corner), "m"(sum[0]));
        m[0] = r;
        ((vu0_q *)D_00222250)[i] = r;
    }
    func_0044DAB0(&D_00222250, 1);
}

static __inline__ f32 ratio(f32 value, f32 full) {
    return value / full;
}

/* A wave from range down to -range over a period. */
static __inline__ f32 wave(s32 period, f32 half, f32 range) {
    return (half - (f32)(D_0021DDB8 % period)) / half * range;
}

static __inline__ f32 wave_scaled(s32 period, f32 half, f32 range) {
    return (half - (f32)(D_0021DDB8 % period)) * range / half;
}

/* A turn between -pi and pi over a period. */
static __inline__ f32 spin_angle(s32 period, f32 half) {
    return (f32)(D_0021DDB8 % period) / half * 3.1415927f - 3.1415927f;
}

/* One at each whole minute-like step of 60, falling to nothing 15 before and after it. */
static __inline__ f32 pulse(s16 time) {
    f32 f = 1.0f;
    s32 i;

    for (i = 4; i > 0; i--) {
        s32 start = (s32)(i * 60.0f);
        if (time < start + 15.0f && time >= start) {
            f = ratio(time - start, 15.0f);
            break;
        }
        if (time < start && start - 15.0f <= time) {
            f = 1.0f - ratio(time - (start - 15.0f), 15.0f);
            break;
        }
    }
    return f;
}

static __inline__ void draw_frame(s32 width, s32 height, u64 texture) {
    s32 x = (s32)(width * 0.5f);
    s32 y = (s32)(height * 0.5f);

    func_0044A080(0, 0, x, y, 0, 0, 0xFF, 0xFF,
                  ((s32)(fabs_asm(wave(120, 60.0f, 0.4f)) * 64.0f) << 24) | 0xFFFFFF, texture);
    func_0044A080(width, 0, -x, y, 0, 0, 0xFF, 0xFF,
                  ((s32)(fabs_asm(wave(120, 60.0f, 0.4f)) * 64.0f) << 24) | 0xFFFFFF, texture);
    func_0044A080(0, height, x, -y, 0, 0, 0xFF, 0xFF,
                  ((s32)(fabs_asm(wave(120, 60.0f, 0.4f)) * 64.0f) << 24) | 0xFFFFFF, texture);
    func_0044A080(width, height, -x, -y, 0, 0, 0xFF, 0xFF,
                  ((s32)(fabs_asm(wave(120, 60.0f, 0.4f)) * 64.0f) << 24) | 0xFFFFFF, texture);
}

/* Draws what surrounds a player's hero: the aiming cone, the screen frame, the scan shell, the two teleport rings with
 * their sparks and the engine flames. */
void func_L00_006AE1E0(Obj *p) {
    Hero *hero = func_005112C8(p);

    if (hero == 0) {
        return;
    }
    if (D_0021E6B4 == 1 && D_0021DFF0->f32_ != 0 && hero->f2F14 == 1 && hero->f2ED6 == 0) {
        if (hero->f266D == 0 || D_0021DD9C != hero->f14->f4C(hero) || func_00525190(hero) != 2 || hero->f266D == 0) {
            vu0_q m[4];
            vu0_q pos;
            vu0_q *axes;
            vu0_q *view;
            vu0_q *r = m;
            f32 charge, f, size;
            s32 color, n;

            charge = hero->f2E20 / hero->f2F24;
            charge = charge < 1.0f ? charge : 1.0f;
            charge = charge > 0.0f ? charge : 0.0f;
            view = &D_0022C9C0[2];
            axes = p->fC0.r;
            f = fabs_asm(dot_xyz(view[0], axes[2]));
            func_L00_005F1778(p, &pos, 0);
            vec_sub(&m[2], pos, D_0022C9C0[0]);
            m[0] = func_004756E0(axes[2], view[2], f);
            vec_cross(&m[1], m[0], r[2]);
            vec_resize(&m[2], r[2], 0.3f);
            if (hero->f266D != 0 && D_0021DD9C == hero->f14->f4C(hero)) {
                vec_resize(&m[1], r[1], 0.9f);
                vec_resize(r, m[0], func_004756D0(1.0f, 0.9f, f));
                color = func_00453C68(0x404070C0, 0x404040FF, charge);
            } else {
                vec_resize(&m[1], r[1], 1.25f);
                vec_resize(r, m[0], func_004756D0(1.5f, 1.25f, f));
                color = func_00453C68(0x804070C0, 0xFF4040FF, charge);
            }
            vec_add(&m[3], pos, r[2]);
            if (D_0021DFF0->f34 != 0) {
                f = ratio(p->f23, 102.4f);
                f = f < 1.0f ? f : 1.0f;
                f = f > 0.05f ? f : 0.05f;
                color = func_00453C68(color & 0xFFFFFF, color, f);
            }
            n = func_004756A8(60, 15, charge);
            vec_scale(&m[0], m[0], vu0_scalar(0x3FC00000));
            vec_scale(&m[1], m[1], vu0_scalar(0x3FC00000));
            vec_scale(&m[2], m[2], vu0_scalar(0x3FC00000));
            func_L00_005B7820(&D_00222268, r, 0x53, color, 4, 0, (f32)(D_0021DDB8 % n) / (f32)n);
            if (hero->f40C != D_0021DDB8) {
                hero->f40C = D_0021DDB8;
                color = func_00453C68(0xFF608080, 0xFF608080, charge);
                if (D_0021DFF0->f34 != 0) {
                    f = ratio(p->f23, 96.0f);
                    f = f < 1.0f ? f : 1.0f;
                    f = f > 0.05f ? f : 0.05f;
                    color = func_00453C68(0, color, f);
                }
                size = func_004756D0(0.1f, 0.7f, charge);
                func_0044E7C8(&D_00222260, p, hero->f150, 0xFFFF, color, 2, 3, size);
            }
        }
    } else if (hero->f40A != 0 && 1.0f < hero->f2FB0 && hero->f2EF4 == 0) {
        hero->f40C = D_0021DDB8;
        if (((Options *)(D_00171D38 + hero->f2F10))->fA8 != 2 || hero->f266D == 0 || (D_0021E6B4 == 0 && D_0021E6B8 == 1)) {
            func_0044EC80(&D_00222260, p, vu0_scale_xyz(hero->f150, vu0_scalar(0x3F000000)), 0xFFFF, p->f60, 0, 0.9f);
        } else if (hero->f3DA == 0 && hero->f266D != 0 && D_0021DD9C == hero->f14->f4C(hero)) {
            s32 width = D_001D3F40[0];
            s32 height = D_001D3F40[1];

            func_0044DE80(&D_00222250, 0x47, 0x513F1, 0);
            func_0044DE80(&D_00222250, 0x42, 0x800000006ALL, 0);
            draw_frame(width, height, func_00448F98(0x42, 1));
            func_0044DE80(&D_00222250, 0x42, 0x8000000054LL, 0);
            func_0044A080(0, 0, width, height, 10, 8, 0x1EC, 0x1B0,
                          ((s32)(fabs_asm(wave_scaled(120, 60.0f, 0.5f)) * 1794.0f) << 24) | 0x44080,
                          func_00448F98(0x10, 1));
        }
    }
    if (hero->f408 != 0 && hero->f2FB4 == 3 && hero->f2EF4 == 0) {
        if (((Options *)(D_00171D38 + hero->f2F10))->fA8 != 2 || hero->f266D == 0 || hero->f14->f4C(hero) != D_0021DD9C ||
            (D_0021E6B4 == 0 && D_0021E6B8 == 1)) {
            vu0_q m[4];
            vu0_q pos;
            vu0_q *axes = p->fC0.r;
            s16 time;
            f32 f;

            func_L00_005F1778(p, &pos, 0);
            vec_scale(&m[0], axes[0], vu0_scalar(0x3F800000));
            vec_scale(&m[2], axes[2], vu0_scalar(0x3F800000));
            vec_scale(&m[1], axes[1], vu0_scalar(0x3F800000));
            m[3] = pos;
            time = hero->f408;
            if (time < 30.0f) {
                D_004CEC40.f8 = (D_004CEC40.f8 & 0xFFFFFF) + (func_004756A8(0, 0xFF, ratio(time, 30.0f)) << 24);
            } else if (time < 255.0f) {
                f = pulse(time);
                D_004CEC40.f8 = (D_004CEC40.f8 & 0xFFFFFF) + (func_004756A8(0x40, 0xFF, f) << 24);
            } else {
                D_004CEC40.f8 = (D_004CEC40.f8 & 0xFFFFFF) + 0xFF000000;
            }
            f = ratio(D_0021DDB8 % 30000, 30000.0f);
            if (D_0021E6B4 != 1 || hero->f1C34 == 0) {
                func_L00_005B8420(&D_00222268, m, &D_004CEC40, 0xB, f);
            }
        } else if (hero->f3DA == 0 && hero->f266D != 0 && D_0021DD9C == hero->f14->f4C(hero)) {
            s32 width = D_001D3F40[0];
            s32 height = D_001D3F40[1];
            u64 texture;

            func_0044DE80(&D_00222250, 0x47, 0x513F1, 0);
            func_0044DE80(&D_00222250, 0x42, 0x800000006ALL, 0);
            draw_frame(width, height, func_00448F98(0x42, 1));
            func_0044DE80(&D_00222250, 0x42, 0x8000000054LL, 0);
            texture = func_00448F98(0x10, 1);
            func_0044A080(0, 0, width, height, 10, 8, 0x1EC, 0x1B0,
                          ((s32)((wave_scaled(120, 60.0f, 0.5f) + 0.5f) * 112.0f) << 24) | 0x804020,
                          texture);
        }
    }
    if (hero->f25CC == 0x92) {
        vu0_q up = vu0_rotated_axis();
        vu0_q lift = 0x3DCCCCCD;
        vu0_q pos;
        s32 count, i, color;
        u32 spr = 0x70000000;
        f32 turned;

        count = func_0046C590(hero->f2EF0, 0);
        if (count != 0) {
            Segment *entry = (Segment *)spr;

            for (i = 0; i < count; i++, entry++) {
                vu0_q a = entry->a;
                vu0_q b = entry->b;
                f32 radius = vec_w(a);
                s32 spin;
                f32 size;
                u8 *particle;

                if (vec_w(b) == 0.0f) {
                    vu0_q point;
                    vu0_q speed;

                    point = a;
                    vec_point(&point);
                    func_00472798(&speed, 0.0f, radius);
                    point = vu0_add_xyz(point, speed);
                    spin = func_00472630(2.0f, 5.0f);
                    size = func_004725D8(0.8f, 1.3f) * radius;
                    func_00472798(&speed, 0.0f, radius * 0.4f);
                    func_L00_00617B48(&point, &speed, func_00472590(10, 15), 0x204080, spin, 0x7F, 0x7F, 1,
                                      size * 210000.0f, 2100.0f, -0.00083333335f);
                    spin = -(spin * 2);
                    size *= 6.0f;
                    particle = func_L00_00617B48(&point, &speed, func_00472590(10, 15), 0x204080, spin, 0x30, 0x30, 0,
                                                 size * 210000.0f, 4200.0f, -0.00083333335f);
                } else {
                    vu0_q point;
                    vu0_q speed;
                    f32 reach;

                    __asm__("vmove.w %0, $vf0" : "+j"(a));
                    __asm__("vmove.w %0, $vf0" : "+j"(b));
                    vec_lerp(&point, a, b, func_004725D8(0.0f, 1.0f));
                    reach = radius * 0.4f;
                    point = vu0_add_xyz(point, func_00477B90(reach));
                    spin = func_00472630(2.0f, 5.0f);
                    size = func_004725D8(0.8f, 1.3f) * radius;
                    func_00472798(&speed, 0.0f, reach);
                    func_L00_00617B48(&point, &speed, func_00472590(10, 15), 0x204080, spin, 0x7F, 0x7F, 1,
                                      size * 210000.0f, 2100.0f, -0.00083333335f);
                    spin = -(spin * 2);
                    size *= 6.0f;
                    particle = func_L00_00617B48(&point, &speed, func_00472590(10, 15), 0x204080, spin, 0x30, 0x30, 0,
                                                 size * 210000.0f, 4200.0f, -0.00083333335f);
                }
                if (particle != 0) {
                    particle[2] = D_00276718.fD4[0];
                }
            }
        }
        if (hero->f3B2 >= 0x23) {
            D_00220534 = 13.0f;
        }
        pos = vu0_add_xyz(hero->fF0, vu0_set_z(up, lift));
        func_0044D538(&D_00222250, 0x55);
        func_0044D2B8(&D_00222250, 0, 4, 1);
        color = ((hero->f3B2 * 3) << 24) | 0x1040FF;
        D_00222254[0] = color;
        D_00222254[1] = color;
        D_00222254[2] = color;
        D_00222254[3] = color;
        func_00453718(D_00222258, D_004B1210 + 0x60, 0x20);
        draw_quad(&pos, up, up, D_00220534);
        turned = spin_angle(240, 120.0f) * 0.5f;
        draw_quad_turned(&pos, up, up, D_00220534, turned);
        turned = -spin_angle(240, 120.0f) * 0.5f;
        draw_quad_turned(&pos, up, up, D_00220534, turned);
        D_00220534 *= 0.905f;
        if (hero->f2EF0->f23 != 0) {
            hero->f2EF0->f23 -= 8;
            for (i = 0; i < 6; i++) {
                if (hero->f22F0[i].a != 0) {
                    hero->f22F0[i].a->f23 -= 8;
                }
                if (hero->f22F0[i].b != 0) {
                    hero->f22F0[i].b->f23 -= 8;
                }
            }
        }
    }
    if (hero->f25CC == 0x93) {
        vu0_q up = vu0_rotated_axis();
        vu0_q lift = 0x3F000000;
        vu0_q pos;
        s32 count, i, color;
        u32 spr = 0x70000000;
        f32 turned;

        hero->f2EF0->f23 = 0x80;
        for (i = 0; i < 6; i++) {
            if (hero->f22F0[i].a != 0) {
                hero->f22F0[i].a->f23 = 0x80;
            }
            if (hero->f22F0[i].b != 0) {
                hero->f22F0[i].b->f23 = 0x80;
            }
        }
        pos = vu0_add_xyz(hero->fA0, vu0_set_z(up, lift));
        func_0044D538(&D_00222250, 0x55);
        func_0044D2B8(&D_00222250, 1, 4, 1);
        color = ((hero->f3B2 * 12) << 24) | 0x1040FF;
        D_00222254[0] = color;
        D_00222254[1] = color;
        D_00222254[2] = color;
        D_00222254[3] = color;
        func_00453718(D_00222258, D_004B1210 + 0x60, 0x20);
        draw_quad(&pos, up, up, D_00220534);
        turned = spin_angle(240, 120.0f) * 0.5f;
        draw_quad_turned(&pos, up, up, D_00220534, turned);
        turned = -spin_angle(240, 120.0f) * 0.5f;
        draw_quad_turned(&pos, up, up, D_00220534, turned);
        D_00220534 *= 1.1f;
        count = func_0046C590(hero->f2EF0, 0);
        if (count != 0) {
            Segment *entry = (Segment *)spr;

            for (i = 0; i < count; i++, entry++) {
                vu0_q a = entry->a;
                vu0_q b = entry->b;
                f32 radius = vec_w(a);
                s32 spin;
                f32 size;
                u8 *particle;

                if (vec_w(b) == 0.0f) {
                    vu0_q point;
                    vu0_q speed;

                    point = a;
                    vec_point(&point);
                    func_00472798(&speed, 0.0f, radius);
                    point = vu0_add_xyz(point, speed);
                    spin = func_00472630(2.0f, 5.0f);
                    size = func_004725D8(0.8f, 1.3f) * radius;
                    speed = vu0_sub_xyz(hero->fF0, point);
                    func_00472798(&speed, 0.0f, radius * 0.4f);
                    func_L00_00617B48(&point, &speed, func_00472590(10, 15), 0x204080, spin, 0x7F, 0x7F, 1,
                                      size * 210000.0f, 2100.0f, -0.00083333335f);
                    spin = -(spin * 2);
                    size *= 6.0f;
                    particle = func_L00_00617B48(&point, &speed, func_00472590(10, 15), 0x204080, spin, 0x30, 0x30, 0,
                                                 size * 210000.0f, 4200.0f, -0.00083333335f);
                } else {
                    vu0_q point;
                    vu0_q speed;
                    f32 reach;

                    __asm__("vmove.w %0, $vf0" : "+j"(a));
                    __asm__("vmove.w %0, $vf0" : "+j"(b));
                    vec_lerp(&point, a, b, func_004725D8(0.0f, 1.0f));
                    reach = radius * 0.4f;
                    point = vu0_add_xyz(point, func_00477B90(reach));
                    spin = func_00472630(2.0f, 5.0f);
                    size = func_004725D8(0.8f, 1.3f) * radius;
                    speed = vu0_sub_xyz(hero->fF0, point);
                    func_00472798(&speed, 0.0f, reach);
                    func_L00_00617B48(&point, &speed, func_00472590(10, 15), 0x204080, spin, 0x7F, 0x7F, 1,
                                      size * 210000.0f, 2100.0f, -0.00083333335f);
                    spin = -(spin * 2);
                    size *= 6.0f;
                    particle = func_L00_00617B48(&point, &speed, func_00472590(10, 15), 0x204080, spin, 0x30, 0x30, 0,
                                                 size * 210000.0f, 4200.0f, -0.00083333335f);
                }
                if (particle != 0) {
                    particle[2] = D_00276718.fD4[0];
                }
            }
        }
        if (hero->f3B2 <= 0) {
            D_00220534 = 13.0f;
        }
    }
    if (hero->f25CC == 0x7D) {
        vu0_q center;

        center = vu0_transform_point(D_00220520[0], p->fC0.r[0], p->fC0.r[1], &p->fC0.r[2], &p->f10);
        if (func_00452D98(&D_00222268, &center, p->f32_, 5.0f) != -1) {
            Mat m;
            Mat scaled;
            f32 scroll, strength, side, length, age, half;
            s32 i, j, color, alpha;

            half = 0.5f;
            scroll = ratio(D_0021DDB8 % 6, 6.0f);
            side = func_004756D0(0.75f, 1.0f, 1.0f);
            length = func_004756D0(0.0f, 1.0f, 1.0f);
            strength = func_004756D0(0.5f, 1.0f, 1.0f);
            m.r[0] = p->fC0.r[0];
            m.r[1] = p->fC0.r[1];
            m.r[2] = p->fC0.r[2];
            vu0_store_axis(&m.r[3]);
            for (i = 0; i < 2; i++) {
                func_0046C978(p, D_00220500[i], &m.r[3]);
                m.r[3] = vu0_add_xyz(m.r[3], vu0_rotate_resident(D_002204FC[i], p->fC0.r[0], p->fC0.r[1], p->fC0.r[2]));
                for (j = 0; j < 4; j++) {
                    f32 a, b;

                    age = ratio((D_0021DDB8 + j * 5) % 20, 20.0f);
                    if (i & 1) {
                        age += half;
                        if (1.0f < age) {
                            age -= 1.0f;
                        }
                    }
                    age *= age;
                    a = (age * -0.2f + 0.25f) * side;
                    b = age * 2.5f * length + half;
                    color = func_00453C68(0xA0305070, 0x904080FF, age);
                    alpha = (s32)((f32)((u32)(color & 0xFF000000) >> 24) * strength);
                    color = (color & 0xFFFFFF) | (alpha << 24);
                    scaled.r[0] = vu0_scale_xyz(m.r[2], vu0_float_x(a));
                    scaled.r[1] = vu0_scale_xyz(m.r[1], vu0_float_x(a));
                    scaled.r[2] = vu0_scale_xyz(m.r[0], vu0_float_x(b));
                    scaled.r[3] = vu0_sub_xyz(m.r[3], scaled.r[2]);
                    func_L00_005B7820(&D_00222268, &scaled, 0x15, color, 5, 1, scroll + age + (f32)(i & 1) * half);
                }
            }
        }
    }
    if (hero->f266D != 0) {
        if (hero->f25C0 != 0) {
            func_L00_005F0630(hero->f25C0, hero->f24E0, hero->f2560, hero->f2580, hero->f25A0);
        }
        if (hero->f14->f4C(hero) == D_0021DD9C && hero->f3DA != 0) {
            s32 shade = (s32)((func_00453940(ratio(hero->f3DA * 3.1415927f, 18.0f)) * 0.5f + 0.5f) * 80.0f);

            func_0044DE80(&D_00222250, 0x47, 0x3360B, 0);
            func_0044DE80(&D_00222250, 0x42, 0x8000000044LL, 0);
            func_00449BF8(0xAA, 0, 0, shade);
            func_0044DE80(&D_00222250, 0x47, 0x5360B, 0);
        }
    }
}
