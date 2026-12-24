/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    f32 f30;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x49];
    u16 f6A;
    u8 pad6C[0xAC - 0x6C];
    Vars *fAC;
    u8 padB0[8];
    void *fB8;
    s16 fBC;
} Object;

typedef struct {
    u8 pad0[0x3F];
    u8 f3F;
} Info;

typedef struct {
    u8 pad0[0x1A];
    s16 f1A;
    u8 pad1C[0x14];
} Damage;

typedef struct {
    u8 pad0[0x18];
    Object *f18;
} Hit;

typedef struct {
    u8 pad0[0xD4];
    u8 *fD4;
} Sprites;

extern Hit D_00242340;
extern vu0_q D_00242360;
extern vu0_q D_00242380;
extern Sprites D_00298958;
extern s32 D_0021DE10;
extern s32 D_00222A9C;
extern void *func_00476690(void *);
extern void func_004742B0(void *, void *, s32, f32, vu0_q);
extern void func_004EE000(s32);
extern void func_004EE150(void);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, void *);
extern void func_00473A88(void *, s32, s32);
extern f32 func_004539F0(f32, f32);
extern f32 func_004757A0(f32 *, f32, f32);
extern void func_0046BDD0(void *);
extern void func_00472798(vu0_q *, f32, f32);
extern f32 func_00472630(f32, f32);
extern f32 func_004725D8(f32, f32);
extern u8 *func_L00_00617B48(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_004493E8(void *, void (*)(void *), void *);
extern void func_L01_004ABA18(void *);

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
    return vu0_read_x(root);
}

static __inline__ s32 is_kind(Object *o) {
    s32 r = 0;

    if (o != 0 && o->f20 != 0xFE && o->f20 != 0xFD && (o->fBC == 0x186D || o->fBC == 0x10A9)) {
        r = 1;
    }
    return r;
}

static __inline__ s32 is_open(Object *o) {
    return o->f20 == 3;
}

static __inline__ s32 other_colour(Vars *vars) {
    s32 r = 0;

    if (vu0_lane_w(vars->f0) != 0.0f) {
        r = D_0021DE10 == 1;
    }
    return r;
}

static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 mask, void *skip, Damage *damage) {
    s32 found;

    func_004EE000(-1);
    found = func_00441088(from, to, mask, skip, damage);
    if (found) {
        u8 kind = is_kind(D_00242340.f18);

        if (kind && is_open(D_00242340.f18)) {
            func_00473A88(D_00242340.f18, 4, -1);
        }
    }
    func_004EE150();
    return found;
}

/* Moves a beam: grows or fades it, finds what it hits, and spawns sparks at its end. */
void func_L01_004AB360(Object *o) {
    Damage damage;
    Vars *vars = o->fAC;
    vu0_q dir, source, point;
    f32 width;
    s32 i;

    o->f6A++;
    if (o->f6A >= 6) {
        vars->f10 = vu0_sub_w(vars->f10, vu0_const_x(0x3C75C28F));
        if (vec_w(vars->f10) <= 0.0f) {
            func_00473A88(o, 1, -1);
        }
    } else {
        vars->f10 = vu0_add_w(vars->f10, vu0_const_x(0x3C75C28F));
        vars->f10 = vu0_min_w(vars->f10, vu0_const_x(0x3ECCCCCD));
    }
    width = vec_w(vars->f10);
    switch (o->f20) {
    case 0: {
        Info *info;
        s32 flags;
        s32 found;

        point = vu0_add_xyz(vars->f10, vars->f0);
        flags = 1;
        info = func_00476690(o->fB8);
        if (info != 0 && info->f3F != 0) {
            flags = 0x800;
        }
        func_004742B0(&damage, o, flags, vars->f30, vars->f0);
        damage.f1A = o->fBC;
        found = trace(&vars->f20, &vars->f10, 0x1000, o->fB8, &damage);
        if (found) {
            vu0_q end;
            f32 z;
            vu0_q normal = D_00242380;

            if (func_004539F0(vec_z(normal), length_xy(normal)) < 0.43633232f) {
                z = vu0_lane_z(point);
                func_004757A0(&z, vu0_lane_z(D_00242360), 0.5f);
                end = vu0_set_z(point, vu0_load_x(z));
            } else {
                end = D_00242360;
            }
            vars->f10 = end;
            vars->f10 = vu0_set_w(vars->f10, vu0_w_float(width));
        } else {
            vars->f10 = point;
            vars->f10 = vu0_set_w(point, vu0_w_float(width));
        }
        break;
    }
    case 1:
        func_0046BDD0(o);
        return;
    }
    source = vars->f10;
    source = vu0_sub_z(source, vu0_float_x(vu0_load_f((f32 *)&vars->f10 + 3) * 0.5f));
    for (i = 0; i < 2; i++) {
        s32 inner = 0x202080;
        s32 outer = 0x2040DD;
        s32 life;
        u8 *p;
        u8 other = other_colour(vars);

        if (other) {
            inner = 0x208020;
            outer = 0x20DD40;
        }
        func_00472798(&dir, 0.16666667f, 0.21666668f);
        if (vec_z(dir) < 0.0f) {
            dir = vu0_scale_z(dir, vu0_lit_x(-1.0f));
        }
        life = (s32)func_00472630(2.0f, 5.0f);
        p = func_L00_00617B48(&source, &dir, 10, inner, life, 0x7F, 0x7F, 6, func_004725D8(0.6f, 1.0f) * 210000.0f, 2100.0f, 0.004055556f);
        if (p != 0) {
            p[2] = *D_00298958.fD4;
        }
        life = (s32)func_00472630(2.0f, 5.0f);
        p = func_L00_00617B48(&source, &dir, 10, outer, life, 0x30, 0x30, 0, func_004725D8(0.6f, 1.0f) * 210000.0f * 3.0f, 4200.0f, 0.004055556f);
        if (p != 0) {
            p[2] = *D_00298958.fD4;
        }
    }
    func_004493E8(&D_00222A9C, func_L01_004ABA18, o);
}
