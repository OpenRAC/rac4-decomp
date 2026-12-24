/* Not matching yet: BYTES 342/15212 (tools/try_func.py func_L01_0049E420 --diff). Not part of the build. */
/* cflags: -ffast-math @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} Shape;

typedef struct {
    s32 f0;
    Moby *f4;
} Target;

typedef struct {
    u8 pad0[4];
    Moby *f4;
    Moby *f8;
    u8 padC[0xD4];
    s32 fE0;
    s32 fE4;
    u8 padE8[0x2A];
    u8 f112;
    u8 pad113[0x45];
    f32 f158;
    u8 pad15C[0x14];
    f32 f170;
    u8 pad174[0x50];
    f32 f1C4;
    u8 pad1C8[0xC];
    s32 f1D4;
    u8 pad1D8[0x138];
    vu0_q f310;
    Moby *f320;
    u8 pad324[6];
    s16 f32A;
    u8 pad32C[2];
    s16 f32E;
    u8 pad330[0x340];
    u8 f670;
    u8 f671;
    u8 f672;
    u8 f673;
    u8 f674;
    u8 f675;
    u8 f676;
    u8 f677;
    u8 pad678[2];
    u8 f67A;
    u8 pad67B[0x27];
    s16 f6A2;
    s16 f6A4;
    s16 f6A6;
    s16 f6A8;
    s16 f6AA;
    s16 f6AC;
    s16 f6AE;
    s16 f6B0;
    u8 pad6B2[0xA];
    Target *f6BC;
    u8 pad6C0[4];
    s32 f6C4;
    Moby *f6C8;
    u8 pad6CC[0x10];
    s32 f6DC;
    vu0_q f6E0;
    union { vu0_q v; f32 f[4]; } f6F0;
    vu0_q f700;
    vu0_q f710;
    u8 pad720[0x14];
    s32 f734;
    u8 pad738[4];
    s32 f73C;
    u8 pad740[4];
    s32 f744;
    s32 f748;
    u8 pad74C[8];
    f32 f754;
    f32 f758;
    f32 f75C;
    u8 pad760[4];
    f32 f764;
    s32 f768;
} Vars;

struct Moby {
    u8 pad0[0x10];
    union { vu0_q v; f32 f[4]; } f10;
    u8 f20;
    u8 pad21[3];
    Shape *f24;
    u8 pad28[9];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0xE];
    f32 f44;
    u8 pad48[0x1F];
    u8 f67;
    u8 f68;
    u8 f69;
    u16 f6A;
    u8 pad6C[0x2C];
    s32 f98;
    u8 pad9C[0x10];
    Vars *fAC;
    u8 padB0[0xC];
    s16 fBC;
    u8 fBE;
    u8 padBF;
    vu0_q fC0;
    u8 padD0[0x30];
};

typedef struct {
    u8 pad0[0xA0];
    vu0_q fA0;
    u8 padB0[0x23C];
    Moby *f2EC;
    u8 pad2F0[0x1B0];
    s32 f4A0;
    u8 pad4A4[0x2128];
    s32 f25CC;
    u8 pad25D0[4];
    s32 f25D4;
    u8 pad25D8[0x918];
    Moby *f2EF0;
    struct { u8 pad0[0x2B0]; s32 f2B0; } *f2EF4;
} Hero;

typedef struct {
    u8 pad0[0x90];
    vu0_q f90;
    u8 padA0[0x130];
    Moby *f1D0[4];
    s32 f1E0[2];
} Squad;

typedef struct {
    f32 f0;
    s32 f4;
    u8 pad8[0x1E];
    s16 f26;
    u8 pad28[0xB0];
    f32 fD8;
    f32 fDC;
} Anim;

typedef struct {
    u8 pad0[0x30];
    vu0_q f30;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    f32 f10;
} Spot;

typedef struct {
    f32 (*f0)(Moby *);
    s32 (*f4)(Moby *, Moby *);
    Moby *(*f8)(Moby *);
    s32 (*fC)(Moby *, Moby *);
} UseHooks;

typedef struct {
    u8 pad0[0xC];
    s32 (*fC)(Moby *);
    u8 pad10[4];
    s32 (*f14)(Moby *);
    f32 (*f18)(Moby *);
    u8 pad1C[8];
    void (*f24)(Moby *, vu0_q *);
} AimHooks;

typedef struct {
    u8 pad0[0x18];
    Moby *f18;
    u8 pad1C[4];
    union { vu0_q v; f32 f[4]; } f20;
} Hit;

typedef struct {
    u16 f0;
    u8 pad2[2];
    u32 f4;
    u32 f8;
} Record;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *f1C;
} Handle;

extern Hero *D_0021E808;
extern s32 D_0021DE10;
extern s32 D_0021E824;
extern s32 D_0021E828;
extern s32 D_0021EBD8;
extern s32 D_0021DDB8;
extern u32 D_0021DA70;
extern Cuboid *D_00222DA0;
extern Moby *D_00222D14;
extern Moby *D_00247800[];
extern Hit D_00242340;
extern vu0_q D_00242360[];
extern u32 D_002239D0[1];
extern Record D_001F1400[];
extern const s32 D_003B2D30[];

extern Squad *func_0047D4E8(void);
extern Anim *func_004765F0(void *);
extern Anim *func_00476690(void *);
extern s32 func_00483340(void *);
extern s32 func_00483368(void *);
extern void func_00473A88(void *, s32, s32);
extern s32 func_00480FB8(void *, s32, void *, s32, s32, s32, f32);
extern s32 func_00481100(void *, s32, s32);
extern s32 func_00472518(void *, s32, s32);
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern void func_00488870(void *, f32, f32, f32, f32);
extern void func_004888E0(void *, f32, f32, f32, f32, f32, f32, f32);
extern void func_0047BC80(void *);
extern s32 func_0047BC10(void *);
extern s32 func_0047D278(s32);
extern s32 func_004E1F90(s32, s32, void *);
extern void func_004E1A58(void *, s32);
extern void func_004E1AE8(s32);
extern void func_004DFF28(s32 *, void *, s32);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern void func_00476F88(void *, s32, s32, s32);
extern void func_00477120(void *, s32);
extern s32 func_00510CA8(void *);
extern void *func_0046D428(s32, s32, s32);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern vu0_q func_004FE8D8(void *, f32, f32);
extern void func_00474580(void *, s32, s32, vu0_q, vu0_q, f32);
extern void func_0045D950(s32, s32, s32);
extern void func_004259B0(void *, void *, s32);
extern void func_004259C8(void *);
extern void func_00480F40(void *);
extern void func_00461240(s32);
extern Handle *func_00453EB0(s16);
extern s32 func_L00_005A7230(void *, s32, void *, s32, f32);
extern Spot *func_L00_005F1AE8(void *);
extern s32 func_L01_0043C160(void *);
extern vu0_q func_L01_0043C180(void *);
extern void func_L01_0043BA70(void *);
extern void func_L01_0043BAD0(void *);
extern vu0_q func_L01_00474688(void *);
extern void func_L01_0049B4D8(void *, vu0_q);
extern void func_L01_004A3208(void *, s32, s32, s32);
extern vu0_q func_L01_004A34C0(void *, s32);
extern void func_L01_004A36B0(void *, vu0_q);
extern void func_L01_004A37B8(void *);
extern void func_L01_004A47E8(void *, f32);
extern void func_L01_004A4B08(void *, f32);
extern s32 func_L01_004A4C48(void *);
extern void func_L01_004A6398(void *, void *);
extern s32 func_L01_004A6808(void *);
extern void func_L01_004A6908(void *);
extern void func_L01_004A7748(void *);
extern void func_L01_004A7C30(void *, s32);
extern void func_L01_004A7FF0(void *);
extern void func_L01_004A89F8(void);
extern void func_L01_004A9120(void);
extern void func_L01_004A93E8(void);
extern void func_L01_004A9428(void);
extern void func_L01_004A9550(void);
extern void func_L01_004A99A8(void);
extern void func_L01_004A9CD8(void);
extern void func_L01_004A9F50(void);
extern void func_L01_0056FC88(s16, s32);
extern s32 func_L01_00574858(void *, f32, s32, f32);
extern void func_L01_005A2388(void *, void *, s32);
extern void func_L01_005A4D00(void *, void *, s32);
extern void func_L01_005A4D30(void *, void *);
extern vu0_q func_L01_005A5440(u8);
extern s32 func_L01_005A5850(void);
extern s32 func_L01_005A5878(void *);
extern void func_L01_005A5A08(void);
extern void func_L01_005AB4A0(void *, vu0_q, f32);
extern void func_L01_005AF340(void *);
extern s32 func_L01_005B4EB0(void *, void *);
extern Moby *func_L01_006BDB98(void *);

/* Returns 1 the first time a state runs. */
static __inline__ s32 entered(Moby *m) {
    if ((m->fBE ^ 1) & 1) {
        m->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ void store_f(f32 *d, f32 v) { *d = v; }
static __inline__ f32 load_f(f32 *p) { return *p; }
static __inline__ f32 above(Moby *m, f32 h) { f32 k = h; f32 z = load_f(&m->f10.f[2]); return z + k; }
static __inline__ void store(vu0_q *d, vu0_q v) { *d = v; }
static __inline__ vu0_q add_to(vu0_q *a, vu0_q b) { return vu0_add_xyz(*a, b); }
static __inline__ vu0_q sub_from(vu0_q *a, vu0_q b) { return vu0_sub_xyz(*a, b); }
static __inline__ void set_z(vu0_q *v, f32 z) { *v = vu0_set_z(*v, vu0_float_x(z)); }
static __inline__ void set_goal(Moby *m, vu0_q p) { store(&m->fAC->f6E0, p); }
static __inline__ void set_speed(Moby *m, f32 speed) { store_f(&m->fAC->f758, speed); }
static __inline__ void set_accel(Moby *m, f32 accel) { store_f(&m->fAC->f75C, accel); }

#define is_gone(m) ((m) == 0 || (m)->f20 == 0xFE || (m)->f20 == 0xFD)

#define is_still(m) (func_004765F0(m)->fDC == 0.0f && func_004765F0(m)->fD8 == 0.0f)
#define is_ready(m) ((func_004765F0(m)->f4 & 4) && is_still(m))

/* Goes back to the state that belongs to the mode. */
static __inline__ void set_default_state(Moby *m) {
    switch (m->f69) {
    case 0:
    case 1:
        func_00473A88(m, 2, -1);
        break;
    case 2:
        func_00473A88(m, 5, -1);
        break;
    case 3:
    case 6:
        func_00473A88(m, 2, 1);
        break;
    case 4:
    case 5:
    default:
        func_00473A88(m, 2, 1);
        break;
    }
}

static __inline__ void drop_target(Moby *m, Vars *v) {
    func_L01_005A4D30(m, v->f6BC);
    v->f6BC = 0;
}

static __inline__ void cancel_target(Moby *m, Vars *v, s32 done) {
    func_L01_005A4D00(m, v->f6BC, done);
    v->f6BC = 0;
}

static __inline__ void hide_weapon(Vars *v) {
    if (v->f6C8 != 0) {
        v->f6C8->fBE &= ~4;
    }
}

/* v scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q resize(vu0_q v, f32 length) {
    vu0_q r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits, word;

    weight = vu0_ones();
    word = vu0_word(length);
    r = vu0_copy(v);
    product = vu0_square(r);
    __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[1]) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "m"(saved[1]));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); __asm__("vrsqrt Q, %1x, %2x\n\tqmfc2.ni %0, %2" : "=r"(bits) : "j"(scale), "j"(sum));
    saved[0] = sum;
    if (bits) {
        __asm__("vwaitq");
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r) : "0"(r));
    }
    return r;
}

static __inline__ f32 length_sq_xy(vu0_q d) {
    vu0_q saved[1];

    d = vu0_sum_xy(vu0_square(d));
    saved[0] = d;
    return vu0_read_x(d);
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q r = vu0_dot_xyz(a, b);

    saved[0] = r;
    return vu0_read_x(r);
}

static __inline__ f32 length_sq(vu0_q d) {
    vu0_q saved[1];
    vu0_q r = vu0_sum_xyz(vu0_square(d), vu0_ones());

    saved[0] = r;
    return vu0_read_x(r);
}

static __inline__ vu0_q max_z(vu0_q v, vu0_q z) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(z));
    return v;
}

static __inline__ vu0_q copy_xyz(vu0_q d, vu0_q s) {
    __asm__("vmove.xyz %0, %1" : "+j"(d) : "j"(s));
    return d;
}

static __inline__ vu0_q direction(f32 angle, f32 length) {
    f32 pair[2];
    vu0_q r;
    u64 zw = vu0_pair_const(0, 0);
    vu0_q sc;

    __asm__("qmtc2.ni %1, $vf15" : "=m"(pair[0]) : "r"(vu0_word(angle)) : "vf15");
    __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(sc) : "m"(pair[0]) : "vf15");
    pair[0] = vec_x(sc);
    pair[1] = vec_y(sc);
    { s32 x = vu0_bits(pair[0] * length); s32 y = vu0_bits(pair[1] * length); r = copy_xyz(r, vu0_pack(vu0_pair(y, x), zw)); }
    return r;
}

/* The heading of the cross product of a and b. */
static __inline__ f32 cross_heading(vu0_q a, vu0_q b) {
    vu0_q y = b;
    vu0_q x = b;
    s32 acc;

    __asm__("vopmula.xyz ACC, %1, %2" : "=r"(acc) : "j"(a), "j"(b));
    __asm__("vopmsub.xyz %0, %0, %1" : "+j"(y) : "j"(a), "r"(acc));
    __asm__("vopmsub.xyz %0, %0, %2" : "+j"(x) : "r"(acc), "j"(a));
    return func_004539F0(vec_x(x), vec_y(y));
}

static __inline__ void add_record(s32 record) {
    Record *base = D_001F1400;
    Record *rec = base + record;
    u32 current;

    if (rec->f0 <= 0xFFFE) rec->f0++;
    current = D_0021DA70;
    if (rec->f4 < current) rec->f4 = current;
    rec->f8 = rec->f8 | (1 << ((D_0021DE10 - 1) % 20)) | 0x80000000;
}

static __inline__ f32 max_f(f32 a, f32 b) { return a < b ? b : a; }

/* Whether the object is far from the player and in front of the camera. */
static __inline__ s32 is_left_behind(Moby *m, Squad *s) {
    s32 r = 0;

    if (length_sq_xy(vu0_sub_xyz(m->f10.v, D_0021E808->fA0)) > 144.0f) {
        if (dot(s->f90, vu0_sub_xyz(D_0021E808->fA0, m->f10.v)) > 0.0f) {
            r = 1;
        }
    }
    return r;
}

/* Per-frame update of a squad member: runs its current state, one case per state, and moves it. */
void func_L01_0049E420(Moby *m) {
    Vars *v = m->fAC;
    Squad *s = func_0047D4E8();

    switch (m->f20) {
    case 1:
        if (entered(m)) {
            set_goal(m, add_to(&m->f10.v, vu0_scale_xyz(m->fC0, vu0_const_x(0x41200000))));
            set_speed(m, 1.0f);
            func_L01_004A36B0(m, m->f10.v);
        }
        func_L01_004A37B8(m);
        if (v->f748 >= 0 && func_00472518(&D_0021E808->fA0, v->f748, 0)) {
            v->f748 = -1;
        }
        if (v->f748 < 0 && v->f671 == 0) {
            func_00473A88(m, 3, 1);
        }
        break;
    case 2:
        if (entered(m)) {
            func_00488870(m, 1.2f, 1.0f, 4.0f, 5.0f);
            func_004888E0(m, 0.019444445f, 0.019444445f, 0.12083334f, 0.5f, 0.5f, 0.5f, 0.5f);
            func_L01_004A3208(m, 2, 1, 0);
            set_speed(m, 1.0f);
        }
        v->f677 = 1;
        func_L01_004A36B0(m, v->f710);
        set_goal(m, func_L01_004A34C0(m, 1));
        if (D_0021E808->f25D4 == 0xF || D_0021E808->f25D4 == 9) {
            set_accel(m, 0.33333334f);
        } else {
            set_accel(m, 0.20833334f);
        }
        if (D_0021DE10 == 1 && D_0021E808->f2EC != 0 && D_0021E808->f2EC->fBC == 0x2643) {
            v->f158 = 0.25f;
        }
        func_L01_004A37B8(m);
        if (m->f69 == 2) {
            if (v->f675 == 0) {
                func_00473A88(m, 5, -1);
            }
        } else if (v->f671 != 0) {
            func_00473A88(m, 1, -1);
        } else if (func_004765F0(m)->f4 & 4) {
            v->f6A6 = 0;
        }
        break;
    case 11:
        if (func_L01_005A5878(m)) {
            if (v->f32E <= 0) {
                func_0047BC80(m);
            }
            v->f6DC = 600;
            func_L01_004A36B0(m, m->f10.v);
            set_accel(m, 0.125f);
            set_goal(m, func_L01_004A34C0(m, 0));
            set_speed(m, 1.0f);
            func_00473A88(m, m->f68, -1);
        } else {
            func_00473A88(m, m->f68, -1);
        }
        func_L01_004A37B8(m);
        break;
    case 3:
        if (entered(m)) {
            func_L01_004A36B0(m, m->f10.v);
            set_accel(m, 0.125f);
            set_goal(m, D_0021E808->fA0);
            set_speed(m, 1.0f);
            m->f67 = 0;
        }
        func_L01_004A37B8(m);
        if (m->f67 == 0) {
            if (is_still(m) && is_ready(m)) {
                func_00480FB8(m, 2, 0, 0, 0, 0, 0.0f);
                m->f67++;
            }
        } else if (m->f67 == 1) {
            if (func_00483340(m) != 2) {
                set_default_state(m);
            }
        }
        break;
    case 4:
        if (entered(m)) {
            func_L01_004A36B0(m, m->f10.v);
            set_accel(m, 0.125f);
            set_goal(m, add_to(&m->f10.v, vu0_sub_xyz(m->f10.v, D_0021E808->fA0)));
            set_speed(m, 1.0f);
            m->f67 = 0;
        }
        func_L01_004A37B8(m);
        if (m->f67 == 0) {
            if (is_still(m) && is_ready(m)) {
                func_00480FB8(m, 1, 0, 0, 0, 0, 0.0f);
                m->f67++;
            }
        } else if (m->f67 == 1) {
            if (func_00483340(m) != 1) {
                set_default_state(m);
            }
        }
        break;
    case 5: {
        f32 distance = length_sq_xy(vu0_sub_xyz(m->f10.v, v->f310));

        if (v->f671 != 0 || v->f675 != 0 || (func_004765F0(m)->f4 & 0x200) || (func_004765F0(m)->f4 & 0x400)) {
            func_L01_004A3208(m, 2, 1, 0);
            v->f6A6 += 30;
            func_00473A88(m, 2, -1);
        } else if (distance < 4.0f && m->f68 != 6 && v->f320->fBC != 0x213A) {
            func_L01_004A3208(m, 1, 1, 0);
            func_00473A88(m, 6, -1);
        } else if (distance < 256.0f || !func_L01_004A4C48(m) || !func_0047D278(2) || (m->f68 == 10 && v->f677 != 0)) {
            if (func_004765F0(v->f320) != 0 && v->f6AA <= 0 && func_0047D278(3) && distance < 400.0f && 64.0f < distance) {
                func_00473A88(m, 9, -1);
            } else if (v->f6C4 != 0) {
                func_L01_004A3208(m, 2, 1, 0);
                func_00473A88(m, 8, -1);
            } else {
                func_L01_004A3208(m, 2, 1, 0);
                func_00473A88(m, 7, -1);
            }
        } else {
            func_L01_004A3208(m, 7, 1, 0);
            func_00473A88(m, 10, -1);
        }
        func_L01_004A37B8(m);
        break;
    }
    case 6:
        if (entered(m)) {
            set_accel(m, 0.16666667f);
            set_speed(m, 1.0f);
        }
        func_L01_005B4EB0(m, v->f320);
        set_goal(m, v->f310);
        func_L01_004A36B0(m, add_to(&m->f10.v, resize(vu0_sub_xyz(v->f310, m->f10.v), 2.0f - v->f170)));
        func_L01_004A37B8(m);
        if (func_00483340(m) == 0) {
            if (v->f675 != 0 || (func_004765F0(m)->f4 & 0x200) || 8.0f < length_sq_xy(vu0_sub_xyz(m->f10.v, v->f310))) {
                func_00473A88(m, 5, -1);
            } else {
                func_00480FB8(m, 8, func_L01_004A9428, 0, 0, 0, 0.0f);
            }
        }
        break;
    case 7:
        if (entered(m)) {
            func_L01_004A3208(m, 2, 1, 0);
            set_accel(m, 0.125f);
            set_speed(m, 1.0f);
            v->f677 = 4;
        }
        set_goal(m, v->f310);
        func_L01_004A36B0(m, v->f710);
        func_L01_004A37B8(m);
        if (func_00483340(m) == 0) {
            if (v->f677 == 0 || v->f675 != 0 || (func_004765F0(m)->f4 & 0x200)) {
                func_00473A88(m, 5, -1);
            }
        }
        break;
    case 8: {
        s32 held = 0;

        if (v->f6BC != 0) {
            held = v->f6BC->f0 == 7;
        }
        if (entered(m)) {
            func_L01_004A3208(m, 2, 1, 0);
            set_accel(m, 0.16666667f);
            m->f67 = 1;
        }
        if (v->f6C4 == 0) {
            set_default_state(m);
            func_L01_004A37B8(m);
            break;
        }
        set_goal(m, func_L01_004A34C0(m, 1));
        func_L01_004A36B0(m, v->f710);
        if (m->f67 == 1) {
            func_L01_004A37B8(m);
            if (m->f69 == 2 && (v->f675 != 0 || (func_004765F0(m)->f4 & 0x200))) {
                set_default_state(m);
            } else if (is_ready(m) && func_00483340(m) == 0) {
                if (held) {
                    func_00480FB8(m, 14, 0, 0, 0, 0, 0.0f);
                }
                v->f6A2 = func_00472590(25, 100);
                m->f6A = 0;
                m->f67++;
            }
        } else if (m->f67 == 2) {
            func_L01_004A37B8(m);
            if (func_00483340(m) == 0) {
                m->f67++;
            }
        } else if (m->f67 == 3) {
            set_speed(m, 0.5f);
            func_L01_004A37B8(m);
            if (v->f675 != 0 && !held) {
                set_default_state(m);
            } else if (v->f6A2 == 0 && v->f320 != 0) {
                v->f677 = 4;
                m->f67++;
            }
        } else if (m->f67 == 4) {
            set_speed(m, 1.5f);
            func_L01_004A37B8(m);
            if (v->f677 == 0 && func_00483340(m) == 0) {
                set_speed(m, 0.5f);
                m->f67 = 1;
            } else if (v->f675 != 0 && !held) {
                set_default_state(m);
            }
        }
        if (held) {
            Moby *t;

v->f6AC = 60; t = v->f6BC->f4; t = &D_00222D14[t->fAC->f1D4];
            if (is_gone(t)) {
                drop_target(m, v);
                func_00473A88(m, 8, 2);
            } else {
                func_L01_005A2388(t, m, 60);
                func_L01_005A2388(m, t, 60);
            }
            v->f6A4 = 10;
            v->f673 = 7;
        }
        break;
    }
    case 9:
        if (entered(m)) {
            set_speed(m, 1.0f);
            set_accel(m, 0.125f);
            func_L01_004A36B0(m, m->f10.v);
            func_00480FB8(m, 3, func_L01_004A9F50, 0, 0, 0, 0.0f);
        }
        func_L01_004A37B8(m);
        if (func_00483340(m) == 0) {
            set_default_state(m);
        }
        break;
    case 10:
        if (entered(m)) {
            v->f677 = 2;
            v->f6A2 = 60;
            func_L01_004A36B0(m, m->f10.v);
            set_accel(m, 0.125f);
            set_speed(m, 1.0f);
        }
        set_goal(m, v->f310);
        func_L01_004A37B8(m);
        if (func_00483340(m) == 0) {
            if (v->f677 == 0 || v->f675 != 0 || m->f6A > 300) {
                set_default_state(m);
            }
        }
        break;
    case 12: {
        Target *t;

        if (v->f6BC == 0 || v->f6BC->f4 == 0 || v->f6BC->f0 != 4 || v->f6BC->f4->f20 == 0xFE || v->f6BC->f4->f20 == 0xFD) {
            cancel_target(m, v, 0);
            set_default_state(m);
            func_L01_004A37B8(m);
            break;
        }
        if (entered(m)) {
            set_accel(m, 0.20833334f);
            set_speed(m, 1.0f);
            m->f67 = 0;
            v->f67A = 0;
        }
        t = v->f6BC;
        func_L01_004A36B0(m, add_to(&t->f4->f10.v, resize(vu0_sub_xyz(v->f710, v->f6BC->f4->f10.v), 14.0f)));
        func_L01_004A37B8(m);
        if (func_00483340(m) != 0) {
            break;
        }
        set_goal(m, func_L01_004A34C0(m, 1));
        if (v->f67A != 0) {
            if (func_00476690(v->f6BC->f4)->f26 > 0) {
                func_L01_004A7C30(m, 4);
                drop_target(m, v);
                set_default_state(m);
            } else if (m->f6A > 120) {
                v->f67A = 0;
            }
        } else {
            func_00480FB8(m, 3, func_L01_004A9F50, 0, 0, 0, 0.0f);
        }
        break;
    }
    case 13: {
        Spot *spot;

        if (v->f6BC == 0 || v->f6BC->f0 != 2 || v->f6BC->f4 == 0) {
            cancel_target(m, v, 0);
            set_default_state(m);
            func_L01_004A37B8(m);
            break;
        }
        if (entered(m)) {
            set_accel(m, 0.16666667f);
            set_speed(m, 1.0f);
            func_L01_004A3208(m, 0, 1, 0);
            v->f67A = 0;
        }
        func_L01_005B4EB0(m, v->f6BC->f4);
        set_goal(m, func_L01_004A34C0(m, 1));
        spot = func_L00_005F1AE8(v->f6BC->f4);
        if (spot != 0 && spot->fC >= 0) {
            func_L01_004A36B0(m, D_00222DA0[spot->fC].f30);
        } else {
            func_L01_004A36B0(m, v->f6BC->f4->f10.v);
        }
        func_L01_004A37B8(m);
        if (is_gone(v->f6BC->f4)) {
            func_00481100(m, 6, 0);
            drop_target(m, v);
            func_00473A88(m, 2, 1);
            break;
        }
        if (func_00483340(m) == 6) {
            break;
        }
        if (v->f67A != 0) {
            func_L01_0049B4D8(v->f6BC->f4, v->f700);
            if (D_0021DE10 != 10 && D_0021DE10 != 30) {
                func_004E1F90(0x17, 0, m);
            }
            func_00473A88(m, 14, -1);
            break;
        }
        if (spot != 0 && spot->f10 > 0.0f) {
            v->f6AE = (s32)spot->f10 + 1;
            v->f6B0 = (s32)spot->f10;
        } else {
            v->f6AE = 181;
            v->f6B0 = 180;
        }
        if (func_004765F0(m)->f4 & 4) {
            vu0_q from;
            vu0_q to;
            f32 z;

            if (spot != 0 && spot->fC >= 0) {
                from = D_00222DA0[spot->fC].f30;
            } else {
                from = m->f10.v;
            }
            z = above(m, 1.0f);
            set_z(&from, z);
            to = v->f6BC->f4->f10.v;
            store(&to, vu0_add_xyz(to, vu0_sub_xyz(to, from)));
            set_z(&to, z);
            if (func_00441088(&from, &to, 0, m, 0)) {
                from = D_00242360[0];
            } else {
                from = v->f6BC->f4->f10.v;
            }
            set_z(&from, above(m, 1.0f));
            if (v->f6BC->f4->fBC == 0x26EB) {
                from = v->f6BC->f4->f10.v;
            }
            v->f700 = from;
            func_00480FB8(m, 6, func_L01_004A9120, 0, 0, 0, 0.0f);
        }
        break;
    }
    case 14:
        if (entered(m)) {
            func_L01_004A3208(m, 0, 1, 0);
            set_accel(m, 0.20833334f);
            func_L01_004A36B0(m, add_to(&m->f10.v, vu0_scale_xyz(vu0_sub_xyz(D_0021E808->fA0, m->f10.v), vu0_const_x(0x3F000000))));
            m->f67 = 1;
        }
        set_goal(m, D_0021E808->fA0);
        func_L01_004A37B8(m);
        if (m->f67 == 1 && (is_ready(m) || (func_004765F0(m)->f4 & 0x200))) {
            func_00480FB8(m, 2, 0, 0, 0, 0, 0.0f);
            m->f67++;
        }
        if (m->f67 == 2 && func_00483340(m) != 2) {
            func_L01_004A7C30(m, 2);
            v->f6BC->f4->fBE |= 4;
            drop_target(m, v);
            set_default_state(m);
        }
        break;
    case 15: {
        Target *t;

        if (v->f6BC == 0 || v->f6BC->f0 != 3 || is_gone(v->f6BC->f4) || func_004765F0(v->f6BC->f4) == 0 || (func_004765F0(v->f6BC->f4)->f4 & 0x100)) {
            drop_target(m, v);
            set_default_state(m);
            func_L01_004A37B8(m);
            break;
        }
        if (v->f6BC->f4 != 0 && v->f6BC->f4->fBC == 0x268B) {
            v->f6BC->f4->fAC->f671 = 10;
        }
        if (entered(m)) {
            func_L01_004A3208(m, 0, 1, 0);
            set_accel(m, 0.16666667f);
            set_speed(m, 1.0f);
            v->f67A = 0;
            m->f67 = 0;
        }
        func_L01_005B4EB0(m, v->f6BC->f4);
        set_goal(m, v->f6BC->f4->f10.v);
        t = v->f6BC;
        func_L01_004A36B0(m, sub_from(&t->f4->f10.v, resize(vu0_sub_xyz(t->f4->f10.v, m->f10.v), 2.0f)));
        func_L01_004A37B8(m);
        if (m->f67 == 0) {
            if (func_004765F0(m)->f4 & 4) {
                func_00480FB8(m, 6, func_L01_004A9120, 0, 0, 0, 0.0f);
                func_00476F88(v->f6BC->f4, 1, 0x80808080, 0);
                v->f6B0 = v->f6AE = 120;
                m->f67 = 1;
            }
        } else if (m->f67 == 1) {
            if (v->f73C == -1) {
                v->f73C = func_004E1F90(0x10, 4, m);
            }
            func_L01_004A6398(m, v->f6BC->f4);
            if (func_00483340(m) != 6) {
                if (v->f67A != 0) {
                    Anim *a = func_00476690(v->f6BC->f4);

                    if (a != 0 && a->f0 > 0.0f) {
                        a->f0 = (f32)a->f4;
                    }
                }
                func_L01_004A7C30(m, 3);
                drop_target(m, v);
                func_00473A88(m, 2, 1);
            }
        }
        break;
    }
    case 20: {
        vu0_q point;

        if (v->f6BC == 0 || v->f6BC->f0 != 11 || is_gone(v->f6BC->f4) || (func_00510CA8(v->f6BC->f4) == 0 && (func_004765F0(v->f6BC->f4) == 0 || (func_004765F0(v->f6BC->f4)->f4 & 0x100)))) {
            hide_weapon(v);
            drop_target(m, v);
            set_default_state(m);
            func_L01_004A37B8(m);
            break;
        }
        if (entered(m)) {
            func_L01_004A3208(m, 9, 1, 0);
            set_accel(m, 0.16666667f);
            set_speed(m, 1.0f);
            m->f67 = 0;
        }
        point = func_L01_00474688(v->f6BC->f4);
        func_L01_005B4EB0(m, v->f6BC->f4);
        set_goal(m, point);
        func_L01_004A36B0(m, vu0_sub_xyz(point, resize(vu0_sub_xyz(point, m->f10.v), 5.0f)));
        func_L01_004A37B8(m);
        if (m->f67 == 0) {
            if (v->f674 == 9 && (func_004765F0(m)->f4 & 4) && v->f6C8 != 0) {
                m->f67++;
            }
        } else if (m->f67 == 1) {
            hide_weapon(v);
            if (func_00483340(m) != 6) {
                func_00480FB8(m, 6, 0, 0, 0, 0, 0.0f);
            } else if (func_00510CA8(v->f6BC->f4) != 0 && D_0021E808->f25CC != 0x37) {
                drop_target(m, v);
                set_default_state(m);
            } else if (v->f6BC->f4->fBC == 0x268B && v->f6BC->f4->fAC->f6BC == 0) {
                drop_target(m, v);
                set_default_state(m);
            } else {
                v->f6C8->fAC->f8 = v->f6BC->f4;
                v->f6C8->fBE |= 4;
            }
        }
        break;
    }
    case 21:
        if (entered(m)) {
            func_L01_004A3208(m, 5, 1, 0);
            func_L01_004A36B0(m, m->f10.v);
            set_speed(m, 1.0f);
            set_accel(m, 0.16666667f);
            m->f67 = 0;
        }
        func_L01_004A37B8(m);
        if (m->f67 == 0) {
            if (func_00483340(m) == 0) {
                if (v->f674 != 5) {
                    func_L01_004A3208(m, 5, 1, 0);
                } else {
                    m->f67++;
                }
            }
        } else if (m->f67 == 1) {
            vu0_q center;
            vu0_q sum;
            vu0_q goal;
            s32 n;
            s32 i;
            s32 count;

            sum = vu0_zero();
            center = vu0_add_xyz(D_0021E808->fA0, vu0_scale_xyz(D_0021E808->f2EF0->fC0, vu0_const_x(0x41000000)));
            n = func_L00_005A7230(&center, 1, 0, 0, 32.0f);
            count = 0;
            for (i = 0; i < n; i++) {
                Moby *t = D_00247800[i];

                if (t == m || is_gone(t) || (t->f34 & 1) || t->fBC == 0x268B || t->fBC == 0x2069 || t->fBC == 0x23F7) {
                    continue;
                }
                if (func_0047BC10(t) & v->f32A) {
                    count++;
                    sum = vu0_add_xyz(sum, t->f10.v);
                }
            }
            if (count > 0) {
                vu0_q offset;

                sum = vu0_scale_xyz(sum, vu0_float_x(1.0f / (f32)count));
                offset = vu0_set_z(vu0_sub_xyz(sum, m->f10.v), vu0_const_x(0));
                if (length_sq_xy(offset) < 4.0f) {
                    offset = resize(vu0_copy(offset), 4.0f);
                    sum = add_to(&m->f10.v, offset);
                }
                goal = max_z(vu0_add_z(vu0_copy(sum), vu0_const_x(0x40400000)), vu0_float_x(above(m, 2.0f)));
            } else {
                drop_target(m, v);
                func_L01_004A3208(m, 2, 1, 0);
                func_00473A88(m, 2, 1);
                break;
            }
            set_goal(m, goal);
            m->f67++;
        } else if (m->f67 == 2) {
            if (is_still(m) && is_ready(m)) {
                m->f67++;
            }
        } else if (m->f67 == 3) {
            v->f677 = 1;
            if (func_00480FB8(m, 4, func_L01_004A89F8, 0, 0, 0, 0.0f)) {
                m->f67++;
            }
        } else if (m->f67 == 4) {
            if (func_00483340(m) == 0) {
                drop_target(m, v);
                func_L01_004A3208(m, 2, 1, 0);
                func_00473A88(m, 2, 1);
            }
        }
        break;
    case 16: {
        AimHooks *hooks;

        if (v->f6BC == 0 || v->f6BC->f0 != 5 || v->f6BC->f4 == 0) {
            drop_target(m, v);
            set_default_state(m);
            func_L01_004A37B8(m);
            break;
        }
        hooks = func_0046D428(v->f6BC->f4->fBC, 12, 0x28);
        if (entered(m)) {
            func_L01_004A3208(m, 8, 1, 0);
            set_speed(m, 1.0f);
            set_accel(m, 0.16666667f);
            m->f67 = 0;
            v->f6B0 = v->f6AE = 120;
        }
        func_L01_004A37B8(m);
        v->f6AC = 60;
        if (m->f67 == 0) {
            if (hooks != 0) {
                vu0_q point;

                hooks->f24(v->f6BC->f4, &point);
                func_L01_004A36B0(m, point);
                set_goal(m, v->f6BC->f4->f10.v);
            }
            if (is_ready(m) && v->f674 == 8 && v->f6C8 != 0) {
                m->f67++;
            }
        } else if (m->f67 == 1) {
            if (func_00483340(m) != 6) {
                v->f6C8->fBE &= ~4;
                if (hooks != 0 && !hooks->f14(v->f6BC->f4) && !hooks->fC(v->f6BC->f4)) {
                    func_00480FB8(m, 6, func_L01_004A93E8, 0, 1, 0, 0.0f);
                } else {
                    Moby *next = func_L01_006BDB98(v->f6BC->f4);

                    if (next == 0 || (hooks != 0 && hooks->f14(v->f6BC->f4))) {
                        func_L01_004A7C30(m, 5);
                        drop_target(m, v);
                        set_default_state(m);
                    } else {
                        v->f6BC->f4 = next;
                        m->f67 = 0;
                    }
                }
            } else {
                v->f6C8->fAC->f4 = v->f6BC->f4;
                v->f6C8->fBE |= 4;
                if (hooks != 0) {
                    if (v->f6BC != 0) {
                        f32 done = hooks->f18(v->f6BC->f4);

                        s16 total = 100;

                        v->f6B0 = total;
                        v->f6AE = total - (s32)(done * 100.0f);
                    }
                    if (hooks->f14(v->f6BC->f4) || hooks->fC(v->f6BC->f4)) {
                        func_00481100(m, 6, 0);
                    }
                }
            }
        }
        break;
    }
    case 17:
        if (v->f6BC == 0 || v->f6BC->f0 != 8 || v->f6BC->f4 == 0) {
            cancel_target(m, v, 0);
            set_default_state(m);
            func_L01_004A37B8(m);
            break;
        }
        if (entered(m)) {
            func_L01_004A3208(m, 2, 1, 0);
            set_speed(m, 1.0f);
            set_accel(m, 0.16666667f);
            func_L01_004A36B0(m, v->f6BC->f4->f10.v);
            v->f6A2 = func_00472590(40, 50);
        }
        v->f677 = 4;
        set_goal(m, func_L01_004A34C0(m, 1));
        func_L01_004A37B8(m);
        break;
    case 18: {
        UseHooks *hooks;

        if (v->f6BC == 0 || v->f6BC->f0 != 10 || v->f6BC->f4 == 0) {
            drop_target(m, v);
            set_default_state(m);
            func_L01_004A37B8(m);
            break;
        }
        if (entered(m)) {
            vu0_q ahead;
            vu0_q edge;
            vu0_q stand;
            vu0_q up;
            f32 angle;
            s32 n;
            s32 i;

            ahead = add_to(&m->f10.v, vu0_scale_xyz(m->fC0, vu0_const_x(0x3F800000)));
            angle = func_004539F0(vec_x(ahead) - vec_x(v->f6BC->f4->f10.v), vec_y(ahead) - vec_y(v->f6BC->f4->f10.v));
            angle = func_00453B10(angle, 0.052359883f);
            edge = vu0_add_xyz(direction(angle, 1.2f), v->f6BC->f4->f10.v);
            angle = func_00453B10(angle, 1.5707964f);
            up = vu0_pack(vu0_xy_zero(), vu0_zw_const(0x3F800000));
            stand = edge;
            stand = vu0_sub_xyz(stand, direction(angle, 1.0f));
            angle = cross_heading(up, vu0_sub_xyz(edge, v->f6BC->f4->f10.v));
            set_goal(m, vu0_add_xyz(stand, func_004FE8D8(D_002239D0, 2.0f, angle)));
            func_L01_004A3208(m, 1, 1, 0);
            set_speed(m, 0.0f);
            set_accel(m, 0.16666667f);
            func_L01_004A36B0(m, stand);
            v->f67A = 0;
            m->f67 = 0;
            n = func_L00_005A7230(&v->f6BC->f4->f10, 1, m, 0, 3.0f);
            for (i = 0; i < n; i++) {
                if (D_00247800[i]->fBC == 0x1099) {
                    func_00474580(D_00247800[i], 0, 0x800, D_00247800[i]->f10.v, 0, 1.0f);
                }
            }
        }
        hooks = func_0046D428(v->f6BC->f4->fBC, 5, 0x10);
        if (hooks != 0 && hooks->f8(v->f6BC->f4) != 0 && hooks->f8(v->f6BC->f4) != m) {
            drop_target(m, v);
            set_default_state(m);
            func_L01_004A37B8(m);
            break;
        }
        v->f6AC = 60;
        func_L01_005B4EB0(m, v->f6BC->f4);
        if (m->f67 == 0) {
            v->f170 = 0.1f;
            func_L01_004A37B8(m);
            if (is_ready(m) && v->f6C8 != 0 && v->f674 == 1 && v->f6C8->fBC == D_003B2D30[1] && func_00483368(m) == 0 && func_00483340(m) == 0) {
                if (hooks->f4(v->f6BC->f4, m)) {
                    func_004E1F90(0, 0, m);
                    func_00480FB8(m, 13, func_L01_004A9550, 0, 0, 0, 0.0f);
                    m->f67++;
                } else {
                    drop_target(m, v);
                    set_default_state(m);
                }
            }
            break;
        }
        if (m->f67 != 1) {
            break;
        }
        if (func_00483340(m) == 0) {
            if (v->f67A != 0) {
                func_L01_004A7C30(m, 10);
                drop_target(m, v);
                set_default_state(m);
                func_L01_004A37B8(m);
            } else {
                hooks->fC(v->f6BC->f4, m);
                m->f67 = 0;
            }
        }
        if (hooks != 0 && v->f6BC != 0) {
            f32 done = hooks->f0(v->f6BC->f4);

            s16 total = 100;

            v->f6B0 = total;
            v->f6AE = total - (s32)(done * 100.0f);
        }
        break;
    }
    case 19:
        if (v->f6BC == 0 || v->f6BC->f0 != 6 || v->f6BC->f4 == 0) {
            drop_target(m, v);
            set_default_state(m);
            func_L01_004A37B8(m);
            break;
        }
        if (entered(m)) {
            Target *t;
            vu0_q step;
            f32 distance;

            func_L01_004A3208(m, 10, 1, 0);
            distance = 2.0f;
            set_speed(m, 0.5f);
            set_accel(m, 0.16666667f);
            func_L01_004A36B0(m, v->f6BC->f4->f10.v);
            t = v->f6BC;
            step = resize(vu0_sub_xyz(func_L01_0043C180(t->f4), v->f6BC->f4->f10.v), distance);
            set_goal(m, vu0_add_xyz(t->f4->f10.v, step));
            m->f67 = 0;
            v->f6A8 = 0;
            m->f67 = 0;
        }
        func_L01_0043BA70(v->f6BC->f4);
        func_L01_004A37B8(m);
        func_L01_0043BAD0(v->f6BC->f4);
        if (m->f67 == 0) {
            if (is_ready(m) && func_00483368(m) == 0 && func_00483340(m) != 15) {
                func_0045D950(0x2924, 0x29B, 2);
                add_record(677);
                func_L01_0056FC88(0x292E, 1);
                if (v->f6C8 != 0) {
                    func_004259B0(v->f6BC->f4, v->f6C8, 0);
                } else {
                    func_004259B0(v->f6BC->f4, m, 0);
                }
                func_00480FB8(m, 6, 0, 0, 0, 0, 0.0f);
                m->f67 = 1;
            }
        } else {
            Hero *hero = D_0021E808;

            if (m->f67 < 4 && hero->f25CC >= 39 && hero->f25CC < 43 && func_L01_0043C160(v->f6BC->f4) == hero->f4A0) {
                s32 i;

                m->f67 = 4;
                for (i = 0; i < 4; i++) {
                    Moby *o = func_0047D4E8()->f1D0[i];
                    Vars *ov;

                    if (o != 0 && (ov = o->fAC, o->f20 != 0xFE) && o->f20 != 0xFD && o != m && ov->f6BC == 0 && o->f69 != 7 && o->f69 != 4 && o->f69 != 6 && o->f20 != 0x18) {
                        func_00473A88(o, 2, 1);
                    }
                }
            } else if (m->f67 == 4) {
                if (D_0021E808->f25CC < 39) {
                    m->f67 = 5;
                }
            } else if (m->f67 < 4 && (u8)is_left_behind(m, s)) {
                v->f6A8 += 2;
                if (v->f6A8 > 120) {
                    m->f67 = 2;
                }
            }
        }
        if (m->f67 == 5 || m->f67 == 2) {
            func_004259C8(v->f6BC->f4);
            drop_target(m, v);
            set_default_state(m);
        } else if (func_00483368(m) > 0) {
            func_004259C8(v->f6BC->f4);
            m->f67 = 0;
        }
        break;
    case 22:
        if (entered(m)) {
            func_L01_004A7FF0(m);
            hide_weapon(v);
            if (v->f6BC != 0) {
                if (v->f6BC->f4 != 0 && v->f6BC->f0 == 6) {
                    func_004259C8(v->f6BC->f4);
                }
                if (v->f6BC != 0) {
                    if (v->f6BC->f0 != 11) {
                        cancel_target(m, v, 1);
                    } else {
                        drop_target(m, v);
                    }
                }
            }
        }
        v->fE4 &= ~0x100;
        v->f112 = 0;
        func_00480F40(m);
        v->f112 = 5;
        v->fE4 |= 0x100;
        func_L01_004A47E8(m, 1.0f);
        if ((D_0021DDB8 & 0x3F) == (((s32)m >> 8) & 0x3F) && func_00472560(3)) {
            func_L01_004A4B08(m, func_004725D8(0.25f, 0.75f));
        }
        if (m->f6A > 3600) {
            func_00473A88(m, 23, -1);
        }
        break;
    case 23:
        if (entered(m)) {
            v->f670 = 23;
            v->f764 = m->f44;
            v->f1C4 = m->f10.f[2];
            if (v->f768 < 0) {
                v->f768 = func_L01_00574858(&m->f10, 3.0f, 0x60608080, 0.5f);
            }
            func_00476F88(m, 3, 0x80808080, 0);
            drop_target(m, v);
            func_004DFF28(&v->f734, m, 14);
        }
        if (func_L01_004A6808(m)) {
            Handle *h;

            func_L01_004A7748(m);
            if (v->f768 >= 0) {
                func_00461240(v->f768);
                v->f768 = -1;
            }
            func_00477120(m, 0);
            func_L01_004A6908(m);
            v->f670 = 0;
            h = func_00453EB0(v->f734);
            if (h != 0 && h->f1C == m && h->f10 != 0) {
                func_004E1AE8(v->f734);
                v->f734 = -1;
            }
            v->f734 = -1;
            if (v->f32E <= 0) {
                func_0047BC80(m);
            }
            func_00473A88(m, 2, 1);
        }
        break;
    case 24:
        if (entered(m)) {
            func_L01_004A3208(m, 0, 0, 0);
            set_speed(m, 1.0f);
            set_accel(m, 0.125f);
            func_L01_004A36B0(m, m->f10.v);
            v->f670 = 24;
            m->f67 = 0;
        }
        set_goal(m, D_0021E808->fA0);
        if (m->f67 == 0) {
            if ((D_0021DE10 == 13 || D_0021DE10 == 33) && D_0021EBD8 == 3) {
                vu0_q to = m->f10.v;
                vu0_q from;

                set_z(&to, max_f(load_f(&v->f6F0.f[2]) - 4.0f, 0.01f));
                from = m->f10.v;
                if (func_00441088(&from, &to, 0, m, 0)) {
                    if (D_00242340.f18 == 0 || D_00242340.f18 != D_0021E808->f2EF0) {
                        set_z(&m->f10.v, v->f754 + D_00242340.f20.f[2]);
                    }
                }
                func_L01_004A36B0(m, m->f10.v);
            }
            func_L01_004A37B8(m);
            if (m->fBE & 4) {
                func_00480FB8(m, 2, 0, 0, 0, 0, 0.0f);
                m->f67++;
            }
        } else if (m->f67 == 1) {
            func_L01_004A37B8(m);
            if (func_00483340(m) != 2) {
                if ((D_0021E824 != 0 || D_0021E828 != 1) && v->f672 < 2) {
                    v->f670 = 0;
                    m->fBE &= ~4;
                    s->f1E0[v->f672] &= 0xFFFFFFFE;
                    func_00473A88(m, 2, 1);
                } else {
                    m->f67++;
                }
            }
        } else if (m->f67 == 2) {
            if (v->f744 >= 0) {
                func_L01_004A36B0(m, D_00222DA0[v->f744].f30);
            }
            func_L01_004A37B8(m);
            if (func_004765F0(m)->f4 & 4) {
                v->fE0 |= 0xC00;
                v->f6F0.v = vu0_add_z(v->f6F0.v, vu0_const_x(0x43000000));
                m->f67++;
            }
        } else if (m->f67 == 3) {
            func_L01_005AB4A0(m, v->f6F0.v, 0.23333335f);
            if (m->f31 == 0 && length_sq(vu0_sub_xyz(m->f10.v, D_0021E808->fA0)) > 1024.0f) {
                m->f98 = 0;
                m->f31 = 0;
                m->f34 |= 3;
            }
        }
        break;
    case 25:
        if (entered(m)) {
            v->f67A = 0;
            v->f670 = 25;
            func_00480FB8(m, 16, func_L01_004A99A8, 1, 0, 0, 0.0f);
            if (v->f6BC != 0) {
                cancel_target(m, v, 0);
            }
            hide_weapon(v);
        }
        if (func_00483340(m) == 16) {
            if (v->f67A != 0) {
                m->f98 = 0;
                m->f34 = (m->f34 | 0x41) & 0xEFFF;
                func_004E1A58(m, 1);
            }
            if (D_0021E808->f2EF4 == 0 || D_0021E808->f2EF4->f2B0 == 0 || func_L01_005A5850()) {
                func_L01_005A5A08();
                { vu0_q p = func_L01_005A5440(v->f672); store(&v->f710, vu0_add_z(vu0_copy(p), vu0_const_x(0x3F800000))); }
                if (length_sq_xy(vu0_sub_xyz(D_0021E808->fA0, v->f710)) < 64.0f) {
                    m->f34 &= 0xFFBE;
                    m->f34 |= m->f24->f44 & 0x1000;
                    m->f98 = m->f24->f10;
                    func_00481100(m, 16, 0);
                    func_00480FB8(m, 17, func_L01_004A9CD8, 1, 0, 0, 0.0f);
                }
            }
        }
        if (func_00483340(m) == 0) {
            v->f670 = 0;
            func_L01_005AF340(m);
            func_L01_004A3208(m, 2, 0, 1);
            func_00473A88(m, 2, 1);
        }
        break;
    }
}
