/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Hero Hero;

typedef struct {
    s32 f0;
    s32 f4;
    struct Moby *f8;
    struct Moby *fC;
    s32 f10;
    f32 f14;
    s32 f18;
    Hero *f1C;
} Vars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0xF];
    u64 f30;
    u8 pad38[0x74];
    Vars *fAC;
    u8 padB0[0xC];
    s16 fBC;
    u8 padBE[2];
    vu0_q fC0[3];
    f32 fF0[3];
} Moby;

struct Hero {
    u8 pad0[0xF0];
    vu0_q fF0;
    u8 pad100[0x150];
    vu0_q f250;
    u8 pad260[0x2C90];
    Moby *f2EF0;
    u8 pad2EF4[0x1C];
    s32 f2F10;
};

typedef struct {
    vu0_q f0;
    u8 pad10[8];
    u8 f18;
    u8 f19;
    u16 f1A;
    u8 pad1C[4];
    s32 f20;
    u8 pad24[0xC];
} Damage;

typedef struct {
    vu0_q f0;
    vu0_q f10;
} Light;

typedef struct {
    vu0_q start;
    vu0_q end;
} Shape;

typedef struct {
    u8 pad0[0xD4];
    u8 *fD4;
} TextureTable;

extern s32 D_002211C0[2];
extern s32 D_0022131C;
extern s32 D_002215D0;
extern s32 D_00222110[2];
extern vu0_q camera_position;
extern vu0_q D_00239860;
extern Moby *found_mobys[];
extern Light point_lights[];
extern TextureTable D_00270A18;

extern void func_004285C8(Moby *);
extern void func_00428690(Moby *);
extern void func_00428850(Moby *);
extern void func_004289B8(Moby *);
extern void func_00428D40(Moby *);
extern void func_00428F68(void *);
extern void func_004290A0(Moby *, vu0_q *, s32);
extern void func_00429210(Moby *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_00444060(vu0_q *, f32, s32, Moby *, s32);
extern void func_00449A28(void *, void (*)(void *), void *);
extern s32 func_00453CE8(s32 *);
extern f32 math_cos(f32);
extern f32 func_00454328(f32, f32);
extern f32 func_00454370(f32, f32);
extern void func_00461A80(s32);
extern void func_0046C6B0(void *);
extern s32 func_0046CE70(void *, s32);
extern void *func_0046DD08(s32, s32, s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F10(f32, f32);
extern f32 func_00472F70(void);
extern void func_00473078(vu0_q *, f32, f32);
extern f32 func_004743C0(f32);
extern void func_00474B88(void *, void *, s32, vu0_q, f32);
extern void moby_damage_queue(Moby *, Damage *);
extern vu0_q func_004784B8(f32);
extern u32 func_0048ABD8(void *, s32, s32, s32, u32);
extern u8 *func_00495140(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);

/* Turns the moby by its three angles. */
static __inline__ void euler_basis(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->fC0[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    moby->fC0[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    moby->fC0[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ vu0_q with_w_one(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

static __inline__ void add_to(vu0_q *v, vu0_q other) {
    *v = vu0_add_xyz(*v, other);
}

/* The way from a point to the camera. */
static __inline__ vu0_q to_camera(vu0_q from) {
    return vu0_sub_xyz(camera_position, from);
}

static __inline__ void copy(vu0_q *out, vu0_q v) {
    *out = v;
}

/* Updates the burst of light around a hero: arcs and rising rings while it charges, a blow to everything near, then
 * falling sparks until all are gone, when it removes itself with its two shells and its light. The first vector of the
 * damage record is read before it is set, as on the disc: it is made unit length and handed on. */
void func_00427880(Moby *moby) {
    Vars *vars = moby->fAC;
    f32 pulse;

    moby->f10 = vars->f1C->f2EF0->f10;
    switch (moby->f20) {
    case 0:
        moby->f20 = 1;
        vars->f4 = 50;
        vars->f14 = 0.0f;
        func_0048ABD8(&D_002215D0, 6, 6, 0, 0);
    case 1:
        moby->f20 = 2;
    case 2:
        vars->f14 = func_004743C0(1.0f - (f32)vars->f4 / 50.0f) * 15.0f;
        if (vars->f18 == 0) {
            vu0_q point;
            f32 a = func_00472F70();
            f32 b = func_00472F70();

            copy(&point, func_004FF8C0(&D_00222110, vars->f14, a, b));
            add_to(&point, vars->f1C->fF0);
            if (coll_test_line(&vars->f1C->fF0, &point, 0, vars->f1C->f2EF0, 0)) {
                point = D_00239860;
            }
            func_004290A0(moby, &point, 2);
        }
        if (vars->f4 < 8 && (vars->f4 & 7) == 0) {
            func_00428850(moby);
        }
        if (func_00453CE8(&vars->f4)) {
            vars->f4 = 100;
            moby->f20 = 3;
            if (vars->f18 == 0) {
                s32 count = func_00444060(&vars->f1C->fF0, 12.5f, 0, moby, 0);
                s32 i;

                for (i = 0; i < count; i++) {
                    if (!func_0046DD08(found_mobys[i]->fBC, 6, 0xD0)) {
                        Moby *target = found_mobys[i];

                        if ((target->f30 & 0x500000000000UL) && target != vars->f1C->f2EF0 &&
                            target->fBC != 0xCE7 && target->fBC != 0xBB8 && target->fBC != 0x268B) {
                            Damage damage;
                            vu0_q origin = vars->f1C->fF0;
                            vu0_q away, dir, push;

                            away = vu0_sub_xyz(target->f10, origin);
                            vu0_normalize(&away);
                            push = away;
                            dir = damage.f0;
                            vu0_normalize(&dir);
                            damage.f0 = dir;
                            func_00474B88(&damage, moby, 0x81800, push, 30.0f);
                            damage.f0 = push;
                            damage.f0 = vu0_set_w(damage.f0, vu0_w_bits(0x45AFDF66));
                            damage.f20 = 1;
                            damage.f18 = 5;
                            damage.f19 = 3;
                            damage.f1A = found_mobys[i]->fBC;
                            moby_damage_queue(found_mobys[i], &damage);
                        }
                    }
                }
            }
            func_004285C8(moby);
        }
        break;
    case 3:
        if ((vars->f4 & 7) == 0) {
            func_00428850(moby);
        }
        func_00453CE8(&vars->f4);
        func_00428690(moby);
        if (vars->f4 == 33) {
            moby->f20 = 4;
        }
        break;
    case 4:
        if (func_00453CE8(&vars->f4) && vars->f0 == 0) {
            if (vars->f8) {
                func_0046C6B0(vars->f8);
            }
            if (vars->fC) {
                func_0046C6B0(vars->fC);
            }
            if (vars->f10 != -1) {
                func_00461A80(vars->f10);
            }
            { Hero *hero = vars->f1C; D_002211C0[hero->f2F10] = 0; }
            func_0046C6B0(moby);
            return;
        }
        break;
    }
    pulse = (math_cos((1.0f - (f32)vars->f4 / 100.0f) * 6.2831855f - 3.1415927f) + 1.0f) * 0.5f;
    if (vars->f8) {
        *(s32 *)vars->f8->fAC = pulse * 32.0f;
        vars->f8->fF0[2] = func_00454328(vars->f8->fF0[2], 0.06283186f);
        euler_basis(vars->f8, vars->f8->fF0);
        ((f32 *)vars->f8->fC0)[0] *= 0.5f;
        ((f32 *)vars->f8->fC0)[5] *= 0.5f;
        ((f32 *)vars->f8->fC0)[10] = pulse * 1.5f;
        vars->f8->f10 = vars->f1C->f2EF0->f10;
    }
    if (vars->fC) {
        *(s32 *)vars->fC->fAC = pulse * 32.0f;
        vars->fC->fF0[2] = func_00454370(vars->fC->fF0[2], 0.06283186f);
        euler_basis(vars->fC, vars->fC->fF0);
        ((f32 *)vars->fC->fC0)[10] = pulse;
        vars->fC->f10 = vars->f1C->f2EF0->f10;
    }
    if (vars->f10 != -1) {
        Light *light = &point_lights[vars->f10];
        vu0_q ahead;

        ahead = vu0_resize_copy(vars->f1C->f250, 0.5f);
        light->f10 = vu0_add_xyz(vars->f1C->f2EF0->f10, ahead);
        ahead = to_camera(light->f10);
        ahead = vu0_resize_copy(ahead, 0.15f);
        light->f10 = vu0_add_xyz(light->f10, ahead);
        light->f10 = vu0_set_w(light->f10, vu0_w_bits(0x40A00000));
        light->f0 = vu0_set_z(light->f0, vu0_float_x(pulse));
        light->f0 = vu0_set_w(light->f0, vu0_w_bits(0));
    }
    func_004289B8(moby);
    func_00428D40(moby);
    func_00429210(moby);
    if (vars->f18 && (moby->f20 == 1 || moby->f20 == 2)) {
        s32 count = func_0046CE70(vars->f1C->f2EF0, 0);

        if (count) {
            Shape *shape = (Shape *)0x70000000;
            s32 i;
            s32 n;
            u8 *particle;

            for (i = 0; i < count; i++, shape++) {
                vu0_q start = shape->start;
                vu0_q raw = shape->end;
                vu0_q end = raw;
                f32 radius = vec_w(start);

                if (vec_w(raw) == 0.0f) {
                    vu0_q pos;
                    vu0_q offset;
                    f32 size;

                    copy(&pos, start);
                    pos = with_w_one(pos);
                    func_00473078(&offset, 0.0f, radius);
                    pos = vu0_add_xyz(pos, offset);
                    n = func_00472F10(2.0f, 5.0f);
                    size = func_00472EB8(0.8f, 1.3f) * radius;
                    func_00473078(&offset, 0.0f, radius * 0.4f);
                    func_00495140(&pos, &offset, (func_00472E70(10, 15) * 5 + 2) / 6, 0x804020, n, 0x7F, 0x7F,
                                  size * 210000.0f, 0.01f * 210000.0f, -0.0012f, 1);
                    n *= -2;
                    particle = func_00495140(&pos, &offset, (func_00472E70(10, 15) * 5 + 2) / 6, 0x804020, n, 0x30, 0x30,
                                             size * 6.0f * 210000.0f, 0.02f * 210000.0f, -0.0012f, 0);
                    if (particle != 0) {
                        particle[2] = D_00270A18.fD4[0];
                    }
                } else {
                    vu0_q pos;
                    vu0_q offset;
                    f32 size;
                    vu0_q from = with_w_one(start);
                    vu0_q to = with_w_one(end);
                    s32 acc;
                    f32 t = func_00472EB8(0.0f, 1.0f);

                    /* FAKEMATCH: no instruction. The disc has vmsubax in front of the lqc2 of the end point. Both have the same
                     * priority in sched2, which then takes the one that more instructions depend on: without this reader of ACC
                     * (kept in LO, which the division by 6 below sets again) that is the lqc2, 10 against 9.
                     * The three statements share a line: a line label in front of the call would keep the store out of its delay slot. */
                    pos = vu0_lerp_acc(from, to, vu0_float_x(t), acc); __asm__("" : "+m"(pos) : "l"(acc)); add_to(&pos, func_004784B8(radius * 0.4f));
                    n = func_00472F10(2.0f, 5.0f);
                    size = func_00472EB8(0.8f, 1.3f) * radius;
                    func_00473078(&offset, 0.0f, radius * 0.4f);
                    func_00495140(&pos, &offset, (func_00472E70(10, 15) * 5 + 2) / 6, 0x804020, n, 0x7F, 0x7F,
                                  size * 210000.0f, 0.01f * 210000.0f, -0.0012f, 1);
                    n *= -2;
                    particle = func_00495140(&pos, &offset, (func_00472E70(10, 15) * 5 + 2) / 6, 0x804020, n, 0x30, 0x30,
                                             size * 6.0f * 210000.0f, 0.02f * 210000.0f, -0.0012f, 0);
                    if (particle != 0) {
                        particle[2] = D_00270A18.fD4[0];
                    }
                }
            }
        }
    }
    func_00449A28(&D_0022131C, func_00428F68, moby);
}
