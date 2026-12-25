/* cflags: @divpad -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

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
extern s32 D_00222A98;
extern s32 draw_callbacks;
extern s32 D_00222B50[2];
extern s32 D_002239D0;
extern vu0_q camera_position;
extern View cameras;
extern Moby *sphere_hit_mobys[];
extern u8 *D_00298958[];
extern Slot D_00398860[];
Scalar D_00221820 = {0.25f};
Scalar D_00221824 = {0.0f};
Scalar D_00221828 = {0.0f};
Scalar D_00221834 = {3.0f};
Scalar D_00221838 = {1.0f};
s32 D_0022183C = 15;

extern void explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void *func_00422A98(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void callback_list_append(void *, void (*)(void *), void *);
extern s32 timer_tick(s32 *);
extern s32 timer_tick_short(s16 *);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 func_00453CB0(vu0_q *, f32);
extern void moby_delete(void *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void func_004742B0(void *, void *, s32, vu0_q, f32);
extern void moby_damage_queue(Moby *, Damage *);
extern void *func_00476690(void *);
extern vu0_q func_00477B90(f32);
extern u8 *func_004932F0(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);
extern u8 *func_00494210(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q *, s32, s32, s32, s32);
extern void func_004EA1C8(vu0_q *, vu0_q *, s32);
extern void func_004EDD90(vu0_q *, vu0_q *, s32);
extern s16 func_004EDE40(s32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern s32 coll_test_sphere(vu0_q *, s32, void *, void *, f32);
extern u8 *particle_type_61_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_00465B98(Moby *);
extern void particle_spawn_trail_type_77(f32, f32, vu0_q *, vu0_q *, s32, u32, u32, s32, s32, f32, f32);
extern void func_L01_00464BB8(void *);
extern void func_L01_00464E90(void *);
extern void func_L01_00464EC0(void *);
extern void func_L01_00465130(void *);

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
void func_L01_00463908(Moby *moby) {
    BlastVars *vars = moby->vars;
    vu0_q streak;
    vu0_q thrown;
    vu0_q velocity;
    vu0_q place;
    vu0_q *pos;

    if (func_004EDE40(0)) {
        func_004EDD90(&moby->pos, &moby->pos, 0);
    }
    if (moby->f67 && timer_tick_short(&vars->f3C) == 0) {
        if (vars->f3C >= 0x10) {
            D_00221834.value += 0.8f;
            D_00221838.value += 0.4f;
        }
        if (vars->f3C < 0x10) {
            D_00221834.value -= 0.5f;
            D_00221838.value -= 0.3f;
        }
        callback_list_append(&draw_callbacks, func_L01_00464BB8, moby);
    }
    if (moby->state == 0) {
        s32 i, j, k;
        f32 yaw;
        s32 duration;
        s32 capped;
        vu0_q *none;

        callback_list_append(&D_00222A98, func_L01_00465130, moby);
        pos = &moby->pos;
        yaw = math_atan2(vec_x(cameras.pos) - vec_x(moby->pos), vec_y(cameras.pos) - vec_y(moby->pos));
        none = (vu0_q *)D_00222B50;
        for (i = 0; i < 40; i++) {
            f32 angle, speed, size, lift;

            angle = angle_add(yaw, rand_range_signed(0.0f, 2.268928f));
            speed = rand_range(18.0f, 27.0f);
            flat_velocity(&streak, angle, speed * 0.016666668f);
            lift = rand_range(0.0f, 14.0f) * 0.016666668f;
            streak = vu0_set_z(streak, vu0_float_x(lift));
            size = rand_range(0.8f, 1.2f);
            particle_spawn_trail_type_77(0.04f, size, pos, &streak, 0x1E, 0x3F8080FF, 0x8080FF, rand_int(25, 35), 0, 2.7f, 2.5f);
        }
        func_004932F0(pos, 0x1C, 12.25f, 0.1f, 0xBF204080, 2, 1, *none, 0.0f, 1);
        func_004932F0(pos, 0x1C, 8.75f, 0.1f, 0xBF2040A0, 2, -1, *none, 0.0f, 1);
        func_004932F0(pos, 0x1C, 6.125f, 0.1f, 0xC0FFFFFF, 2, 1, *none, 0.0f, 1);
        func_004932F0(pos, 0x1C, 4.375f, 0.1f, 0xB0FFFFFF, 2, -1, *none, 0.0f, 1);
        func_00494210(pos, 0x28, 2.07f, 1.6099999f, 0x5A787878, 2, 2, none, 0, 2, 6, 1);
        func_00494210(pos, 0x28, 3.91f, 1.6099999f, 0x5A787878, 2, -1, none, 1, 2, 6, 1);
        func_00494210(pos, 0x28, 4.6f, 3.4499998f, 0x3C787878, 2, 1, none, 1, 2, 6, 1);
        if (moby->f67) {
            func_L01_00465B98(moby);
            explosion_spawn(moby->pos, 0, 8, 4, 8, 0xF, 0, 1, 1.3f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 1, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                          0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *none);
        }
        duration = 30.0f - length_xyz(vu0_sub_xyz(cameras.pos, moby->pos));
        capped = duration < 0x1E ? duration : 0x1E;
        D_0022183C = capped < 0xF ? 0xF : capped;
        cameras.f20 = 0.1f;
        cameras.f40 = 0.05f;
        cameras.f28 = 8;
        cameras.f48 = 8;
        cameras.f2C = 0;
        for (j = 0; j < 5; j++) {
            f32 pitch, angle;

            pitch = rand_range(0.08726646f, 0.5235988f);
            angle = angle_add(yaw, rand_range_signed(0.0f, 1.3962634f));
            thrown = vector_from_angles(&D_002239D0, rand_range(4.0f, 8.0f) * 0.016666668f, angle, pitch);
            func_00422A98(pos, &thrown, rand_int(100, 130), 3, 1, 0x80204080, 0, 1, 0x32, 0x78, 2.0f, 14.6f);
        }
        for (k = 0; k < 5; k++) {
            s32 tint;
            f32 size, speed, angle, lift;
            vu0_q offset;
            u8 *spark;

            tint = rand_range_signed(2.0f, 6.0f);
            offset = func_00477B90(0.2f);
            place = vu0_add_xyz(moby->pos, offset);
            size = rand_range(0.1f, 0.15f);
            speed = rand_range(4.0f, 8.0f);
            angle = angle_add(yaw, rand_range_signed(0.0f, 1.3962634f));
            flat_velocity(&velocity, angle, speed * 0.016666668f);
            lift = rand_range(0.0f, 12.0f) * 0.016666668f;
            velocity = vu0_set_z(velocity, vu0_float_x(lift));
            spark = particle_type_61_spawn(&place, &velocity, rand_int(0x5A, 0x96), 0x273538, tint, 0x7F, 0x7F, size * 210000.0f, size * 210000.0f, 0.0040555559f, 1);
            if (spark != 0) {
                spark[2] = D_00298958[0x184 / 4][rand_below(3) + 0xA];
                spark[3] = 0x44;
            }
        }
        moby->state = 1;
    } else if (moby->state == 1) {
        timer_tick(&vars->f24);
        if (vars->f24 >= 0x68) {
            if (moby->f67) {
                callback_list_append(&D_00222A98, func_L01_00464EC0, moby);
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

                    yaw = math_atan2(vec_x(current_hero->fA0) - vec_x(camera_position), vec_y(current_hero->fA0) - vec_y(camera_position));
                    rand_range_signed(1.0f, 2.0f);
                    func_004EA1C8(pos, &up, 0);
                    up = resize_limited(&up, 0.3f, 1.0f);
                    spot = vu0_add_xyz(vars->f10, up);
                    angle = angle_add(yaw, rand_range_signed(0.0f, -6.2831855f));
                    flat_velocity(&drift, angle, 0.083333336f);
                    life = rand_int(20, 40);
                    spark = particle_type_61_spawn(&spot, &drift, life, 0x204080, rand_int(-2, -4), 0x30, 0, 84000.0f, 168000.0f, 0.0f, 0);
                    if (spark != 0) {
                        spark[2] = *D_00298958[0x5C / 4];
                    }
                }
            }
        } else {
            moby->state = 2;
        }
    } else if (moby->state == 2) {
        vars->f28 += 0.2f;
        D_00221824.value += 0.2f;
        D_00221828.value += 0.3f;
        vars->f28 = vars->f28 < 0.5f ? vars->f28 : 0.5f;
        if (timer_tick(&vars->f2C) == 0) {
            vu0_q sphere;
            s32 count, flags, found;
            f32 total = 30.0f;
            s32 i, j;

            sphere = moby->pos;
            sphere = vu0_set_w(sphere, vu0_w_const(0x4000));
            if (func_00453CB0(&sphere, 100.0f) != -1) {
                D_00221820.value += 0.4f;
                vars->f3E -= 4;
                if (vars->f3E < 0) {
                    vars->f3E = 0;
                }
                if (moby->f67) {
                    callback_list_append(&D_00222A98, func_L01_00464E90, moby);
                }
                callback_list_append(&D_00222A98, func_L01_00465130, moby);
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
                if (func_00476690(sphere_hit_mobys[j]) || (sphere_hit_mobys[j]->f34 & 0x4000)) {
                    if (sphere_hit_mobys[j]->cls != 0x2130 && sphere_hit_mobys[j]->cls != 0x2133) {
                        Damage damage;
                        vu0_q away, dir;

                        away = vu0_sub_xyz(sphere_hit_mobys[j]->pos, moby->pos);
                        dir = vu0_resize_at(&away, 1.5f);
                        away = dir;
                        dir = damage.f0;
                        vu0_normalize(&dir);
                        damage.f0 = dir;
                        func_004742B0(&damage, moby, flags, away, vars->f38);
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
            Slot *slot = &D_00398860[i];

            if (slot->f30 == moby) {
                slot->f30 = 0;
            }
        }
        moby_delete(moby);
    }
}
