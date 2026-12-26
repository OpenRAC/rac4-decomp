/* cflags: -mvu0-use-vf0-vf3 @divpad -G16 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q velocity;
    f32 f10;
    f32 damage;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xB8 - 0xB0];
    struct Moby *owner;
    s16 class_id;
} Moby;

typedef struct {
    u8 pad00[0x18];
    Moby *moby;
} Hit;

typedef struct {
    vu0_q rows[3];
} Damage;

typedef struct {
    u8 pad00[2];
    u8 sprite;
    u8 blend;
} Particle;

typedef struct {
    u8 pad00[0x5C];
    u8 *f5C;
    u8 pad60[0x88 - 0x60];
    u8 *f88;
    u8 pad8C[0x1A4 - 0x8C];
    u8 *f1A4;
} Sprites;

extern Hit trace_result;
extern vu0_q collision_hit_point[];
extern vu0_q coll_normal[];
extern Sprites particle_texture_table;
extern s32 D_00223220[2];
extern s32 D_L01_00222B98;
s32 D_L01_00221F80[3] = { 4, 20, 2 };
s32 D_L01_00221F90[3] = { 14, 40, 8 };

extern void damage_record_init_level(void *, Moby *, s32, f32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern void func_00474368(Moby *, s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern s32 rand_int_pal(s32, s32);
extern s32 rand_below_pal(s32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern Particle *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void moby_delete_pal(Moby *);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern void moby_draw_turning_glow(Moby *);

/* Sets how a spark is drawn. */
static __inline__ void set_blend(Particle *spark, u8 blend) {
    spark->blend = blend;
}

/* A count of 60 Hz frames as 50 Hz frames, rounded. */
static __inline__ s32 pal_frames(s32 n) {
    n = n * 5;
    n += 2;
    n /= 6;
    return n;
}

/* Whether m is a live object of one of two classes. */
static __inline__ s32 is_pod(Moby *m) {
    s32 r = 0;

    if (m != 0 && m->state != 0xFE && m->state != 0xFD && (m->class_id == 0x186D || m->class_id == 0x10A9)) {
        r = 1;
    }
    return (u8)r;
}

/* Whether m is in the given state. */
static __inline__ s32 in_state(Moby *m, s32 state) {
    return m->state == state;
}

/* Tests the line between two points for a team and wakes a pod that it hits. */
static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 mode, Moby *ignore, void *record, s32 team) {
    s32 hit;

    player_mobys_restore_collision_except(team);
    hit = coll_test_line(from, to, mode, ignore, record);
    if (hit != 0) {
        if (is_pod(trace_result.moby) && in_state(trace_result.moby, 3)) {
            func_00474368(trace_result.moby, 4, -1);
        }
    }
    player_mobys_clear_collision();
    return hit;
}

/* Moves a shot for one frame. Where it hits something it bursts into 48 rounds of three sparks and is removed; until then
 * it leaves three pairs of sparks behind it. Some results of the burst are not used. */
void spark_shot_update(Moby *moby) {
    Damage record;
    vu0_q previous;
    vu0_q reach;
    Particle *spark;
    s32 i, j, k, n;

    previous = moby->position;
    moby->position = vu0_add_xyz(moby->position, moby->vars->velocity);
    damage_record_init_level(&record, moby->owner, 1, moby->vars->damage);
    if (trace(&previous, &moby->position, 0, moby->owner, &record, -1)) {
        vu0_q drift, start;

        vu0_resize_at(coll_normal, 0.10000001f);
        reach = vu0_const_x(0x41200000);
        for (n = 0; n < 48; n++) {
            f32 turn, x;

            rand_range_pal(0.0f, 0.5f);
            turn = rand_range_pal(2.0f, 8.0f) * 0.020000001f;
            x = rand_angle_pal();
            vector_from_angles_pal(D_00223220, turn, x, rand_angle_pal());
            rand_range_pal(-0.2f, 0.2f);
            rand_range_pal(0.1f, 0.2f);
            pal_frames(rand_int_pal(D_L01_00221F80[0], D_L01_00221F90[0]));
            pal_frames(rand_int_pal(D_L01_00221F80[1], D_L01_00221F90[1]));
            pal_frames(rand_int_pal(D_L01_00221F80[2], D_L01_00221F90[2]));
            vector_random_speed_pal(&drift, 0.035f, 0.05f);
            {
                vu0_q way = drift;

                way = vu0_scale_xyz(way, reach);
                start = vu0_add_xyz(way, collision_hit_point[0]);
            }
            spark = func_L00_0061AB40(&start, &drift, pal_frames(rand_int_pal(10, 30)), 0x308020, rand_int_pal(-1, -3), 0x80, 0, 0, 94500.0f, 199500.0f, 0.0096f);
            if (spark != 0) {
                set_blend(spark, rand_below_pal(2) ? 0x48 : 0x44);
                spark->sprite = *particle_texture_table.f5C;
            }
            vector_random_speed_pal(&drift, 0.01f, 0.04f);
            {
                vu0_q way = drift;

                way = vu0_scale_xyz(way, reach);
                start = vu0_add_xyz(way, collision_hit_point[0]);
            }
            spark = func_L00_0061AB40(&start, &drift, pal_frames(rand_int_pal(10, 30)), 0x308020, rand_int_pal(-1, -3), 0x40, 0, 0, 73500.0f, 52500.0f, 0.0096f);
            if (spark != 0) {
                set_blend(spark, rand_below_pal(2) ? 0x48 : 0x44);
                spark->sprite = *particle_texture_table.f1A4;
            }
            vector_random_speed_pal(&drift, 0.01f, 0.03f);
            {
                vu0_q way = drift;

                way = vu0_scale_xyz(way, reach);
                start = vu0_add_xyz(way, collision_hit_point[0]);
            }
            spark = func_L00_0061AB40(&start, &drift, pal_frames(rand_int_pal(10, 30)), 0x308020, rand_int_pal(-1, -3), 0x40, 0, 0, 73500.0f, 31500.002f, 0.0096f);
            if (spark != 0) {
                set_blend(spark, rand_below_pal(2) ? 0x48 : 0x44);
                spark->sprite = *particle_texture_table.f88;
            }
        }
        moby_delete_pal(moby);
    } else {
        vu0_q drift, start;

        reach = vu0_const_x(0x41200000);
        for (i = 0; i < 2; i++) {
            vector_random_speed_pal(&drift, 0.035f, 0.05f);
            {
                vu0_q way = drift;

                way = vu0_scale_xyz(way, reach);
                start = vu0_add_xyz(way, moby->position);
            }
            spark = func_L00_0061AB40(&start, &drift, pal_frames(rand_int_pal(10, 30)), 0x308020, rand_int_pal(-1, -3), 0x80, 0, 0, 94500.0f, 199500.0f, 0.0096f);
            if (spark != 0) {
                set_blend(spark, rand_below_pal(2) ? 0x48 : 0x44);
                spark->sprite = *particle_texture_table.f5C;
            }
        }
        for (j = 0; j < 2; j++) {
            vector_random_speed_pal(&drift, 0.01f, 0.04f);
            {
                vu0_q way = drift;

                way = vu0_scale_xyz(way, reach);
                start = vu0_add_xyz(way, moby->position);
            }
            spark = func_L00_0061AB40(&start, &drift, pal_frames(rand_int_pal(10, 30)), 0x308020, rand_int_pal(-1, -3), 0x40, 0, 0, 73500.0f, 52500.0f, 0.0096f);
            if (spark != 0) {
                set_blend(spark, rand_below_pal(2) ? 0x48 : 0x44);
                spark->sprite = *particle_texture_table.f1A4;
            }
        }
        for (k = 0; k < 2; k++) {
            vector_random_speed_pal(&drift, 0.01f, 0.03f);
            {
                vu0_q way = drift;

                way = vu0_scale_xyz(way, reach);
                start = vu0_add_xyz(way, moby->position);
            }
            spark = func_L00_0061AB40(&start, &drift, pal_frames(rand_int_pal(10, 30)), 0x308020, rand_int_pal(-1, -3), 0x40, 0, 0, 73500.0f, 31500.002f, 0.0096f);
            if (spark != 0) {
                set_blend(spark, rand_below_pal(2) ? 0x48 : 0x44);
                spark->sprite = *particle_texture_table.f88;
            }
        }
        callback_list_append_pal(&D_L01_00222B98, moby_draw_turning_glow, moby);
    }
}
