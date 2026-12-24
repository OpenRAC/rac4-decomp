/* Not matching yet: SIZE ours 4152 / disc 4160 (tools/try_func.py func_L01_0041F948 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf6 -ffast-math -fno-strict-aliasing */
#include "common.h"
#include "vu0.h"
typedef vu0_q u128;

typedef struct {
    u8 pad00[0x10];
    vu0_q v;
    u8 pad20[4];
    s32 timer;
    f32 scale;
    s32 damageTimer;
    s32 alpha;
    u8 pad34[4];
    s32 rumble;
    s32 introTimer;
} Blast;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 flags;
    u8 pad36[0xAC - 0x36];
    Blast *vars;
    u8 padB0[0xBC - 0xB0];
    s16 cls;
} Moby;

typedef struct {
    vu0_q pos;
    u8 pad10[0x10];
    f32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    u8 pad30[0x10];
    f32 f40;
    s32 f44;
    s32 f48;
} Cam;

typedef struct {
    u8 pad00[0xA0];
    vu0_q pos;
    u8 padB0[0x2EF0 - 0xB0];
    Moby *moby;
} Player;

typedef struct {
    u8 pad00[0x5C];
    u8 *f5C;
    u8 pad60[0x184 - 0x60];
    s32 f184;
} Tex;

typedef struct {
    u8 pad00[0x30];
    Moby *owner;
    u8 pad34[0x60 - 0x34];
} Slot;

typedef struct {
    vu0_q v;
    u8 pad10[8];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad1C[4];
    s32 i20;
    u8 pad24[0xC];
} Hit;

typedef struct {
    f32 value;
} Rate;

extern Player *D_0021E808;
extern Cam D_00230280;
extern vu0_q D_002301C0;
extern Moby *D_00247800[];
extern Tex D_00298958;
extern s32 D_00222B50;
extern s32 D_002239D0;
extern Slot D_003954E0[];
extern u8 D_003A5460[];
extern s32 D_00222A98;
extern s32 D_00222A9C;
extern s32 D_00222AA4;
extern s32 D_00223B4C;
Rate D_002210E0 = { 0 };
Rate D_002210E4 = { 0 };
Rate D_002210E8 = { 0 };
Rate D_002210F4 = { 0 };
Rate D_002210F8 = { 0 };
s32 D_002210FC = 0;

extern s16 func_004EDE40(void *);
extern void func_004EDD90(void *, void *, s32);
extern s32 func_004534D0(void *);
extern void func_004493E8(void *, void (*)(void *), void *);
extern f32 func_004539F0(f32, f32);
extern f32 func_00472630(f32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_004725D8(f32, f32);
extern s32 func_00472590(s32, s32);
extern s32 func_00472560(s32);
extern f32 func_00472690(void);
extern void func_L01_005D2798(void *, vu0_q *, s32, u32, u32, f32, f32, f32, f32, s32, s32);
extern void func_004932F0(u128 *, s32, u32, s32, s32, u128, s32, f32, f32, f32);
extern void func_00494210(u128 *, s32, u32, s32, s32, f32, f32, u128 *, s32, s32, s32, s32);
extern void func_L01_004231A8(Moby *);
extern s32 func_00438D38(void *, void *);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern void func_00422A98(vu0_q *, vu0_q *, s32, s32, s32, u32, s32, s32, s32, s32, f32, f32);
extern vu0_q func_00477B90(f32);
extern u8 *func_L00_00617B48(vu0_q *, vu0_q *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_L00_005A7230(vu0_q *, s32, Moby *, s32, f32);
extern s32 func_00476690(Moby *);
extern void func_004EA1C8(vu0_q *, vu0_q *, s32);
extern s32 func_00453CB0(vu0_q *, f32);
extern void func_004742B0(Hit *, Moby *, s32, vu0_q, f32);
extern void func_00474488(Moby *, Hit *);
extern void func_0046BDD0(Moby *);

extern void func_00420CA0(void *);
extern void func_00421B00(void *);
extern void func_L01_004225A8(void *);
extern void func_00421310(void *);
extern void func_00420F68(void *);
extern void func_004212E0(void *);

static __inline__ vu0_q copy_xyz(vu0_q d, vu0_q s) {
    __asm__("vmove.xyz %0, %1" : "+j"(d) : "j"(s));
    return d;
}

static __inline__ void set_polar(vu0_q *v, f32 angle, f32 length) {
    f32 r[2];
    s32 vf15;
    vu0_q q = vu0_call_c60(angle, vf15);
    r[0] = vec_x(q);
    r[1] = vec_x(__builtin_prot3w(q));
    *v = copy_xyz(*v, vu0_pack(vu0_pair_floats(r[1] * length, r[0] * length), vu0_pair_const(0, 0)));
}

#define ratio(a, b) ({ f32 b_ = (b); (a) / b_; })

static __inline__ f32 per_frame(f32 speed) {
    f32 step = 0.016666668f;
    return speed * step;
}

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(a, b);
    vu0_q root = vu0_sqrt_slot_x(vu0_sum_slot_xyz(vu0_mul(d, d), vu0_ones(), &saved[0]), &saved[0]);
    saved[1] = root;
    return vu0_read_x(root);
}

static __inline__ vu0_q resize(vu0_q v, f32 length) {
    vu0_q out, r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits, word, acc, q;

    weight = vu0_ones();
    product = vu0_mul(v, v);
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(acc));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); r = v; __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r), "h"(q));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(v));
    }
    return out;
}
static __inline__ vu0_q resize_copy(vu0_q v, f32 length) {
    vu0_q r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits, state;

    weight = vu0_ones();
    scale = vu0_move_x(length);
    r = v;
    product = vu0_square(r);
    sum = vu0_sum_slot_xyz(product, weight, &saved[0]);
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(state) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(state));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}
static __inline__ s32 is_beyond(vu0_q a, vu0_q b, f32 limit) {
    return limit < distance(a, b);
}

/* Updates the eruption moby through its phases: gathering, burst, sparks, then growing rings that damage what they touch. */
void func_L01_0041F948(Moby *moby) {
    Blast *vars = moby->vars;

    if (func_004EDE40(0)) {
        func_004EDD90(&moby->pos, &moby->pos, 0);
    }
    if (func_004534D0(&vars->introTimer) == 0) {
        if (vars->introTimer >= 0x10) {
            D_002210F4.value += 0.8f;
            D_002210F8.value += 0.4f;
        }
        if (vars->introTimer < 0x10) {
            D_002210F4.value -= 0.5f;
            D_002210F8.value -= 0.3f;
        }
        func_004493E8(&D_00222A9C, func_00420CA0, moby);
    }
    if (moby->state == 0) {
        s32 i, j, m, n, t, k, left;
        f32 heading;
        vu0_q a, b, c, d;
        func_004534D0(&vars->timer);
        vars->scale -= 0.1f;
        if (vars->timer >= 0x5B) {
            func_004493E8(&D_00222A98, func_00421B00, moby);
            return;
        }
        func_004493E8(&D_00222A98, func_L01_004225A8, moby);
        heading = func_004539F0(vec_x(D_00230280.pos) - vec_x(moby->pos), vec_y(D_00230280.pos) - vec_y(moby->pos));
        for (i = 0; i < 50; i++) {
            f32 r, sz, len, z;
            r = func_00453B10(heading, func_00472630(0.0f, 2.268928f));
            len = per_frame(func_004725D8(18.0f, 27.0f));
            set_polar(&a, r, len);
            z = per_frame(func_004725D8(0.0f, 14.0f));
            a = vu0_set_z(a, vu0_float_x(z));
            sz = func_004725D8(0.8f, 1.2f);
            func_L01_005D2798(&moby->pos, &a, 0x1E, 0x3F8080FF, 0x8080FF, 0.04f, sz, 2.7f, 2.5f, func_00472590(25, 35), 0);
        }
        func_004932F0(&moby->pos, 0x1C, 0xBF204080, 2, 1, *(u128 *)&D_00222B50, 1, 21.0f, 0.1f, 0.0f);
        func_004932F0(&moby->pos, 0x1C, 0xBF2040A0, 2, -1, *(u128 *)&D_00222B50, 1, 15.0f, 0.1f, 0.0f);
        func_004932F0(&moby->pos, 0x1C, 0xC0FFFFFF, 2, 1, *(u128 *)&D_00222B50, 1, 10.5f, 0.1f, 0.0f);
        func_004932F0(&moby->pos, 0x1C, 0xB0FFFFFF, 2, -1, *(u128 *)&D_00222B50, 1, 7.5f, 0.1f, 0.0f);
        func_00494210(&moby->pos, 0x28, 0x46787878, 2, 2, 3.6f, 2.8f, (u128 *)&D_00222B50, 0, 2, 6, 1);
        func_00494210(&moby->pos, 0x28, 0x46787878, 2, -1, 6.8f, 2.8f, (u128 *)&D_00222B50, 1, 2, 6, 1);
        func_00494210(&moby->pos, 0x28, 0x2D787878, 2, 1, 8.0f, 6.0f, (u128 *)&D_00222B50, 1, 2, 6, 1);
        func_L01_004231A8(moby);
        {
            s32 q = (s32)(30.0f - distance(D_00230280.pos, moby->pos));
            s32 lim = q < 0x1F ? q : 0x1E;
            D_002210FC = 14 < lim ? lim : 15;
        }
        vars->rumble = func_00438D38(D_003A5460, 0);
        D_00230280.f20 = 0.4f;
        D_00230280.f40 = 0.15f;
        D_00230280.f28 = 0x19;
        D_00230280.f48 = 0x19;
        D_00230280.f2C = 0;
        for (j = 0; j < 5; j++) {
            f32 r1, r2;
            r2 = func_004725D8(0.08726646f, 0.5235988f);
            r1 = func_00453B10(heading, func_00472630(0.0f, 1.3962634f));
            b = func_004FE850(&D_002239D0, per_frame(func_004725D8(8.0f, 15.0f)), r1, r2);
            k = func_00472590(100, 130);
            func_00422A98(&moby->pos, &b, k, 3, 1, 0x80204080, 0, 1, 0x32, 0x78, 3.0f, 14.6f);
        }
        for (m = 0; m < 5; m++) {
            vu0_q jitter;
            s32 ri = (s32)func_00472630(2.0f, 6.0f);
            f32 sz, sp, ang, z;
            u8 *p;
            jitter = func_00477B90(0.2f);
            d = vu0_add_xyz(moby->pos, jitter);
            sz = func_004725D8(0.15f, 0.2f);
            sp = func_004725D8(7.0f, 10.0f);
            ang = func_00453B10(heading, func_00472630(0.0f, 1.3962634f));
            set_polar(&c, ang, per_frame(sp));
            z = per_frame(func_004725D8(0.0f, 12.0f));
            c = vu0_set_z(c, vu0_float_x(z));
            k = func_00472590(0x5A, 0x96);
            sz *= 210000.0f;
            p = func_L00_00617B48(&d, &c, k, 0x273538, ri, 0x7F, 0x7F, sz, sz, 0.0040555557f, 1);
            if (p != 0) {
                k = func_00472560(3);
                p[2] = *(u8 *)(k + D_00298958.f184 + 0xA);
                p[3] = 0x44;
            }
        }
        n = func_L00_005A7230(&moby->pos, 0, moby, 0, 13.0f);
        left = 10;
        n = n < 11 ? n : 10;
        if (n > 0) {
            Moby **list = D_00247800;
            s32 cnt = n;
            for (; cnt != 0; cnt--, list++) {
                if (func_00476690(*list) == 0 && ((*list)->flags & 0x4000) == 0) continue;
                if (*list == D_0021E808->moby) continue;
                if (8.0f < distance(moby->pos, (*list)->pos)) {
                    vu0_q v = vu0_sub_xyz((*list)->pos, moby->pos);
                    v = resize(v, per_frame(func_004725D8(20.0f, 30.0f)));
                    left--;
                }
            }
        }
        k = left + 5;
        for (t = 0; t < k; t++) {
            f32 r2, ang;
            r2 = func_004725D8(-0.34906584f, 0.2617994f);
            ang = func_00472690();
            func_004FE850(&D_002239D0, per_frame(func_004725D8(20.0f, 30.0f)), ang, r2);
        }
        moby->state = 1;
        return;
    }
    if (moby->state == 1) {
        s32 i;
        func_004534D0(&vars->timer);
        if (vars->timer >= 0x57) {
            vu0_q a, b, c;
            f32 heading;
            func_004493E8(&D_00222A98, func_00421310, moby);
                for (i = 0; i < 100; i++) {
                f32 ang;
                s32 k;
                u8 *p;
                heading = func_004539F0(vec_x(D_0021E808->pos) - vec_x(D_002301C0),
                                        vec_y(D_0021E808->pos) - vec_y(D_002301C0));
                func_00472630(1.0f, 2.0f);
                func_004EA1C8(&moby->pos, &b, 0);
                b = resize_copy(b, 0.3f);
                a = vu0_add_xyz(vars->v, b);
                ang = func_00453B10(heading, func_00472630(0.0f, -6.2831855f));
                set_polar(&c, ang, 0.25f);
                k = func_00472590(0x14, 0x28);
                p = func_L00_00617B48(&a, &c, k, 0x4080FF, func_00472590(-2, -4), 0x70, 0,
                                      168000.0f, 252000.02f, 0.0f, 0);
                if (p != 0) p[2] = *D_00298958.f5C;
            }
        } else {
            moby->state = 2;
        }
        return;
    }
    if (moby->state == 2) {
        s32 n;
        vars->scale += 0.5f;
        D_002210E4.value += 0.5f;
        D_002210E8.value += 0.7f;
        vars->scale = vars->scale < 1.6f ? vars->scale : 1.6f;
        if (func_004534D0(&vars->damageTimer) == 0) {
            vu0_q a;
            a = moby->pos;
            a = vu0_set_w(a, vu0_w_bits(0x40000000));
            if (func_00453CB0(&a, 100.0f) != -1) {
                if (func_004534D0(&D_00223B4C) == 0) func_004493E8(&D_00222AA4, func_00420F68, moby);
                D_002210E0.value += 0.8f;
                vars->alpha -= 4;
                if (vars->alpha < 0) vars->alpha = 0;
                func_004493E8(&D_00222A98, func_004212E0, moby);
                func_004493E8(&D_00222A98, func_L01_004225A8, moby);
            }
                        n = func_L00_005A7230(&moby->pos, 0, moby, 0, (1.0f - ratio(vars->damageTimer, 30.0f)) * 8.0f + 3.0f);
            if (n > 0) {
                Moby **list = D_00247800;
                s32 cnt = n;
                for (; cnt != 0; cnt--, list++) {
                    Hit hit;
                    vu0_q v, push;
                    if (func_00476690(*list) == 0 && ((*list)->flags & 0x4000) == 0) continue;
                    if (*list == D_0021E808->moby && (*list)->cls != 0x1068) continue;
                    if ((*list)->cls == 0xA5A) continue;
                    v = vu0_sub_xyz((*list)->pos, moby->pos);
                    push = vu0_copy(resize(v, 1.5f));
                    hit.v = resize_copy(hit.v, 2.0f);
                    func_004742B0(&hit, moby, 0x81800, push, 1.0f);
                    hit.v = push;
                    hit.v = vu0_set_w(hit.v, vu0_w_bits(0x45AFDF66));
                    hit.i20 = 1;
                    hit.b18 = 5;
                    hit.b19 = 3;
                    hit.h1A = (*list)->cls;
                    func_00474488(*list, &hit);
                }
            }
        } else {
            moby->state = 3;
        }
        return;
    }
    if (moby->state == 3) {
        s32 i;
        for (i = 0; i < 0x1E; i++) {
            Slot *e = &D_003954E0[i];
            if (e->owner == moby) e->owner = 0;
        }
        func_0046BDD0(moby);
    }
}
