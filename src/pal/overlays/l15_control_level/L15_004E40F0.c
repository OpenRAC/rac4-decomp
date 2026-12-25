/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x5A];
    u8 damage;
    u8 pad5B[0x108 - 0x5B];
    void *body;
    u8 pad10C[0x1B4 - 0x10C];
    f32 power;
    u8 pad1B8[0x2B0 - 0x1B8];
    vu0_q ends[2];
    vu0_q normal;
    u8 pad2E0[0x340 - 0x2E0];
    f32 base[4];
    u8 pad350[0x368 - 0x350];
    Moby *beams[6];
} Vars;

struct Moby {
    f32 sphere[4];
    vu0_q position;
    u8 state;
    u8 pad21[0x69 - 0x21];
    u8 kind;
    u8 pad6A[0xAC - 0x6A];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[0xF0 - 0xBE];
    f32 angle[4];
};

/* A number in the overlay's data. */
typedef struct {
    s32 value;
} IntSetting;

/* One entry of the lights: four numbers, then a place with its size in w. */
typedef struct {
    vu0_q shape;
    vu0_q place;
} Light;

typedef struct {
    u8 pad00[0x30];
} Damage;

typedef struct {
    u8 pad00[0x18];
    Moby *moby;
    u8 pad1C[4];
    vu0_q position;
    u8 pad30[0x10];
    vu0_q normal;
} Hit;

/* The calls that move a beam. */
typedef struct {
    u8 pad0[8];
    void (*set_end)(Moby *, vu0_q *);
    void (*set_start)(Moby *, vu0_q *);
} BeamCalls;

IntSetting D_002221EC __attribute__((weak)) = {0};
f32 D_002221F4 __attribute__((weak)) = 0;

extern Hit D_0023EF40;
extern s32 D_0022251C;
extern s32 D_002225A0[2];
extern Light D_00264300[];
extern vu0_q D_0039A930[2];
extern vu0_q D_0039A950[2];
extern u8 D_003AB238[];

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, Damage *);
extern Moby *func_0044E7A8(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, s32, s32);
extern void func_00449A28(void *, void (*)(void *), void *);
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern f32 func_00454328(f32, f32);
extern f32 func_004543B8(f32);
extern void func_0046D258(void *, s32, vu0_q *);
extern s32 func_00472E70(s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern void func_00474B88(Damage *, Moby *, s32, vu0_q, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void func_004EF038(s32);
extern void func_004EF188(void);
extern BeamCalls *func_L01_00434658(s32, s32, s32 *);
extern void effect_spawn_spark_burst(void *, vu0_q, vu0_q, f32, f32, f32, s32, s32, s32, s32, s32);
extern void func_L15_004E28E8(void *);

/* The vector (cos, sin, 0) of an angle times a length. */
static __inline__ vu0_q ahead(f32 angle, f32 length) {
    f32 pair[2];
    f32 s, c;
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    s = pair[0] = vec_x(lanes);
    c = pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(c * length, s * length), vu0_pair_const(0, 0));
}

/* Whether the thing that was hit is a live shot of one of two classes. */
static __inline__ s32 hit_shot(Hit *hit) {
    Moby *moby = hit->moby;
    s32 found = 0;

    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD && (moby->class_id == 0x186D || moby->class_id == 0x10A9)) {
        found = 1;
    }
    return (u8)found;
}

static __inline__ s32 is_marking(Hit *hit) {
    return hit->moby->state == 3;
}

/* Tests a path for a hit; an enemy's shot that waits in its third state goes on to the fourth when it is hit. */
static __inline__ s32 trace(Damage *damage, vu0_q *to, vu0_q *from, Moby *owner) {
    s32 hit;

    func_004EF038(-1);
    hit = coll_test_line(from, to, 0, owner, damage);
    if (hit) {
        if (hit_shot(&D_0023EF40) && is_marking(&D_0023EF40)) {
            func_00474368(D_0023EF40.moby, 4, -1);
        }
    }
    func_004EF188();
    return hit;
}

static __inline__ vu0_q load(const vu0_q *v) {
    return *v;
}

/* v at a length of 1. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ void lift(vu0_q *v, f32 z) {
    *v = vu0_add_z(*v, vu0_float_x(z));
}

/* The centre of an object's bounding sphere. */
static __inline__ vu0_q centre_of(Moby *moby) {
    f32 x = moby->sphere[0] * 0.0009765625f;
    f32 y = moby->sphere[1] * 0.0009765625f;
    f32 z = moby->sphere[2] * 0.0009765625f;
    vu0_q high = vu0_z_float_q(z);
    vu0_q low = vu0_quad_xy(x, y);

    return vu0_join(low, high);
}

/* Swings the far ends of the two beams, stops them at what they hit and keeps the bolts along them alive. offset and dir are
 * read before they are set, as on the disc: only their w lane, which nothing uses, stays unset. */
void func_L15_004E40F0(Moby *moby, f32 power) {
    Vars *vars = moby->vars;
    vu0_q a, b, way, mid;
    s32 size;
    vu0_q offset, dir, line, base;
    BeamCalls *calls;
    f32 wave, turn, reach, phase;
    s32 hit;

    vars->power = power;
    if (D_002221EC.value != 0) {
        Light *light = &D_00264300[D_002221EC.value];

        light->shape = vu0_set_w(light->shape, vu0_w_bits(0x3F000000));
        light->place = moby->position;
        light->place = vu0_set_w(light->place, vu0_w_bits(0x41700000));
    }
    if (moby->kind == 3) {
        func_0046D258(vars->body, 8, &a);
        func_0046D258(vars->body, 9, &b);
        offset = vu0_set_xyz(offset, ahead(moby->angle[2], 2.0f));
        offset = vu0_add_z(offset, vu0_const_x(0xBF800000));
    } else {
        func_0046D258(moby, 2, &a);
        func_0046D258(moby, 3, &b);
        offset = vu0_set_xyz(offset, ahead(moby->angle[2], 1.0f));
        offset = vu0_add_z(offset, vu0_const_x(0xBF000000));
    }
    mid = vector_lerp(a, b, 0.5f);
    mid = vu0_add_xyz(mid, offset);
    base = *(vu0_q *)vars->base;
    phase = power * 3.0f * 2.0f * 3.14159265f;
    line = vu0_set_xyz(dir, ahead(moby->angle[2], 1.0f));
    wave = func_004543B8(phase);
    {
        Damage damage;

        way = line;
        vu0_unit_xy(&way);
        way = vu0_set_z(way, vu0_const_x(0x3F800000));
        func_00474B88(&damage, moby, 0x11, way, (f32)vars->damage);

        turn = (math_sin(wave) * 0.5f + 0.5f) * 1.5707964f;
        reach = math_sin(turn) * 2.0f;
        vars->ends[0] = vu0_add_xyz(base, vu0_scale_xyz(line, vu0_float_x(reach)));
        lift(&vars->ends[0], (1.0f - math_cos(turn)) * 2.0f);
        vars->ends[0] = vector_lerp(a, vars->ends[0], D_002221F4 * D_002221F4);
        hit = trace(&damage, &vars->ends[0], &mid, moby);
        if (hit) {
            Moby *m;

            vars->ends[0] = load(&D_0023EF40.position);
            vars->normal = load(&D_0023EF40.normal);
            m = D_0023EF40.moby;
            if (m != 0) {
                if (m->state != 0xFE && (m->state != 0xFD && m->class_id == 0x10A9)) {
                    func_00474368(m, 5, -1);
                } else {
                    m = D_0023EF40.moby;
                    if (m != 0 && m->state != 0xFE && m->state != 0xFD && m->class_id != 0x10A9) {
                        vu0_q push = vu0_resize_copy(vu0_sub_xyz(vars->ends[0], mid), m->sphere[3] * 0.00048828125f);

                        vars->ends[0] = vu0_add_xyz(vars->ends[0], push);
                        vars->normal = unit_of(vu0_sub_xyz(centre_of(D_0023EF40.moby), mid));
                    }
                }
            }
        }

        turn = (math_sin(func_00454328(wave, 0.7853982f)) * 0.5f + 0.5f) * 1.5707964f;
        reach = math_sin(turn) * 2.0f;
        vars->ends[1] = vu0_add_xyz(base, vu0_scale_xyz(line, vu0_float_x(reach)));
        lift(&vars->ends[1], (1.0f - math_cos(turn)) * 2.0f);
        vars->ends[1] = vector_lerp(b, vars->ends[1], D_002221F4 * D_002221F4);
        hit = trace(&damage, &vars->ends[1], &mid, moby);
        if (hit) {
            Moby *m;

            vars->ends[1] = load(&D_0023EF40.position);
            vars->normal = load(&D_0023EF40.normal);
            m = D_0023EF40.moby;
            if (m != 0 && m->state != 0xFE && m->state != 0xFD && m->class_id != 0x10A9) {
                vu0_q push = vu0_resize_copy(vu0_sub_xyz(vars->ends[1], mid), m->sphere[3] * 0.00048828125f);

                vars->ends[1] = vu0_add_xyz(vars->ends[1], push);
                vars->normal = unit_of(vu0_sub_xyz(centre_of(D_0023EF40.moby), mid));
            }
        }
    }

    size = 0;
    calls = func_L01_00434658(0x2018, 0, &size);
    {
        vu0_q *ends[12] = {
            &a, &vars->ends[0],
            &b, &vars->ends[1],
            &D_0039A950[0], &D_0039A950[1],
            &D_0039A950[0], &D_0039A950[1],
            &D_0039A930[0], &D_0039A930[1],
            &D_0039A930[0], &D_0039A930[1],
        };

        if (moby->kind == 3) {
            s32 i;

            for (i = 0; i < 6; i++) {
                Moby **beam = &vars->beams[i];

                if (*beam == 0 || (*beam)->class_id != 0x2018 || (*beam)->state == 0xFE || (*beam)->state == 0xFD) {
                    *beam = func_0044E7A8(D_002225A0, ends[i * 2], ends[i * 2 + 1], (func_00472E70(10, 20) * 5 + 2) / 6, 4, 1, D_003AB238, 0, 0, 0xFFF1B0FF);
                } else {
                    calls->set_start(*beam, ends[i * 2]);
                    calls->set_end(*beam, ends[i * 2 + 1]);
                }
            }
        } else {
            s32 i;

            for (i = 0; i < 2; i++) {
                Moby **beam = &vars->beams[i];

                if (*beam == 0 || (*beam)->class_id != 0x2018 || (*beam)->state == 0xFE || (*beam)->state == 0xFD) {
                    *beam = func_0044E7A8(D_002225A0, ends[i * 2], ends[i * 2 + 1], (func_00472E70(10, 20) * 5 + 2) / 6, 4, 1, D_003AB238, 0, 0, 0xFFFF7F7F);
                } else {
                    calls->set_start(*beam, ends[i * 2]);
                    calls->set_end(*beam, ends[i * 2 + 1]);
                }
            }
        }
    }
    {
        u64 flat = vu0_pair_const(0, 0);
        u64 high = vu0_pair_const(0x3D75C290, 0);
        vu0_q up = vu0_join(flat, high);

        effect_spawn_spark_burst(D_002225A0, b, up, 0.1f, 0.16000001f, 0.0f, 2, 1, 25, 0x7F7F2000, 0);
        effect_spawn_spark_burst(D_002225A0, a, up, 0.1f, 0.16000001f, 0.0f, 2, 1, 25, 0x7F7F2000, 0);
        effect_spawn_spark_burst(D_002225A0, vars->ends[0], up, 0.1f, 0.16000001f, 0.0f, 2, 1, 25, 0x7F7F2000, 0);
        effect_spawn_spark_burst(D_002225A0, vars->ends[1], up, 0.1f, 0.16000001f, 0.0f, 2, 1, 25, 0x7F7F2000, 0);
    }
    func_00449A28(&D_0022251C, func_L15_004E28E8, moby);
}
