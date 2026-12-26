/* cflags: @divpad -mvu0-use-vf0-vf6 -ffast-math -fno-strict-aliasing */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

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
} ParticleTextureTable;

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
} DamageRecord;

typedef struct {
    f32 value;
} Rate;

extern Player *current_hero;
extern Cam cameras;
extern vu0_q camera_position;
extern Moby *sphere_hit_mobys[];
extern ParticleTextureTable particle_texture_table;
extern s32 D_00222B50;
extern s32 D_002239D0;
extern Slot D_003954E0[];
extern u8 blast_rumble_pattern[];
extern s32 D_00222A98;
extern s32 draw_callbacks;
extern s32 D_00222AA4;
extern s32 blast_timer_ticks;
Rate blast_ring_scale = { 1.0f };
Rate D_002210E4 = { 0 };
Rate blast_ball_radius = { 0 };
Rate blast_dome_scale_y = { 3.0f };
Rate blast_dome_scale_x = { 1.0f };
s32 blast_warp_duration_frames = 15;

extern s16 hero_held_class_id(void *);
extern void platform_carry_point(void *, void *, s32);
extern s32 timer_tick(void *);
extern void callback_list_append(void *, void (*)(void *), void *);
extern f32 math_atan2(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern f32 rand_angle(void);
extern void particle_spawn_trail_type_77(void *, vu0_q *, s32, u32, u32, f32, f32, f32, f32, s32, s32);
extern void particle_spawn_flat_ring(vu0_q *, s32, u32, s32, s32, vu0_q, s32, f32, f32, f32);
extern void particle_spawn_shrinking_spark(vu0_q *, s32, u32, s32, s32, f32, f32, vu0_q *, s32, s32, s32, s32);
extern void blast_spawn_light(Moby *);
extern s32 rumble_start(void *, void *);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern void debris_particle_spawn(vu0_q *, vu0_q *, s32, s32, s32, u32, s32, s32, s32, s32, f32, f32);
extern vu0_q vector_random_in_box(f32);
extern u8 *particle_type_61_spawn(vu0_q *, vu0_q *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, s32, f32);
extern s32 moby_get_damage_vars(Moby *);
extern void up_vector_at(vu0_q *, vu0_q *, s32);
extern s32 view_classify_sphere(vu0_q *, f32);
extern void damage_record_init(DamageRecord *, Moby *, s32, vu0_q, f32);
extern void moby_damage_queue(Moby *, DamageRecord *);
extern void moby_delete(Moby *);

extern void func_00420CA0(void *);
extern void moby_move_toward_link_spot(void *);
extern void eruptor_shot_draw_ball(void *);
extern void func_00421310(void *);
extern void func_00420F68(void *);
extern void func_004212E0(void *);

/* Turns an angle and a speed into the x and y of *v; z becomes 0. */
static __inline__ void flat_velocity(vu0_q *v, f32 angle, f32 rate) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    *v = vu0_set_xyz(*v, vu0_pack(vu0_pair_floats(pair[1] * rate, pair[0] * rate), vu0_pair_const(0, 0)));
}

/* A speed per second as a step per frame. */
static __inline__ f32 per_frame(f32 speed) {
    f32 step = 0.016666668f;

    return speed * step;
}

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q offset = vu0_sub_xyz(a, b);
    vu0_q root = vu0_sqrt_slot_x(vu0_sum_slot_xyz(vu0_mul(offset, offset), vu0_ones(), &saved[0]), &saved[0]);

    saved[1] = root;
    return vu0_read_x(root);
}

/* *v scaled to a length, at most to limit. The one caller passes a length below its limit, so the test folds away and
 * only the load of the limit is left. */
static __inline__ vu0_q resize_limited(const vu0_q *v, f32 length, f32 limit) {
    if (length > limit) {
        length = limit;
    }
    return vu0_resize_at(v, length);
}

/* Updates the eruption through its phases: the burst (sparks, glares, debris, a camera shake and a shove at everything
 * nearby), a shower of sparks, rings that grow and damage what they touch while the timer runs, and removal. Read
 * before they are set, as on the disc: streak, debris, drift and aim, of which only w is left, and the first vector of
 * the damage record, which is scaled and handed on. The way from the eruption to a far target, aim, is
 * worked out but never used, and so are the directions of the last loop of the burst; the disc has both. */
void blast_update(Moby *moby) {
    Blast *vars = moby->vars;

    if (hero_held_class_id(0)) {
        platform_carry_point(&moby->pos, &moby->pos, 0);
    }
    if (timer_tick(&vars->introTimer) == 0) {
        if (vars->introTimer >= 0x10) {
            blast_dome_scale_y.value += 0.8f;
            blast_dome_scale_x.value += 0.4f;
        }
        if (vars->introTimer < 0x10) {
            blast_dome_scale_y.value -= 0.5f;
            blast_dome_scale_x.value -= 0.3f;
        }
        callback_list_append(&draw_callbacks, func_00420CA0, moby);
    }
    if (moby->state == 0) {
        s32 i, j, m, n, t, k, left;
        vu0_q aim, streak, thrown, debris, place;
        f32 heading;

        timer_tick(&vars->timer);
        vars->scale -= 0.1f;
        if (vars->timer >= 0x5B) {
            callback_list_append(&D_00222A98, moby_move_toward_link_spot, moby);
            return;
        }
        callback_list_append(&D_00222A98, eruptor_shot_draw_ball, moby);
        heading = math_atan2(vec_x(cameras.pos) - vec_x(moby->pos), vec_y(cameras.pos) - vec_y(moby->pos));
        for (i = 0; i < 50; i++) {
            f32 yaw, size, rate, lift;

            yaw = angle_add(heading, rand_range_signed(0.0f, 2.268928f));
            rate = per_frame(rand_range(18.0f, 27.0f));
            flat_velocity(&streak, yaw, rate);
            lift = per_frame(rand_range(0.0f, 14.0f));
            streak = vu0_set_z(streak, vu0_float_x(lift));
            size = rand_range(0.8f, 1.2f);
            particle_spawn_trail_type_77(&moby->pos, &streak, 0x1E, 0x3F8080FF, 0x8080FF, 0.04f, size, 2.7f, 2.5f, rand_int(25, 35), 0);
        }
        particle_spawn_flat_ring(&moby->pos, 0x1C, 0xBF204080, 2, 1, *(vu0_q *)&D_00222B50, 1, 21.0f, 0.1f, 0.0f);
        particle_spawn_flat_ring(&moby->pos, 0x1C, 0xBF2040A0, 2, -1, *(vu0_q *)&D_00222B50, 1, 15.0f, 0.1f, 0.0f);
        particle_spawn_flat_ring(&moby->pos, 0x1C, 0xC0FFFFFF, 2, 1, *(vu0_q *)&D_00222B50, 1, 10.5f, 0.1f, 0.0f);
        particle_spawn_flat_ring(&moby->pos, 0x1C, 0xB0FFFFFF, 2, -1, *(vu0_q *)&D_00222B50, 1, 7.5f, 0.1f, 0.0f);
        particle_spawn_shrinking_spark(&moby->pos, 0x28, 0x46787878, 2, 2, 3.6f, 2.8f, (vu0_q *)&D_00222B50, 0, 2, 6, 1);
        particle_spawn_shrinking_spark(&moby->pos, 0x28, 0x46787878, 2, -1, 6.8f, 2.8f, (vu0_q *)&D_00222B50, 1, 2, 6, 1);
        particle_spawn_shrinking_spark(&moby->pos, 0x28, 0x2D787878, 2, 1, 8.0f, 6.0f, (vu0_q *)&D_00222B50, 1, 2, 6, 1);
        blast_spawn_light(moby);
        {
            s32 duration = (s32)(30.0f - distance(cameras.pos, moby->pos));
            s32 capped = duration < 0x1F ? duration : 0x1E;

            blast_warp_duration_frames = 14 < capped ? capped : 15;
        }
        vars->rumble = rumble_start(blast_rumble_pattern, 0);
        cameras.f20 = 0.4f;
        cameras.f40 = 0.15f;
        cameras.f28 = 0x19;
        cameras.f48 = 0x19;
        cameras.f2C = 0;
        for (j = 0; j < 5; j++) {
            f32 yaw, pitch;

            pitch = rand_range(0.08726646f, 0.5235988f);
            yaw = angle_add(heading, rand_range_signed(0.0f, 1.3962634f));
            thrown = vector_from_angles(&D_002239D0, per_frame(rand_range(8.0f, 15.0f)), yaw, pitch);
            k = rand_int(100, 130);
            debris_particle_spawn(&moby->pos, &thrown, k, 3, 1, 0x80204080, 0, 1, 0x32, 0x78, 3.0f, 14.6f);
        }
        for (m = 0; m < 5; m++) {
            vu0_q jitter;
            s32 tint = (s32)rand_range_signed(2.0f, 6.0f);
            f32 size, speed, yaw, lift;
            u8 *spark;

            jitter = vector_random_in_box(0.2f);
            place = vu0_add_xyz(moby->pos, jitter);
            size = rand_range(0.15f, 0.2f);
            speed = rand_range(7.0f, 10.0f);
            yaw = angle_add(heading, rand_range_signed(0.0f, 1.3962634f));
            flat_velocity(&debris, yaw, per_frame(speed));
            lift = per_frame(rand_range(0.0f, 12.0f));
            debris = vu0_set_z(debris, vu0_float_x(lift));
            k = rand_int(0x5A, 0x96);
            size *= 210000.0f;
            spark = particle_type_61_spawn(&place, &debris, k, 0x273538, tint, 0x7F, 0x7F, size, size, 0.0040555557f, 1);
            if (spark != 0) {
                k = rand_below(3);
                spark[2] = *(u8 *)(k + particle_texture_table.f184 + 0xA);
                spark[3] = 0x44;
            }
        }
        n = coll_test_sphere(&moby->pos, 0, moby, 0, 13.0f);
        left = 10;
        n = n < 11 ? n : 10;
        if (n > 0) {
            Moby **list = sphere_hit_mobys;
            s32 todo = n;

            for (; todo != 0; todo--, list++) {
                if (moby_get_damage_vars(*list) == 0 && ((*list)->flags & 0x4000) == 0) {
                    continue;
                }
                if (*list == current_hero->moby) {
                    continue;
                }
                if (8.0f < distance(moby->pos, (*list)->pos)) {
                    vu0_q away = vu0_sub_xyz((*list)->pos, moby->pos);

                    away = vu0_resize_at(&away, per_frame(rand_range(20.0f, 30.0f)));
                    aim = vu0_set_xyz(aim, away);
                    aim = vu0_set_w(aim, vu0_w_bits(0));
                    left--;
                }
            }
        }
        k = left + 5;
        for (t = 0; t < k; t++) {
            f32 pitch, yaw;

            pitch = rand_range(-0.34906584f, 0.2617994f);
            yaw = rand_angle();
            vector_from_angles(&D_002239D0, per_frame(rand_range(20.0f, 30.0f)), yaw, pitch);
        }
        moby->state = 1;
        return;
    }
    if (moby->state == 1) {
        s32 i;

        timer_tick(&vars->timer);
        if (vars->timer >= 0x57) {
            vu0_q spot, up, drift;
            f32 heading;

            callback_list_append(&D_00222A98, func_00421310, moby);
            for (i = 0; i < 100; i++) {
                f32 yaw;
                s32 life;
                u8 *spark;

                heading = math_atan2(vec_x(current_hero->pos) - vec_x(camera_position),
                                        vec_y(current_hero->pos) - vec_y(camera_position));
                rand_range_signed(1.0f, 2.0f);
                up_vector_at(&moby->pos, &up, 0);
                up = resize_limited(&up, 0.3f, 1.0f);
                spot = vu0_add_xyz(vars->v, up);
                yaw = angle_add(heading, rand_range_signed(0.0f, -6.2831855f));
                flat_velocity(&drift, yaw, 0.25f);
                life = rand_int(0x14, 0x28);
                spark = particle_type_61_spawn(&spot, &drift, life, 0x4080FF, rand_int(-2, -4), 0x70, 0,
                                      168000.0f, 252000.02f, 0.0f, 0);
                if (spark != 0) {
                    spark[2] = *particle_texture_table.f5C;
                }
            }
        } else {
            moby->state = 2;
        }
        return;
    }
    if (moby->state == 2) {
        s32 n;
        f32 total;

        vars->scale += 0.5f;
        D_002210E4.value += 0.5f;
        blast_ball_radius.value += 0.7f;
        vars->scale = vars->scale < 1.6f ? vars->scale : 1.6f;
        if (timer_tick(&vars->damageTimer) == 0) {
            vu0_q sphere;

            sphere = moby->pos;
            sphere = vu0_set_w(sphere, vu0_w_bits(0x40000000));
            if (view_classify_sphere(&sphere, 100.0f) != -1) {
                if (timer_tick(&blast_timer_ticks) == 0) {
                    callback_list_append(&D_00222AA4, func_00420F68, moby);
                }
                blast_ring_scale.value += 0.8f;
                vars->alpha -= 4;
                if (vars->alpha < 0) {
                    vars->alpha = 0;
                }
                callback_list_append(&D_00222A98, func_004212E0, moby);
                callback_list_append(&D_00222A98, eruptor_shot_draw_ball, moby);
            }
            total = 30.0f;
            n = coll_test_sphere(&moby->pos, 0, moby, 0, (1.0f - (f32)vars->damageTimer / total) * 8.0f + 3.0f);
            if (n > 0) {
                Moby **list = sphere_hit_mobys;
                s32 todo = n;

                for (; todo != 0; todo--, list++) {
                    DamageRecord hit;
                    vu0_q way, push;

                    if (moby_get_damage_vars(*list) == 0 && ((*list)->flags & 0x4000) == 0) {
                        continue;
                    }
                    if (*list == current_hero->moby && (*list)->cls != 0x1068) {
                        continue;
                    }
                    if ((*list)->cls == 0xA5A) {
                        continue;
                    }
                    way = vu0_sub_xyz((*list)->pos, moby->pos);
                    way = vu0_resize_at(&way, 1.5f);
                    push = way;
                    way = vu0_resize_copy(hit.v, 2.0f);
                    hit.v = way;
                    damage_record_init(&hit, moby, 0x81800, push, 1.0f);
                    hit.v = push;
                    hit.v = vu0_set_w(hit.v, vu0_w_bits(0x45AFDF66));
                    hit.i20 = 1;
                    hit.b18 = 5;
                    hit.b19 = 3;
                    hit.h1A = (*list)->cls;
                    moby_damage_queue(*list, &hit);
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
            Slot *slot = &D_003954E0[i];

            if (slot->owner == moby) {
                slot->owner = 0;
            }
        }
        moby_delete(moby);
    }
}
