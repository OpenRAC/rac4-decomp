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
    s16 phase_timer;
    s16 f3E;
} DomeBlastVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 mode_flags;
    u8 pad36[0x67 - 0x36];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    DomeBlastVars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 cls;
    u8 padBE[2];
    vu0_q fC0;
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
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
} Camera;

typedef struct {
    vu0_q f0;
    u8 pad10[8];
    u8 f18;
    u8 f19;
    u16 f1A;
    u8 pad1C[4];
    s32 f20;
    u8 pad24[0xC];
} DamageRecord;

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
extern Camera cameras;
extern Moby *sphere_hit_mobys[];
extern u8 *particle_texture_table[];
extern Slot D_L01_00398860[];
Scalar dome_blast_scale = {0.25f};
Scalar D_L01_002218D4 = {0.0f};
Scalar dome_blast_sphere_radius = {0.0f};
Scalar dome_blast_dome_scale_y = {3.0f};
Scalar dome_blast_dome_scale_x = {1.0f};
s32 dome_blast_warp_duration_frames = 15;

extern void explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void *debris_particle_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern s32 timer_tick_pal(s32 *);
extern s32 timer_tick_short(s16 *);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern s32 view_classify_sphere(vu0_q *, f32);
extern void moby_delete_pal(void *);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern void damage_record_init_pal(void *, void *, s32, vu0_q, f32);
extern void moby_damage_queue(Moby *, DamageRecord *);
extern void *moby_get_damage_vars_pal(void *);
extern vu0_q vector_random_in_box(f32);
extern u8 *particle_spawn_flat_ring(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);
extern u8 *particle_spawn_shrinking_spark(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q *, s32, s32, s32, s32);
extern void up_vector_at(vu0_q *, vu0_q *, s32);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);
extern s16 hero_held_class_id_pal(s32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern s32 coll_test_sphere(vu0_q *, s32, void *, void *, f32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void dome_blast_spawn_light(Moby *);
extern void particle_spawn_trail_type_77(f32, f32, vu0_q *, vu0_q *, s32, u32, u32, s32, s32, f32, f32);
extern void dome_blast_draw_dome(void *);
extern void func_L01_00466248(void *);
extern void dome_blast_draw_screen_flash(void *);
extern void dome_blast_draw_sphere(void *);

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
void dome_blast_update(Moby *moby) {
    DomeBlastVars *vars = moby->vars;
    vu0_q streak;
    vu0_q thrown;
    vu0_q velocity;
    vu0_q place;
    vu0_q *pos;

    if (hero_held_class_id_pal(0)) {
        platform_carry_point(&moby->pos, &moby->pos, 0);
    }
    if (moby->f67 && timer_tick_short(&vars->phase_timer) == 0) {
        if (vars->phase_timer >= 0xD) {
            dome_blast_dome_scale_y.value += 0.8f;
            dome_blast_dome_scale_x.value += 0.4f;
        }
        if (vars->phase_timer < 0xD) {
            dome_blast_dome_scale_y.value -= 0.5f;
            dome_blast_dome_scale_x.value -= 0.3f;
        }
        callback_list_append_pal(&draw_callbacks, dome_blast_draw_dome, moby);
    }
    if (moby->state == 0) {
        s32 i, j, k;
        f32 yaw;
        s32 duration;
        s32 capped;
        vu0_q *none;

        callback_list_append_pal(&D_00221318, dome_blast_draw_sphere, moby);
        pos = &moby->pos;
        yaw = math_atan2_pal(vec_x(cameras.pos) - vec_x(moby->pos), vec_y(cameras.pos) - vec_y(moby->pos));
        none = (vu0_q *)D_L00_00222390;
        for (i = 0; i < 40; i++) {
            f32 angle, speed, size, lift;

            angle = angle_add_pal(yaw, rand_range_signed_pal(0.0f, 2.268928f));
            speed = rand_range_pal(18.0f, 27.0f);
            flat_velocity(&streak, angle, speed * 0.020000001f);
            lift = rand_range_pal(0.0f, 14.0f) * 0.020000001f;
            streak = vu0_set_z(streak, vu0_float_x(lift));
            size = rand_range_pal(0.8f, 1.2f);
            particle_spawn_trail_type_77(0.04f, size, pos, &streak, 0x19, 0x3F8080FF, 0x8080FF, (rand_int_pal(25, 35) * 5 + 2) / 6, 0, 2.7f, 2.5f);
        }
        particle_spawn_flat_ring(pos, 0x1C, 12.25f, 0.1f, 0xBF204080, 2, 1, *none, 0.0f, 1);
        particle_spawn_flat_ring(pos, 0x1C, 8.75f, 0.1f, 0xBF2040A0, 2, -1, *none, 0.0f, 1);
        particle_spawn_flat_ring(pos, 0x1C, 6.125f, 0.1f, 0xC0FFFFFF, 2, 1, *none, 0.0f, 1);
        particle_spawn_flat_ring(pos, 0x1C, 4.375f, 0.1f, 0xB0FFFFFF, 2, -1, *none, 0.0f, 1);
        particle_spawn_shrinking_spark(pos, 0x21, 2.07f, 1.6099999f, 0x5A787878, 2, 2, none, 0, 2, 6, 1);
        particle_spawn_shrinking_spark(pos, 0x21, 3.91f, 1.6099999f, 0x5A787878, 2, -1, none, 1, 2, 6, 1);
        particle_spawn_shrinking_spark(pos, 0x21, 4.6f, 3.4499998f, 0x3C787878, 2, 1, none, 1, 2, 6, 1);
        if (moby->f67) {
            dome_blast_spawn_light(moby);
            explosion_spawn(moby->pos, 0, 8, 4, 8, 0xF, 0, 1, 1.3f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 1, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                          0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *none);
        }
        duration = 30.0f - length_xyz(vu0_sub_xyz(cameras.pos, moby->pos));
        capped = duration < 0x1E ? duration : 0x1E;
        dome_blast_warp_duration_frames = capped < 0xF ? 0xF : capped;
        cameras.f20 = 0.1f;
        cameras.f40 = 0.05f;
        cameras.f28 = 7;
        cameras.f48 = 7;
        cameras.f2C = 0;
        for (j = 0; j < 5; j++) {
            f32 pitch, angle;

            pitch = rand_range_pal(0.08726646f, 0.5235988f);
            angle = angle_add_pal(yaw, rand_range_signed_pal(0.0f, 1.3962634f));
            thrown = vector_from_angles_pal(&D_00223220, rand_range_pal(4.0f, 8.0f) * 0.020000001f, angle, pitch);
            debris_particle_spawn(pos, &thrown, rand_int_pal(83, 108), 3, 1, 0x80204080, 0, 1, 0x32, 0x78, 2.0f, 14.6f);
        }
        for (k = 0; k < 5; k++) {
            s32 tint;
            f32 size, speed, angle, lift;
            vu0_q offset;
            u8 *spark;

            tint = rand_range_signed_pal(2.0f, 6.0f);
            offset = vector_random_in_box(0.2f);
            place = vu0_add_xyz(moby->pos, offset);
            size = rand_range_pal(0.1f, 0.15f);
            speed = rand_range_pal(4.0f, 8.0f);
            angle = angle_add_pal(yaw, rand_range_signed_pal(0.0f, 1.3962634f));
            flat_velocity(&velocity, angle, speed * 0.020000001f);
            lift = rand_range_pal(0.0f, 12.0f) * 0.020000001f;
            velocity = vu0_set_z(velocity, vu0_float_x(lift));
            spark = func_L00_0061AB40(&place, &velocity, (rand_int_pal(0x5A, 0x96) * 5 + 2) / 6, 0x273538, tint, 0x7F, 0x7F, size * 210000.0f, size * 210000.0f, 0.00584f, 1);
            if (spark != 0) {
                spark[2] = particle_texture_table[0x184 / 4][rand_below_pal(3) + 0xA];
                spark[3] = 0x44;
            }
        }
        moby->state = 1;
    } else if (moby->state == 1) {
        timer_tick_pal(&vars->f24);
        if (vars->f24 >= 0x57) {
            if (moby->f67) {
                callback_list_append_pal(&D_00221318, dome_blast_draw_screen_flash, moby);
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

                    yaw = math_atan2_pal(vec_x(current_hero->position) - vec_x(D_L00_0022CAC0), vec_y(current_hero->position) - vec_y(D_L00_0022CAC0));
                    rand_range_signed_pal(1.0f, 2.0f);
                    up_vector_at(pos, &up, 0);
                    up = resize_limited(&up, 0.3f, 1.0f);
                    spot = vu0_add_xyz(vars->f10, up);
                    angle = angle_add_pal(yaw, rand_range_signed_pal(0.0f, -6.2831855f));
                    flat_velocity(&drift, angle, 0.10000001f);
                    life = (rand_int_pal(20, 40) * 5 + 2) / 6;
                    spark = func_L00_0061AB40(&spot, &drift, life, 0x204080, rand_int_pal(-2, -4), 0x30, 0, 84000.0f, 168000.0f, 0.0f, 0);
                    if (spark != 0) {
                        spark[2] = *particle_texture_table[0x5C / 4];
                    }
                }
            }
        } else {
            moby->state = 2;
        }
    } else if (moby->state == 2) {
        vars->f28 += 0.2f;
        D_L01_002218D4.value += 0.2f;
        dome_blast_sphere_radius.value += 0.3f;
        vars->f28 = vars->f28 < 0.5f ? vars->f28 : 0.5f;
        if (timer_tick_pal(&vars->f2C) == 0) {
            vu0_q sphere;
            s32 count, flags, found;
            f32 total = 25.0f;
            s32 i, j;

            sphere = moby->pos;
            sphere = vu0_set_w(sphere, vu0_w_const(0x4000));
            if (view_classify_sphere(&sphere, 100.0f) != -1) {
                dome_blast_scale.value += 0.4f;
                vars->f3E -= 4;
                if (vars->f3E < 0) {
                    vars->f3E = 0;
                }
                if (moby->f67) {
                    callback_list_append_pal(&D_00221318, func_L01_00466248, moby);
                }
                callback_list_append_pal(&D_00221318, dome_blast_draw_sphere, moby);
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
                if (moby_get_damage_vars_pal(sphere_hit_mobys[j]) || (sphere_hit_mobys[j]->mode_flags & 0x4000)) {
                    if (sphere_hit_mobys[j]->cls != 0x2130 && sphere_hit_mobys[j]->cls != 0x2133) {
                        DamageRecord damage;
                        vu0_q away, dir;

                        away = vu0_sub_xyz(sphere_hit_mobys[j]->pos, moby->pos);
                        dir = vu0_resize_at(&away, 1.5f);
                        away = dir;
                        dir = damage.f0;
                        vu0_normalize(&dir);
                        damage.f0 = dir;
                        damage_record_init_pal(&damage, moby, flags, away, vars->f38);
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
        moby_delete_pal(moby);
    }
}
