/* Not matching yet: BYTES 396/1496 (tools/try_func.py func_L01_00400840 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"

static __inline__ vu0_q max_z(vu0_q v, vu0_q s) { __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(s)); return v; }
static __inline__ vu0_q min_z(vu0_q v, vu0_q s) { __asm__("vminix.z %0, %0, %1x" : "+j"(v) : "j"(s)); return v; }
static __inline__ vu0_q sub_w(vu0_q v, vu0_q s) { __asm__("vsubx.w %0, %0, %1x" : "+j"(v) : "j"(s)); return v; }
static __inline__ vu0_q move_z(vu0_q v, vu0_q s) { __asm__("vmove.z %0, %1" : "+j"(v) : "j"(s)); return v; }

typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct { f32 f[4]; } __attribute__((aligned(16))) Quad;
typedef struct CrateStackMoby CrateStackMoby;
typedef struct CrateStackVars {
    u8 pad0[0xE0];
    u8 carry[0x40];
    vu0_q velocity;
    CrateStackMoby *above;
    CrateStackMoby *below;
    u8 pad138[4];
    s32 flags;
    f32 fe0;
    s32 last_frame;
    u8 pad148[0x28];
    vu0_q pin_pos;
    vu0_q pin_rot;
    s32 platform;
    f32 pin_height;
    u8 pad198[4];
    CrateStackMoby *follower;
} CrateStackVars;
struct CrateStackMoby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xD];
    s16 h2E;
    u8 pad30[0x37];
    u8 b67;
    u8 pad68[0x44];
    CrateStackVars *vars;
    u8 padB0[0xC];
    s16 oclass;
    u8 padBE[2];
    vu0_q mat[3];
    vu0_q rot;
};
typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x140];
    f32 f1F0;
    u8 pad1F4[0x10];
    f32 f204;
} CrateStackHero;

extern s32 D_0021DDB8;
extern CrateStackHero *D_0021E808;
extern vu0_q D_00242360[];
extern s32 func_004776D8(void *);
extern void func_L01_00400100(void *, s32, s32);
extern void func_L01_003FFC88(void *);
extern f32 func_004757A0(f32 *, f32, f32);
extern void func_L00_005ED210(void *, s32, vu0_q, void *, void *, void *);
extern s32 func_00477FE0(s32);
extern void func_L01_00599C28(void *, vu0_q, void *, void *);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);

static __inline__ s32 pick(s32 t) { s32 r = 0; if (t) r = 1; return r; }
static __inline__ s32 below(f32 a, f32 b) { s32 r = 1; if (!(a < b)) r = 0; return r; }

static __inline__ vu0_q rotate_by(vu0_q v, const vu0_q *m) {
    vu0_q result;
    __asm__("vmulax.xyzw ACC, %1, %0x" : "+j"(v) : "j"(m[0]));
    __asm__("vmadday.xyzw ACC, %1, %0y" : "+j"(v) : "j"(m[1]));
    __asm__("vmaddaz.xyzw ACC, %1, %0z" : "+j"(v) : "j"(m[2]));
    __asm__("vmaddw.xyzw %0, $vf0, %1w" : "=&j"(result) : "j"(v));
    return result;
}

static __inline__ f32 length_of(vu0_q v, Quad *saved) {
    vu0_q sum = vu0_sum_xy(vu0_square(v));
    __asm__("vsqrt Q, %0x" : : "j"(sum));
    *(vu0_q *)&saved[0] = sum;
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "+j"(sum));
    *(vu0_q *)&saved[1] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 length3(vu0_q v, Quad *saved) {
    vu0_q sum = vu0_ones();
    sum = vu0_sum_xyz(vu0_square(v), sum);
    __asm__("nop\n\tnop");
    __asm__("vsqrt Q, %0x" : : "j"(sum));
    *(vu0_q *)&saved[0] = sum;
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "+j"(sum));
    *(vu0_q *)&saved[1] = sum;
    return vu0_read_x(sum);
}

/* Updates a stack of crates from the bottom up: breaks ones that land on the hero, moves riders and drops the rest. */
void func_L01_00400840(CrateStackMoby *crate) {
    Quad to_hero;
    vu0_q w;
    Quad scratch[3];
    Quad start;
    Quad end;
    Quad floor_pos;
    vu0_q old_pos;
    vu0_q pin_pos;
    CrateStackMoby *next;
    CrateStackMoby *bottom;
    CrateStackVars *vars;
    CrateStackHero *hero;
    s32 hit;
    f32 remaining;
    f32 z;
    f32 left;
    u8 k;
    f32 zero;
    vu0_q *hit_point;

    if (crate->state == 0) {
        return;
    }
    vars = crate->vars;
    if (vars->last_frame == D_0021DDB8) {
        return;
    }
    next = crate;
    do {
        bottom = next;
        next = bottom->vars->below;
    } while (next != 0);
    next = bottom;
    zero = 0.0f;
    do {
        crate = next;
        vars = crate->vars;
        hit_point = D_00242360;
        next = vars->above;
        if (!(vars->flags & 4)) {
            vars->flags &= ~0x10;
        }
        vars->flags &= ~4;
        if (func_004776D8(crate) == 0) {
            return;
        }
        if (vars->flags & 2) {
            return;
        }
        vars->last_frame = D_0021DDB8;
        if (crate->state != 0) {
            hero = D_0021E808;
            {
                vu0_q p = crate->pos;
                vu0_q d = hero->pos;
                *(vu0_q *)&to_hero = rotate_by(vu0_sub_xyz(d, p), crate->mat);
            }
            if (fabs_asm(to_hero.f[0]) < 0.55f && fabs_asm(to_hero.f[1]) < 0.55f && to_hero.f[2] < zero) {
                if (-(hero->f1F0 + hero->f204) < to_hero.f[2]) {
                    if (crate->state == 1 || crate->state == 5) {
                        func_L01_00400100(crate, crate->oclass == 0x1F9, 0);
                        func_L01_003FFC88(crate);
                    }
                }
            }
            vars->velocity = vu0_sub_z(vars->velocity, vu0_const_x(0x3B326750));
            vars->velocity = max_z(vars->velocity, vu0_const_x(0xBE99999A));
            vars->velocity = min_z(vars->velocity, vu0_const_x(0x3E99999A));
            if (vars->platform != 0) {
                if (vars->below == 0) {
                    vars->velocity = sub_w(vars->velocity, vu0_const_x(0x3B360B61));
                    remaining = func_004757A0(&vars->pin_height, zero, fabs_asm(vec_w(vars->velocity)));
                } else {
                    vars->velocity = sub_w(vars->velocity, vu0_const_x(0x3B360B61));
                    remaining = func_004757A0(&vars->pin_height, vars->below->vars->pin_height + 1.0f, fabs_asm(vec_w(vars->velocity)));
                }
                if (remaining == zero) {
                    vars->velocity = vu0_set_w(vars->velocity, vu0_w_bits(0));
                }
                pin_pos = vu0_add_z(vars->pin_pos, vu0_load_x(vars->pin_height));
                if (crate != 0) {
                    crate->h2E = 0x7F80;
                }
                old_pos = crate->pos;
                *(vu0_q *)&scratch[0] = crate->rot;
                func_L00_005ED210(crate, vars->platform, pin_pos, &vars->pin_rot, &crate->pos, &crate->rot);
                if (*(s32 *)(func_00477FE0(vars->platform) + 0x3C) & 4) {
                    vars->pin_pos = pin_pos;
                    vars->pin_pos = vu0_sub_z(vars->pin_pos, vu0_load_x(vars->pin_height));
                }
                vars->velocity = vu0_set_w(vu0_sub_xyz(crate->pos, old_pos), vars->velocity);
                func_L01_00599C28(vars->carry, vars->velocity, &scratch[0], &crate->rot);
                if (vars->follower != 0) {
                    vars->follower->pos = crate->pos;
                }
            } else {
                if (vars->below != 0) {
                    remaining = length_of(w = vu0_sub_xyz(crate->pos, vars->below->pos), &scratch[1]);
                    if (0.707f < remaining) {
                        vars->below = 0;
                        hit = 0;
                    } else {
                        u128 p;
                        z = ((f32 *)&crate->pos)[2] + ((f32 *)&vars->velocity)[2];
                        p = *(u128 *)&vars->below->pos;
                        *(u128 *)&floor_pos = p;
                        *(vu0_q *)&floor_pos = vu0_add_z(vu0_from_quad(*(vu0_q *)&p), vu0_const_x(0x3F800000));
                        {
 s32 t = below(z, floor_pos.f[2]);
 hit = 0;
 if (t) hit = 1;
 }
                    }
                }
                if (vars->below == 0) {
                    *(vu0_q *)&start = crate->pos;
                    *(vu0_q *)&end = crate->pos;
                    *(vu0_q *)&start = vu0_add_z(*(vu0_q *)&start, vu0_float_x(vars->fe0 * 0.75f));
                    *(vu0_q *)&end = vu0_add_z(*(vu0_q *)&end, vu0_float_x(((f32 *)&vars->velocity)[2]));
                    {
 s32 r = func_00441088((vu0_q *)&start, (vu0_q *)&end, 2, 0, 0);
                    *(vu0_q *)&floor_pos = hit_point[0];
 hit = r;
 }
                }
                if (hit != 0) {
                    if (vars->flags & 0x20) {
                        if (0.008333334f < ({ vu0_q sq = vu0_square(vars->velocity); w = vu0_ones(); w = vu0_sum_xyz(sq, w); __asm__("nop\n\tnop"); __asm__("vsqrt Q, %0x" : : "j"(w)); *(vu0_q *)&scratch[0] = w; __asm__("vwaitq"); __asm__("vaddq.x %0, $vf0, Q" : "+j"(w)); *(vu0_q *)&scratch[1] = w; vu0_read_x(w); })) {
                            if (crate->oclass == 0x1F9 && crate->state == 1) {
                                k = 5;
                                crate->state = k;
                                k = 0;
                                crate->b67 = k;
                            } else if (vars->below != 0) {
                                if (vars->below->oclass == 0x1F9 && vars->below->state == 1) {
                                    k = 5;
                                    vars->below->state = k;
                                    k = 0;
                                    vars->below->b67 = k;
                                }
                            }
                        }
                    }
                    crate->pos = move_z(crate->pos, *(vu0_q *)&floor_pos);
                    vars->velocity = vu0_set_z(vars->velocity, vu0_const_x(0));
                } else {
                    vars->flags |= 4;
                    crate->pos = vu0_add_xyz(crate->pos, vars->velocity);
                }
            }
        }
    } while (next != 0);
}
