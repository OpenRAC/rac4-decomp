/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    f32 f30;
    f32 f34;
    f32 f38;
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4A;
    f32 f4C;
    f32 f50;
    s32 pad54[3];
    u32 f60;
    u32 f64;
    u32 f68;
    s32 f6C;
    s16 f70;
    s16 f72;
    f32 f74;
    s32 pad78[2];
} Trail;

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} MobyClass;

typedef struct {
    s32 timer;
    f32 damage;
    s32 f8;
    vu0_q velocity;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[3];
    MobyClass *f24;
    u8 pad28[0x98 - 0x28];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
    u8 padB0[8];
    Moby *owner;
    u8 padBC[4];
    vu0_q basis[3];
    f32 turn[2];
};

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[0x40 - 0x1C];
    vu0_q normal;
} Hit;

extern Trail D_003A6320;
extern s32 D_00222B50[2];
extern Hit D_00242340;

extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);
extern s32 func_0041B500(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_004329D8(Trail *, s32);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_004420A0(vu0_q *, s32, void *, f32);
extern s32 func_004534D0(s32 *);
extern f32 func_00453B10(f32, f32);
extern void func_0046BDD0(Moby *);
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern void func_00473A88(Moby *, s32, s32);
extern s32 func_004E1F90(s32, s32, Moby *);
extern vu0_q func_004FE0E0(vu0_q, vu0_q);
extern s32 func_L00_005A7230(vu0_q *, s32, Moby *, vu0_q *, f32);
extern void func_L01_00592CD0(void *, Moby *, s32, f32);

/* The unit vector along z. */
static __inline__ vu0_q up_axis(void) {
    vu0_q xy = vu0_pair_const_q(0, 0);
    vu0_q zw = vu0_pair_const_q(0x3F800000, 0);

    return vu0_join(xy, zw);
}

/* Scales a vector in memory. */
static __inline__ void scale_by(vu0_q *v, vu0_q factor) {
    *v = vu0_scale_xyz(*v, factor);
}

/* Adds to a vector in memory. */
static __inline__ void add_to(vu0_q *v, const vu0_q *other) {
    *v = vu0_add_xyz(*v, *other);
}

/* The length of a vector's first three lanes. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Updates a thrown bomb: it falls and bounces off the ground, and turns to its last state when it hits an object, has
   no bounces left or its time runs out; there it blows up with a trail burst, two to five thrown pieces, a burst of
   colour and damage round it. */
void func_L01_004C6050(Moby *moby) {
    Vars *vars = moby->vars;

    switch (moby->state) {
    case 3: {
        vu0_q old;
        s32 held;

        moby->turn[0] = func_00453B10(moby->turn[0], 0.06981318f);
        moby->turn[1] = func_00453B10(moby->turn[1], 0.18907733f);
        old = moby->pos;
        add_to(&moby->pos, &vars->velocity);
        vars->velocity = vu0_sub_z(vars->velocity, vu0_const_x(0x3B888889));
        held = moby->f98 != 0;
        if (moby->owner && held) {
            moby->owner->f98 = 0;
        }
        if (func_00441088(&old, &moby->pos, 0, moby, 0) || func_004420A0(&moby->pos, 0, moby, 0.5f)) {
            if (D_00242340.moby || vars->f8) {
                func_00473A88(moby, 4, -1);
            } else {
                vars->velocity = vu0_from_quad(func_004FE0E0(vars->velocity, D_00242340.normal));
                vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F19999A));
                if (length_of(vars->velocity) > 0.1f) {
                    func_004E1F90(0, 0, moby);
                }
            }
        }
        if (moby->owner && held) {
            moby->owner->f98 = moby->owner->f24->f10;
        }
        if (func_004534D0(&vars->timer)) {
            func_00473A88(moby, 4, -1);
        }
        break;
    }
    case 0:
        break;
    case 4: {
        Trail trail;
        vu0_q hit[3];
        vu0_q velocity;
        s32 count;
        s32 i;

        trail = D_003A6320;
        trail.f38 = func_004725D8(0.2f, 0.5f);
        trail.f34 = 1.0f;
        trail.f74 = 1.0f;
        trail.f20 = up_axis();
        trail.f30 = 10.0f;
        trail.f42 = 35;
        trail.f40 = 45;
        trail.f70 = 2;
        trail.f4C = 0.45f;
        trail.f4A = 15;
        trail.f48 = 40;
        trail.f3E = 10;
        trail.f3C = 15;
        trail.f50 = 1.0f;
        trail.f0 = moby->pos;
        func_004329D8(&trail, 3);
        count = func_00472590(1, 5);
        for (i = 0; i < count; i++) {
            vu0_q *v = &velocity;
            u32 basis = (u32)moby->basis;
            vu0_q a;
            vu0_q b;
            s32 mode;
            u8 *piece;

            velocity = trail.f20;
            scale_by(&velocity, vu0_lit_x(0.001388889f));
            a = *(vu0_q *)(basis + 0x20);
            velocity = vu0_scale_xyz(a, vu0_float_x(func_004725D8(1.2f, 2.8f) * 0.016666668f));
            b = *(vu0_q *)(basis + 0x10);
            velocity = vu0_scale_xyz(b, vu0_float_x(func_004725D8(2.0f, -2.0f) * 0.016666668f));
            velocity = vu0_scale_xyz(trail.f20, vu0_lit_x(0.033333335f));
            mode = func_00472560(3) ? 0 : 2;
            piece = func_00414308(&trail.f0, v, func_00472590(0x78, 0x96), mode, 0, 1);
            if (piece != NULL) {
                *(f32 *)(piece + 0x70) *= func_004725D8(0.375f, 0.625f);
            }
        }
        func_0041B500(moby->pos, 0, 15, 15, 15, 15, 30, 3, 0.4f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800,
                      0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                      *(vu0_q *)D_00222B50);
        func_L01_00592CD0(hit, moby->owner, 0x801, vars->damage);
        func_L00_005A7230(&trail.f0, 0, moby, hit, 1.0f);
        func_004E1F90(1, 0, moby);
        func_0046BDD0(moby);
        break;
    }
    }
}
