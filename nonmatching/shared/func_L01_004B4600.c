/* Not matching yet: SIZE ours 7620 / disc 7632 (tools/try_func.py func_L01_004B4600 --diff). Not part of the build. */
/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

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
    s32 f468;
    u8 pad46C[0x485 - 0x46C];
    u8 f485;
    u8 pad486[0x590 - 0x486];
    vu0_q f590;
    vu0_q f5A0;
    u8 pad5B0[0x10];
    vu0_q f5C0;
    u8 pad5D0[0x10];
    s16 f5E0;
    s16 f5E2;
    s16 f5E4;
    s16 f5E6;
    u8 pad5E8[2];
    s16 f5EA;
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
    u8 f20;
    u8 pad21[3];
    Type5 *f24;
    u8 pad28[0x68 - 0x28];
    u8 f68;
    u8 f69;
    u8 pad6A[0x98 - 0x6A];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Type2 *fAC;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF;
    vu0_q fC0;
    vu0_q fD0;
    vu0_q fE0;
    u8 padF0[8];
    f32 fF8;
} Type1;

typedef struct {
    u8 f;
} Flag;
typedef s32 (*Callback)(void *, s32);

extern s32 func_00453508(s16 *);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00453BF8(f32, f32);
extern f32 func_0046C060(void *);
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern void func_00473A88(void *, u8, s32);
extern Type6 *func_004765F0(void *);
extern s32 func_00480F40(void *);
extern s32 func_00480FB8(void *, s32, Callback, s32, s32, f32, s32);
extern s32 func_00481100(void *, s32, s32);
extern u8 func_00483340(void *);
extern u8 func_00483368(void *);
extern vu0_q func_004FE8D8(void *, f32, f32);
extern void func_L00_0061E448(void *, vu0_q, f32, f32);
extern void func_L01_004B63D0(void *);
extern void func_L01_004B6768(void *);
extern void func_L01_004B6978(void *, s32);
extern void func_L01_004B69F8(void *);
extern void func_L01_004B6AF0(void *, s32);
extern void func_L01_004B6F50(void *);
extern void func_L01_004B6FB0(void *, vu0_q);
extern s32 func_L01_004B71E0(void *);
extern void func_L01_004B72A0(void *, s64);
extern void func_L01_004B7330(void *, f32);
extern s32 func_L01_004B73A8(void *, vu0_q, f32);
extern vu0_q func_L01_004B7610(void *);
extern void func_L01_004B76B8(void *);
extern s32 func_L01_004B7770(void *);
extern void func_L01_004B77A8(void *, s32);
extern void func_L01_004B77F8(void *);
extern void func_L01_004B78F8(void *, f32);
extern void func_L01_004B8228(void *);
extern void func_L01_00587B28(void *, s32, vu0_q *);
extern s32 func_L01_005A2F40(void *, void *);
extern vu0_q func_L01_005A8868(void *, vu0_q, f32);
extern s32 func_L01_005AB318(void *, f32);
extern s32 func_L01_005AB670(void *, s32, f32);
extern void func_L01_005ABD28(void *, f32, f32);
extern u8 func_L01_005AF470(void *);
extern void func_L01_005B4F70(void *, s32);
extern u8 func_L01_005D4E18(vu0_q, Type3 *, s32);
extern f32 func_L01_0064EEA8(f32);
extern vu0_q func_L01_0064F278(void *, void *, vu0_q, f32, f32);
extern vu0_q func_L01_0064F680(void *, void *, vu0_q, f32, f32, s32);
extern void func_L01_006518F8(vu0_q *);

extern s32 func_L01_004B8BD8(void *, s32);
extern s32 func_L01_004B8C38(void *, s32);
extern s32 func_L01_004B8C88(void *, s32);
extern s32 func_L01_004B8CF8(void *, s32);
extern s32 func_L01_004B8D90(void *, s32);
extern s32 func_L01_004B8E10(void *, s32);

extern Type7 D_L01_003AAD98[];
extern Type3 *D_L01_00297680[];
extern s32 D_002239D0[2];

static __inline__ s32 first_frame(Type1 *o) {
    if ((o->fBE ^ 1) & 1) {
        o->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ s32 first_check(Type1 *o) {
    if (!(o->fBE & 2)) {
        o->fBE |= 2;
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
    return func_004539F0(vec_x(b) - vec_x(a), vec_y(b) - vec_y(a));
}

/* Heading of a as seen from b. */
static __inline__ f32 heading_of(vu0_q a, vu0_q b) {
    return func_004539F0(vec_x(a) - vec_x(b), vec_y(a) - vec_y(b));
}

/* Heading from the object's muzzle to its aim point. */
static __inline__ f32 heading_to_aim(Type1 *o, Type2 *s) {
    f32 x, y;

    x = *(f32 *)&s->f310;
    x -= vec_x(func_L01_004B7610(o));
    y = *((f32 *)&s->f310 + 1);
    y -= vec_y(func_L01_004B7610(o));
    return func_004539F0(x, y);
}

/* Turn a vector into the object's own basis. */
static __inline__ vu0_q to_basis(Type1 *o, vu0_q *p) {
    vu0_q m[3];
    vu0_q r, v;

    m[0] = o->fC0;
    m[1] = o->fD0;
    m[2] = o->fE0;
    func_L01_006518F8(m);
    v = *p;
    __asm__("vmove.w %0, $vf0" : "=j"(r) : "m"(*p));
    __asm__("vmulax.xyz ACC, %1, %2x" : "=m"(m[0]) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyz ACC, %1, %2y" : "=m"(m[1]) : "j"(m[1]), "j"(v), "m"(m[0]));
    __asm__("vmaddz.xyz %0, %2, %3z" : "=j"(r) : "0"(r), "j"(m[2]), "j"(v), "m"(m[1]));
    return r;
}

/* Turn a vector into the object's own basis and return the squared xy distance from the object to its aim point. */
static __inline__ f32 to_basis_range(Type1 *o, Type2 *s, vu0_q *p) {
    vu0_q m[3];
    vu0_q saved[1];
    vu0_q r, v, d;

    m[0] = o->fC0;
    m[1] = o->fD0;
    m[2] = o->fE0;
    func_L01_006518F8(m);
    v = *p;
    __asm__("vmove.w %0, $vf0" : "=j"(r) : "m"(*p));
    __asm__("vmulax.xyz ACC, %1, %2x" : "=m"(m[0]) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyz ACC, %1, %2y" : "=m"(m[1]) : "j"(m[1]), "j"(v), "m"(m[0]));
    __asm__("vmaddz.xyz %0, %2, %3z" : "=j"(r) : "0"(r), "j"(m[2]), "j"(v), "m"(m[1]));
    *p = r;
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
        func_L01_00587B28(o, 0, &v); \
        v = to_basis(o, &v); \
        if (dist2_xy(s->f310, o->f10) < s->f5FC * s->f5FC * 49.0f) speed = 100.0f; \
        scale = func_L01_0064EEA8(0.6666667f); \
        s->f310 = func_L01_0064F680(o, s->f320, v, scale, speed, 3); \
    }

#define AIM_RANGE(o, s) \
    if (s->f320) { \
        vu0_q v; \
        f32 speed = 0.0f; \
        f32 scale; \
        func_L01_00587B28(o, 0, &v); \
        if (to_basis_range(o, s, &v) < s->f5FC * s->f5FC * 49.0f) speed = 100.0f; \
        scale = func_L01_0064EEA8(0.6666667f); \
        s->f310 = func_L01_0064F680(o, s->f320, v, scale, speed, 3); \
    }

static __inline__ void set_path(Type4 *p, Type3 *path, vu0_q *pos) {
    p->f10C = path;
    p->f10A = func_L01_005D4E18(*pos, path, 1);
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

#define X(v) (*(f32 *)&(v))
#define Y(v) (*((f32 *)&(v) + 1))

/* Update of an object that aims at its target and changes state by its orders. */
void func_L01_004B4600(Type1 *o)
{
    Type2 *s;

    if (!o->f69 && !o->f20) func_L01_004B63D0(o);
    func_L01_004B6768(o);
    s = o->fAC;
    switch (o->f69) {
    case 2:
        if (func_L01_005A2F40(o, &s->f310) && s->f320 && dist2_xy(s->f310, s->f590) > 49.0f)
            func_00473A88(o, 5, 4);
        break;
    case 3:
        if (first_check(o)) s->f5E2 = func_00472590(120, 240);
        if (func_L01_005A2F40(o, &s->f310) && s->f320) {
            func_00473A88(o, 6, 4);
        } else if (func_00453508(&s->f5E2)) {
            func_00473A88(o, 3, 2);
        }
        break;
    case 4:
        if (!func_L01_005A2F40(o, &s->f310) || !s->f320) {
            if (s->f83) {
                s->fBC = 0;
                func_00481100(o, s->f83, 0);
            }
            func_00473A88(o, 4, 3);
        }
        break;
    case 6:
        if (func_L01_005A2F40(o, &s->f310) && s->f320) {
            if (!s->f485 && s->f468 != -1)
                func_00473A88(o, 0x15, 8);
            else
                func_00473A88(o, 0x17, 8);
        }
        break;
    case 7:
        if (first_check(o)) {
            func_00480FB8(o, 9, 0, 0, 0, 0.0f, 0);
            s->f5E2 = func_00472590(120, 240);
        }
        if (func_L01_005A2F40(o, &s->f310) && s->f320) {
            func_00473A88(o, 0x17, 8);
        } else if (func_00453508(&s->f5E2)) {
            func_00473A88(o, 0x12, 6);
        }
        break;
    case 8:
        if (!func_L01_005A2F40(o, &s->f310) || !s->f320) {
            if (s->f83) {
                s->fBC = 0;
                func_00481100(o, s->f83, 0);
            }
            func_00473A88(o, 0x16, 7);
        }
        break;
    case 5:
    case 9:
    case 10:
        break;
    }

    switch (o->f20) {
    case 2:
    case 4:
    case 14:
    case 37:
        break;
    case 3:
        if (first_frame(o)) {
            func_00480FB8(o, 2, func_L01_004B8BD8, 1, 0, 0.0f, 0);
            s->f5EC = 1.0f;
        }
        if (s->f5EC > 0.0f) {
            s->f5EC -= 0.03f;
            if (s->f5EC <= 0.0f) s->f5EC = 0.0f;
            func_L01_004B7330(o, s->f5EC);
        }
        break;
    case 5:
        if (first_frame(o)) {
            func_00480FB8(o, 1, func_L01_004B8C38, 1, 0, 0.0f, 0);
            o->f98 = o->f24->f10;
            s->f5EC = 0.0f;
        }
        if (s->f5EC < 1.0f) {
            s->f5EC += 0.01f;
            if (s->f5EC >= 1.0f) s->f5EC = 1.0f;
            func_L01_004B7330(o, s->f5EC);
        }
        break;
    case 6: {
        f32 h;
        Flag ok;

        if (first_frame(o)) {
            f32 angle;
            vu0_q offset;
            f32 length;

            if (s->f5EA == -1) s->f5EA = func_L01_004B71E0(o);
            length = func_004725D8(D_L01_003AAD98[s->f5EA].f0, D_L01_003AAD98[s->f5EA].f4);
            angle = heading_of(s->f590, s->f310);
            angle = func_00453B10(angle, func_004725D8(-0.7853982f, 0.7853982f));
            offset = func_004FE8D8(D_002239D0, length * s->f5F8, angle);
            s->f5A0 = vu0_add_xyz(s->f590, offset);
        }
        if (s->f5EA == -1 || s->f5EA == 3)
            h = heading_of(s->f590, s->f5A0);
        else
            h = heading_to_aim(o, s);
        ok.f = 0;
        if (func_L01_004B73A8(o, s->f5A0, h)) ok.f = s->f5E4 == 0;
        if (ok.f) func_L01_004B72A0(o, s->f5EA);
        break;
    }
    case 7:
        AIM(o, s)
        if (first_frame(o)) func_00480FB8(o, 4, func_L01_004B8C88, 0, 0, 0.0f, 0);
        func_L01_004B73A8(o, s->f5A0,
            heading_to_aim(o, s));
        break;
    case 8:
        AIM_RANGE(o, s)
        if (first_frame(o)) s->f5E0 = 30;
        func_L01_004B73A8(o, s->f5A0,
            heading_to_aim(o, s));
        if (func_00453508(&s->f5E0)) func_00473A88(o, 9, -1);
        break;
    case 9: {
        vu0_q pos;

        AIM_RANGE(o, s)
        if (first_frame(o)) {
            s->f5E6 = 3;
            func_00480FB8(o, 5, func_L01_004B8CF8, 0, 0, 0.0f, 0);
            func_L01_005B4F70(o, 1);
        }
        pos = func_L01_004B7610(o);
        func_L01_004B73A8(o, pos, heading(pos, s->f310));
        break;
    }
    case 10: {
        vu0_q pos = func_L01_004B7610(o);

        func_L01_004B73A8(o, pos, heading(pos, s->f310));
        if (first_frame(o)) func_00480FB8(o, 10, func_L01_004B8D90, 0, 0, 0.0f, 0);
        break;
    }
    case 11: {
        vu0_q pos;

        if (first_frame(o)) func_L01_004B77F8(o);
        pos = func_L01_004B7610(o);
        func_L01_004B73A8(o, pos, heading(pos, s->f5C0));
        func_L01_004B78F8(o, 1.0f - s->f5E0 / 30.0f);
        if (func_00453508(&s->f5E0)) func_00473A88(o, 12, -1);
        break;
    }
    case 12: {
        vu0_q pos;

        if (first_frame(o)) {
            func_00480FB8(o, 12, 0, 0, 0, 0.0f, 0);
            s->f5EC = 0.0f;
            s->f5E0 = 300;
        }
        pos = func_L01_004B7610(o);
        func_L01_004B73A8(o, pos, heading(pos, s->f5C0));
        func_L01_004B78F8(o, 1.0f);
        if (func_00453508(&s->f5E0) || dot_xyz(vu0_sub_xyz(s->f310, o->f10), o->fC0) < 0.0f)
            func_00473A88(o, 13, -1);
        break;
    }
    case 13:
        if (first_frame(o)) func_00480FB8(o, 14, 0, 0, 0, 0.0f, 0);
        if (func_00483340(o) != 14) func_L01_004B6F50(o);
        break;
    case 15:
        if (first_frame(o)) {
            func_00480FB8(o, 7, func_L01_004B8E10, 1, 0, 4.5f, 0);
            func_L01_005ABD28(o, 0.13333334f, 0.20000002f);
            func_L01_004B76B8(o);
        }
        break;
    case 16:
        if (first_check(o)) {
            s->f5E4 = 0;
            s->f5EA = -1;
        }
        if (!func_00483368(o)) func_00473A88(o, 6, 4);
        func_L01_004B73A8(o, func_L01_004B7610(o), o->fF8);
        break;
    case 17:
        if (first_frame(o)) {
            func_L01_004B6AF0(o, 0);
            return;
        }
        break;
    case 18:
        if (first_frame(o)) s->f5E0 = func_00472590(120, 300);
        func_L01_005AB318(o, o->fF8);
        if (func_00453508(&s->f5E0)) func_00473A88(o, 0x13, -1);
        break;
    case 19:
        if (first_frame(o)) s->f5A0 = func_L01_005A8868(o, s->f590, 8.0f);
        func_L00_0061E448(o, s->f5A0, 0.10000001f, heading(o->f10, s->f5A0));
        if ((func_004765F0(o)->f4 & 4) || (func_004765F0(o)->f4 & 0x200) || (func_004765F0(o)->f4 & 0x400)) {
            if (func_00472560(4))
                func_00473A88(o, 0x12, -1);
            else
                func_00473A88(o, 0x14, -1);
        }
        break;
    case 20:
        if (first_frame(o)) func_00480FB8(o, 8, 0, 0, 0, 0.0f, 0);
        if (func_00483340(o) != 8) func_00473A88(o, 0x12, -1);
    case 21:
        if (first_frame(o)) {
            if (s->f468 >= 0) set_path(&((Type8 *)s)->f50, D_L01_00297680[s->f468], &o->f10);
        }
        if (func_L01_005AB670(o, s->f468, 0.16666667f) || dist2_xy(s->f310, o->f10) < 36.0f) {
            s->f485 = 1;
            func_00473A88(o, 0x17, 8);
        }
        break;
    case 22:
        func_L01_005AB318(o, o->fF8);
        break;
    case 23:
        if (first_frame(o)) s->f612 = func_L01_004B7770(o);
        func_L01_005AB318(o, heading_of(s->f310, o->f10));
        if (!s->f5E4) func_L01_004B77A8(o, s->f612);
        break;
    case 24:
        if (first_frame(o)) {
            vu0_q offset;
            f32 length = func_004725D8(0.0f, 5.0f) + 20.0f;
            f32 angle = heading_of(o->f10, s->f310);

            angle = func_00453B10(angle, func_004725D8(-0.7853982f, 0.7853982f));
            offset = func_004FE8D8(D_002239D0, length, angle);
            s->f5A0 = vu0_add_xyz(s->f310, offset);
        }
        func_L00_0061E448(o, s->f5A0, 0.10000001f, heading(o->f10, s->f310));
        if ((func_004765F0(o)->f4 & 4) || (func_004765F0(o)->f4 & 0x200)) func_00473A88(o, 0x19, -1);
        break;
    case 25:
        if (s->f320) {
            vu0_q v;
            f32 scale;

            func_L01_00587B28(o, 0, &v);
            v = to_basis(o, &v);
            scale = func_L01_0064EEA8(0.6666667f);
            s->f310 = func_L01_0064F278(o, s->f320, v, scale, 0.0f);
        }
        if (first_frame(o)) func_00480FB8(o, 4, func_L01_004B8C88, 0, 0, 0.0f, 0);
        func_L01_004B6FB0(o, s->f310);
        func_L01_005AB318(o, o->fF8);
        break;
    case 26:
        AIM_RANGE(o, s)
        if (first_frame(o)) s->f5E0 = 30;
        func_L01_004B6FB0(o, s->f310);
        func_L01_005AB318(o, o->fF8);
        if (func_00453508(&s->f5E0)) {
            func_00473A88(o, 0x1B, -1);
        } else if (dist2_xy(s->f310, o->f10) < 36.0f) {
            func_00473A88(o, 0x22, -1);
        }
        break;
    case 27:
        AIM_RANGE(o, s)
        if (first_frame(o)) {
            s->f5E6 = 3;
            func_L01_005B4F70(o, 0);
            func_00480FB8(o, 5, func_L01_004B8CF8, 0, 0, 0.0f, 0);
        }
        func_L01_004B6FB0(o, s->f310);
        func_L01_005AB318(o, o->fF8);
        break;
    case 28:
        if (first_frame(o)) {
            vu0_q offset;
            f32 length = func_004725D8(0.0f, 3.0f) + 15.0f;
            f32 angle = heading_of(o->f10, s->f310);

            angle = func_00453B10(angle, func_004725D8(-0.5235988f, 0.5235988f));
            offset = func_004FE8D8(D_002239D0, length, angle);
            s->f5A0 = vu0_add_xyz(s->f310, offset);
        }
        func_L00_0061E448(o, s->f5A0, 0.10000001f, heading(o->f10, s->f310));
        if ((func_004765F0(o)->f4 & 4) || (func_004765F0(o)->f4 & 0x200)) func_00473A88(o, 0x1D, -1);
        break;
    case 29:
        func_L01_004B6FB0(o, s->f310);
        func_L01_005AB318(o, o->fF8);
        if (first_frame(o)) func_00480FB8(o, 10, func_L01_004B8D90, 0, 0, 0.0f, 0);
        break;
    case 30:
        if (first_frame(o)) func_L01_004B77F8(o);
        func_L01_004B6FB0(o, s->f5C0);
        func_L01_005AB318(o, o->fF8);
        func_L01_004B78F8(o, 1.0f - s->f5E0 / 30.0f);
        if (func_00453508(&s->f5E0)) func_00473A88(o, 0x1F, -1);
        break;
    case 31:
        if (first_frame(o)) {
            func_00480FB8(o, 12, 0, 0, 0, 0.0f, 0);
            if (o->f68 != 0x20) {
                s->f5EC = 0.0f;
                s->f5E0 = 300;
            }
        }
        func_L01_005AB318(o, o->fF8);
        func_L01_004B6FB0(o, s->f5C0);
        func_L01_004B78F8(o, 1.0f);
        if (func_00453508(&s->f5E0)) {
            func_00473A88(o, 0x21, -1);
        } else {
            vu0_q pos = o->f10;
            Flag ok;

            ok.f = 0;
            if (dist2_xy(s->f310, pos) < 64.0f || func_00453BF8(o->fF8, heading(pos, s->f310)) > 1.0471976f) ok.f = 1;
            if (ok.f) func_00473A88(o, 0x20, -1);
        }
        break;
    case 32: {
        vu0_q pos;
        vu0_q dest;

        if (first_frame(o)) func_00480FB8(o, 13, 0, 0, 0, 0.0f, 0);
        pos = s->f310;
        dest = pos;
        dest = vu0_add_xyz(dest, resize_xy(vu0_sub_xyz(o->f10, pos), 15.0f));
        func_L00_0061E448(o, dest, 0.16666667f, heading_of(pos, o->f10));
        func_L01_004B6FB0(o, s->f5C0);
        func_L01_004B78F8(o, 1.0f);
        if (func_00453508(&s->f5E0)) {
            func_00473A88(o, 0x21, -1);
        } else {
            Flag ok;

            ok.f = 0;
            pos = o->f10;
            if (dist2_xy(s->f310, pos) > 144.0f && func_00453BF8(o->fF8, heading(pos, s->f310)) < 0.5235988f) ok.f = 1;
            if (ok.f) {
                func_00473A88(o, 0x1F, -1);
            } else if (dist2_xy(s->f310, o->f10) < 36.0f) {
                func_00473A88(o, 0x22, -1);
            }
        }
        break;
    }
    case 33:
        if (first_frame(o)) func_00480FB8(o, 14, 0, 0, 0, 0.0f, 0);
        if (func_00483340(o) != 14) func_L01_004B6F50(o);
        break;
    case 34:
        if (first_frame(o)) func_00480FB8(o, 15, 0, 0, 0, 0.0f, 0);
        if (func_L01_005AF470(o) == 15) {
            f32 frame = func_0046C060(o);

            if (frame >= 16.0f && frame <= 20.0f) func_L01_004B8228(o);
        }
        func_L01_005AB318(o, o->fF8);
        if (func_00483340(o) != 15) func_L01_004B6F50(o);
        break;
    case 35:
        if (first_check(o)) s->f5E4 = 0;
        if (!func_00483368(o)) func_00473A88(o, 0x12, 6);
        func_00480F40(o);
        break;
    case 36:
        if (first_frame(o)) func_L01_004B6AF0(o, 0);
        break;
    }
    func_L01_004B6978(o, 1);
    func_L01_004B69F8(o);
}
