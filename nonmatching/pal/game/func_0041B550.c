/* cflags: @stackargs @divpad -mvu0-use-vf0-vf4 -fno-expensive-optimizations */
/* PAL near miss. BYTES 3/1528 (2 words differ).
 * Check: python3 tools/check_func.py --version pal func_0041B550 nonmatching/pal/game/func_0041B550.c --diff */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"

typedef struct {
    f32 f0, f4, f8, fC;
    s16 h10, h12, h14, h16, h18, h1A, h1C, h1E;
    s32 w20, w24, w28, w2C;
    s16 h30, h32, pad34, h36;
    s32 w38;
    s16 h3C, h3E;
    s32 w40, w44, w48, w4C, w50, w54, w58, w5C, w60, w64;
    f32 f68, f6C;
    void *w70;
    s32 w74;
    u8 pad78[8];
    vu0_q f80, f90;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xF];
    u8 b30;
    u8 pad31;
    u16 h32;
    u8 pad34[0x78];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q m[3];
    u8 padF0[8];
    f32 fF8;
} Moby;

typedef struct {
    vu0_q pos;
    u8 pad10[0x380];
    u8 pad390[0xE0];
} Camera;

extern s32 D_0021DE24;
extern s32 D_00221388;
extern Camera D_00229D80[];
extern Camera D_0022A110[];
extern vu0_q D_00239880[];
extern Moby *func_0046C1F0(s32, s32);
extern f32 func_00472F70(void);
extern vu0_q func_0047B5F8(vu0_q, s32);
extern void func_00478E90(Moby *, s32, vu0_q *, vu0_q *);
extern s32 func_004535C0(void *, vu0_q *, f32, f32);
extern void func_0043DF68(s32, f32, vu0_q, s32, f32, f32);
extern f32 func_00454170(f32);
extern s32 func_004426C8(vu0_q *, s32, s32, f32);
extern void func_00473078(vu0_q *, f32, f32);
extern void func_0041BB50(Moby *, vu0_q *, vu0_q *, f32);

/* A vector scaled to length 1. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    r = v;
    vu0_normalize(&r);
    return r;
}

static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

static __inline__ vu0_q one_w(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}
static __inline__ void set_one(vu0_q *v) { *v = one_w(*v); }

/* The way from one point to another. */
static __inline__ vu0_q way_to(const vu0_q *here, const vu0_q *there) {
    return vu0_sub_xyz(*there, *here);
}
static __inline__ vu0_q way_to2(const vu0_q *there, const vu0_q *here) {
    return vu0_sub_xyz(*there, *here);
}
static __inline__ vu0_q way_to3(const Moby *moby, const vu0_q *there) {
    vu0_q here = moby->pos;
    return vu0_sub_xyz(*there, here);
}
static __inline__ vu0_q way_to4(const Moby *moby) {
    vu0_q here = moby->pos;
    return vu0_sub_xyz(D_00229D80[D_0021DE24].pos, here);
}

/* The axes of an object from its front and an up direction. */
static __inline__ void look(vu0_q *axes, vu0_q front, vu0_q up) {
    vu0_q side = unit_of(cross(up, front));

    axes[0] = front;
    axes[1] = side;
    axes[2] = cross(front, side);
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum;
    s32 acc;

    sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Makes a color opaque that has no alpha. */
static __inline__ void make_opaque(Vars *vars) {
    if ((vars->w60 & 0xFF000000) == 0) {
        vars->w60 |= 0x80000000;
    }
}

/* The object that an effect belongs to: the given owner, or the effect itself. */
static __inline__ void *owner_of(void **owner, Moby *moby) {
    return *owner ? *owner : moby;
}

Moby *func_0041B550(vu0_q pos, f32 scale, f32 light, s32 shake, s32 count0, s32 count1, s32 count2, s32 count3, s16 count4, s16 count5, f32 damage, f32 radius, s16 ring, s16 dome, s16 flash, s16 beam, s16 burst, s16 sparks, s32 flags, s32 platform, s32 color0, s32 color1, s32 color2, s32 color3, s32 color4, s32 color5, s32 color6, s32 color7, s32 color8, s16 variant, void *owner, s32 source, vu0_q drift) STACK_ARGS;

/* Spawns an explosion at a point and its first burst of effects. The arguments give particle counts, colors, damage and
 * which extras to show; near and in view it can also shake the camera. Returns the object, or 0 if none was free. */
Moby *func_0041B550(vu0_q pos, f32 scale, f32 light, s32 shake, s32 count0, s32 count1, s32 count2, s32 count3, s16 count4,
                    s16 count5, f32 damage, f32 radius, s16 ring, s16 dome, s16 flash, s16 beam, s16 burst, s16 sparks,
                    s32 flags, s32 platform, s32 color0, s32 color1, s32 color2, s32 color3, s32 color4, s32 color5,
                    s32 color6, s32 color7, s32 color8, s16 variant, void *owner, s32 source, vu0_q drift) {
    Moby *moby;
    Vars *vars;
    vu0_q up, front, above;
    s32 visible;

    moby = func_0046C1F0(0x13A1, 0xA0);
    if (moby != 0) {
        moby->state = 0;
        moby->b30 = 0xFF;
        moby->h32 = 0xFF;
        moby->pos = pos;
        vars = moby->vars;
        moby->pos = one_w(moby->pos);
        *(f32 *)((u8 *)moby + 0xF8) = func_00472F70();
        front = vu0_sub_xyz(D_00229D80[D_0021DE24].pos, moby->pos);
        front = unit_of(front);
        above = func_0047B5F8(moby->pos, 1);
        up = above;
        look(moby->m, front, above);
        vars->w20 = count0;
        vars->w24 = count1;
        vars->w28 = count2;
        vars->w2C = count3;
        vars->h32 = count4;
        vars->h1C = dome;
        vars->fC = scale;
        vars->h30 = count5;
        vars->w70 = owner_of(&owner, moby);
        vars->w74 = source;
        vars->h12 = vars->h10 = 50;
        vars->f0 = scale * 2.0f;
        vars->f4 = scale * 4.0f;
        vars->w38 = platform;
        vars->h1A = flash;
        vars->h1E = beam;
        vars->h18 = ring;
        vars->h16 = burst;
        vars->h3C = sparks;
        vars->h3E = 7;
        vars->w40 = color0;
        vars->w44 = color1;
        vars->w48 = color2;
        vars->w4C = color3;
        vars->w50 = color4;
        vars->w54 = color5;
        vars->w58 = color6;
        vars->w5C = color7;
        vars->w60 = color8;
        vars->f6C = damage;
        vars->f68 = radius;
        vars->w64 = flags;
        vars->h36 = variant;
        if (platform != 0) {
            func_00478E90(moby, platform, &moby->pos, &drift);
        }
        visible = func_004535C0(&D_00221388, &moby->pos, 128.0f, scale * 3.0f);
        if (visible != -1) {
            vars->h14 = 8;
            vars->f8 = 0.125f;
            if (shake != 0) {
                func_0043DF68(0x21, 0.075f, moby->pos, 0, 40.0f, 48.0f);
            }
            if (visible == 0) {
                vars->h1A = 0;
            }
            if (vars->h18 != 0) {
                vu0_q away = vu0_sub_xyz(moby->pos, D_00229D80[D_0021DE24].pos);
                f32 angle;

                away = unit_of(away);
                angle = 1.5707964f - func_00454170(dot(away, D_0022A110[D_0021DE24].pos));

                vars->h18 = 0;
                if (angle < 0.4537856f) {
                    vars->h18 = 1;
                }
            }
        } else {
            vars->h14 = 0;
            vars->h18 = 0;
        }
        if (vars->h16 != 0) {
            f32 one = 1.0f;

            if (func_004426C8(&moby->pos, 0x1004, 0, one)) {
                vars->f80 = D_00239880[0];
                vars->f80 = unit_of(vars->f80);
            } else {
                func_00473078(&vars->f80, one, 1.0f);
            }
            make_opaque(vars);
        }
        if (vars->h3C != 0) {
            func_00473078(&vars->f90, 1.0f, 1.0f);
            make_opaque(vars);
        }
        func_0041BB50(moby, &up, &drift, light);
    }
    return moby;
}
