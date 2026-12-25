/* cflags: @divpad -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    u8 pad20[4];
    s32 f24;
    f32 f28;
    s32 f2C;
    u8 pad30[8];
    f32 f38;
    s16 f3C;
    s16 f3E;
} BlastVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 f34;
    u8 pad36[0x67 - 0x36];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    BlastVars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 cls;
    u8 padBE[2];
    vu0_q fC0;
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q fA0;
} Player;

typedef struct {
    vu0_q pos;
    u8 pad10[0x10];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
} View;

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
    u8 pad0[0x30];
    Moby *f30;
    u8 pad34[0x60 - 0x34];
} Slot;

typedef struct {
    f32 value;
} Scalar;

extern Player *current_hero;
extern s32 D_00221318;
extern s32 draw_callbacks;
extern s32 D_L00_00222390[2];
extern s32 D_00223220;
extern vu0_q D_L00_0022CAC0;
extern View cameras;
extern Moby *sphere_hit_mobys[];
extern u8 *D_00298A58[];
extern Slot D_L01_00398860[];
Scalar D_L01_002218D0 = {0.25f};
Scalar D_L01_002218D4 = {0.0f};
Scalar D_L01_002218D8 = {0.0f};
Scalar D_L01_002218E4 = {3.0f};
Scalar D_L01_002218E8 = {1.0f};
s32 D_L01_002218EC = 15;

extern void explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void *func_00422C48(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void func_00449A28(void *, void (*)(void *), void *);
extern s32 func_00453CE8(s32 *);
extern s32 timer_tick_short(s16 *);
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern s32 func_004544C8(vu0_q *, f32);
extern void func_0046C6B0(void *);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F10(f32, f32);
extern void func_00474B88(void *, void *, s32, vu0_q, f32);
extern void moby_damage_queue(Moby *, Damage *);
extern void *func_00476F70(void *);
extern vu0_q func_004784B8(f32);
extern u8 *func_00493E80(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);
extern u8 *func_00494D98(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q *, s32, s32, s32, s32);
extern void func_004EB0F8(vu0_q *, vu0_q *, s32);
extern void func_004EEDC8__pal(vu0_q *, vu0_q *, s32);
extern s16 func_004EEE78(s32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern s32 coll_test_sphere(vu0_q *, s32, void *, void *, f32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_00466F50(Moby *);
extern void particle_spawn_trail_type_77(f32, f32, vu0_q *, vu0_q *, s32, u32, u32, s32, s32, f32, f32);
extern void func_L01_00465F70(void *);
extern void func_L01_00466248(void *);
extern void func_L01_00466278(void *);
extern void func_L01_004664E8(void *);

static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_reduce_xyz(vu0_square(v), vu0_ones()), saved));
}

/* Turns an angle and a speed into the x and y of *v; z becomes 0. */
static __inline__ void flat_velocity(vu0_q *v, f32 angle, f32 rate) {
    struct {
        f32 x, y;
    } pair;
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    pair.x = vec_x(lanes);
    pair.y = vec_x(__builtin_prot3w(lanes));
    *v = vu0_set_xyz(*v, vu0_pack(vu0_pair_floats(pair.y * rate, pair.x * rate), vu0_pair_const(0, 0)));
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_reduce_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* How far a point is from an origin along a direction. */
static __inline__ f32 height(vu0_q up, vu0_q point, vu0_q origin) {
    return dot(up, vu0_sub_xyz(point, origin));
}

/* *v scaled to a length, at most to limit. The one caller passes a length below its limit, so the test folds away and
 * only the load of the limit is left. */
static __inline__ vu0_q resize_limited(const vu0_q *v, f32 length, f32 limit) {
    if (length > limit) {
        length = limit;
    }
    return vu0_resize_at(v, length);
}

/* Updates a blast through its phases: the explosion (sparks, glares, debris and a camera shake), a shower of sparks,
 * rings that grow and damage what they touch while the timer runs, and removal. Three things are read before they are
 * set, as on the disc: streak, velocity and drift, of which only w is left, and the first vector of the damage record,
 * which is made unit length and handed on. */
void func_L01_00464C88(Moby *moby) {
    BlastVars *vars = moby->vars;
    vu0_q streak;
    vu0_q thrown;
    vu0_q velocity;
    vu0_q place;
    vu0_q *pos;

    if (func_004EEE78(0)) {
        func_004EEDC8__pal(&moby->pos, &moby->pos, 0);
    }
    if (moby->f67 && timer_tick_short(&vars->f3C) == 0) {
        if (vars->f3C >= 0xD) {
            D_L01_002218E4.value += 0.8f;
            D_L01_002218E8.value += 0.4f;
        }
        if (vars->f3C < 0xD) {
            D_L01_002218E4.value -= 0.5f;
            D_L01_002218E8.value -= 0.3f;
        }
        func_00449A28(&draw_callbacks, func_L01_00465F70, moby);
    }
    if (moby->state == 0) {
        s32 i, j, k;
        f32 yaw;
        s32 duration;
        s32 capped;
        vu0_q *none;

        func_00449A28(&D_00221318, func_L01_004664E8, moby);
        pos = &moby->pos;
        yaw = func_00454208(vec_x(cameras.pos) - vec_x(moby->pos), vec_y(cameras.pos) - vec_y(moby->pos));
        none = (vu0_q *)D_L00_00222390;
        for (i = 0; i < 40; i++) {
            f32 angle, speed, size, lift;

            angle = func_00454328(yaw, func_00472F10(0.0f, 2.268928f));
            speed = func_00472EB8(18.0f, 27.0f);
            flat_velocity(&streak, angle, speed * 0.020000001f);
            lift = func_00472EB8(0.0f, 14.0f) * 0.020000001f;
            streak = vu0_set_z(streak, vu0_float_x(lift));
            size = func_00472EB8(0.8f, 1.2f);
            particle_spawn_trail_type_77(0.04f, size, pos, &streak, 0x19, 0x3F8080FF, 0x8080FF, (func_00472E70(25, 35) * 5 + 2) / 6, 0, 2.7f, 2.5f);
        }
        func_00493E80(pos, 0x1C, 12.25f, 0.1f, 0xBF204080, 2, 1, *none, 0.0f, 1);
        func_00493E80(pos, 0x1C, 8.75f, 0.1f, 0xBF2040A0, 2, -1, *none, 0.0f, 1);
        func_00493E80(pos, 0x1C, 6.125f, 0.1f, 0xC0FFFFFF, 2, 1, *none, 0.0f, 1);
        func_00493E80(pos, 0x1C, 4.375f, 0.1f, 0xB0FFFFFF, 2, -1, *none, 0.0f, 1);
        func_00494D98(pos, 0x21, 2.07f, 1.6099999f, 0x5A787878, 2, 2, none, 0, 2, 6, 1);
        func_00494D98(pos, 0x21, 3.91f, 1.6099999f, 0x5A787878, 2, -1, none, 1, 2, 6, 1);
        func_00494D98(pos, 0x21, 4.6f, 3.4499998f, 0x3C787878, 2, 1, none, 1, 2, 6, 1);
        if (moby->f67) {
            func_L01_00466F50(moby);
            explosion_spawn(moby->pos, 0, 8, 4, 8, 0xF, 0, 1, 1.3f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 1, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                          0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *none);
        }
        duration = 30.0f - length_xyz(vu0_sub_xyz(cameras.pos, moby->pos));
        capped = duration < 0x1E ? duration : 0x1E;
        D_L01_002218EC = capped < 0xF ? 0xF : capped;
        cameras.f20 = 0.1f;
        cameras.f40 = 0.05f;
        cameras.f28 = 7;
        cameras.f48 = 7;
        cameras.f2C = 0;
        for (j = 0; j < 5; j++) {
            f32 pitch, angle;

            pitch = func_00472EB8(0.08726646f, 0.5235988f);
            angle = func_00454328(yaw, func_00472F10(0.0f, 1.3962634f));
            thrown = func_004FF8C0(&D_00223220, func_00472EB8(4.0f, 8.0f) * 0.020000001f, angle, pitch);
            func_00422C48(pos, &thrown, func_00472E70(83, 108), 3, 1, 0x80204080, 0, 1, 0x32, 0x78, 2.0f, 14.6f);
        }
        for (k = 0; k < 5; k++) {
            s32 tint;
            f32 size, speed, angle, lift;
            vu0_q offset;
            u8 *spark;

            tint = func_00472F10(2.0f, 6.0f);
            offset = func_004784B8(0.2f);
            place = vu0_add_xyz(moby->pos, offset);
            size = func_00472EB8(0.1f, 0.15f);
            speed = func_00472EB8(4.0f, 8.0f);
            angle = func_00454328(yaw, func_00472F10(0.0f, 1.3962634f));
            flat_velocity(&velocity, angle, speed * 0.020000001f);
            lift = func_00472EB8(0.0f, 12.0f) * 0.020000001f;
            velocity = vu0_set_z(velocity, vu0_float_x(lift));
            spark = func_L00_0061AB40(&place, &velocity, (func_00472E70(0x5A, 0x96) * 5 + 2) / 6, 0x273538, tint, 0x7F, 0x7F, size * 210000.0f, size * 210000.0f, 0.00584f, 1);
            if (spark != 0) {
                spark[2] = D_00298A58[0x184 / 4][func_00472E40(3) + 0xA];
                spark[3] = 0x44;
            }
        }
        moby->state = 1;
    } else if (moby->state == 1) {
        func_00453CE8(&vars->f24);
        if (vars->f24 >= 0x57) {
            if (moby->f67) {
                func_00449A28(&D_00221318, func_L01_00466278, moby);
            }
            if (moby->f67) {
                s32 i;

                pos = &moby->pos;
                for (i = 0; i < 100; i++) {
                    vu0_q up;
                    vu0_q drift;
                    vu0_q spot;
                    f32 yaw, angle;
                    s32 life;
                    u8 *spark;

                    yaw = func_00454208(vec_x(current_hero->fA0) - vec_x(D_L00_0022CAC0), vec_y(current_hero->fA0) - vec_y(D_L00_0022CAC0));
                    func_00472F10(1.0f, 2.0f);
                    func_004EB0F8(pos, &up, 0);
                    up = resize_limited(&up, 0.3f, 1.0f);
                    spot = vu0_add_xyz(vars->f10, up);
                    angle = func_00454328(yaw, func_00472F10(0.0f, -6.2831855f));
                    flat_velocity(&drift, angle, 0.10000001f);
                    life = (func_00472E70(20, 40) * 5 + 2) / 6;
                    spark = func_L00_0061AB40(&spot, &drift, life, 0x204080, func_00472E70(-2, -4), 0x30, 0, 84000.0f, 168000.0f, 0.0f, 0);
                    if (spark != 0) {
                        spark[2] = *D_00298A58[0x5C / 4];
                    }
                }
            }
        } else {
            moby->state = 2;
        }
    } else if (moby->state == 2) {
        vars->f28 += 0.2f;
        D_L01_002218D4.value += 0.2f;
        D_L01_002218D8.value += 0.3f;
        vars->f28 = vars->f28 < 0.5f ? vars->f28 : 0.5f;
        if (func_00453CE8(&vars->f2C) == 0) {
            vu0_q sphere;
            s32 count, flags, found;
            f32 total = 25.0f;
            s32 i, j;

            sphere = moby->pos;
            sphere = vu0_set_w(sphere, vu0_w_const(0x4000));
            if (func_004544C8(&sphere, 100.0f) != -1) {
                D_L01_002218D0.value += 0.4f;
                vars->f3E -= 4;
                if (vars->f3E < 0) {
                    vars->f3E = 0;
                }
                if (moby->f67) {
                    func_00449A28(&D_00221318, func_L01_00466248, moby);
                }
                func_00449A28(&D_00221318, func_L01_004664E8, moby);
            }
            count = coll_test_sphere(&moby->pos, 0, moby, 0, (1.0f - (f32)vars->f2C / total) * 1.5f + 1.0f);
            found = 0;
            for (i = 0; i < count; i++) {
                Moby *target = sphere_hit_mobys[i];

                if (target != 0 && target->state != 0xFE && target->state != 0xFD &&
                    (target->cls == 0x10A9 || target->cls == 0x263B)) {
                    if (height(target->fC0, target->pos, moby->pos) < 1.0f) {
                        found = 1;
                    }
                }
            }
            flags = 0x80800;
            if (!found) {
                flags = 0x80801;
            }
            for (j = 0; j < count; j++) {
                if (func_00476F70(sphere_hit_mobys[j]) || (sphere_hit_mobys[j]->f34 & 0x4000)) {
                    if (sphere_hit_mobys[j]->cls != 0x2130 && sphere_hit_mobys[j]->cls != 0x2133) {
                        Damage damage;
                        vu0_q away, dir;

                        away = vu0_sub_xyz(sphere_hit_mobys[j]->pos, moby->pos);
                        dir = vu0_resize_at(&away, 1.5f);
                        away = dir;
                        dir = damage.f0;
                        vu0_normalize(&dir);
                        damage.f0 = dir;
                        func_00474B88(&damage, moby, flags, away, vars->f38);
                        damage.f0 = away;
                        damage.f0 = vu0_set_w(damage.f0, vu0_w_bits(0x45AFDF66));
                        damage.f20 = 1;
                        damage.f18 = 5;
                        damage.f19 = 3;
                        damage.f1A = sphere_hit_mobys[j]->cls;
                        moby_damage_queue(sphere_hit_mobys[j], &damage);
                    }
                }
            }
        } else {
            moby->state = 3;
        }
    } else if (moby->state == 3) {
        s32 i;

        for (i = 0; i < 30; i++) {
            Slot *slot = &D_L01_00398860[i];

            if (slot->f30 == moby) {
                slot->f30 = 0;
            }
        }
        func_0046C6B0(moby);
    }
}
