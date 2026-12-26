/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q head_position;
    vu0_q tail_position;
    vu0_q direction;
    u8 p30[4];
    f32 length;
    f32 age_frames;
    f32 damage;
    u8 p40[4];
    f32 speed;
} Vars;

typedef struct Moby {
    u8 p0[0x10];
    vu0_q pos;
    u8 state;
    u8 p21[0xAC - 0x21];
    Vars *vars;
    u8 pB0[0xB8 - 0xB0];
    struct Moby *owner;
    s16 class_id;
    u8 fBE;
} Moby;

typedef struct {
    vu0_q f0;
    Moby *f10;
    s32 f14;
    u8 f18;
    u8 f19;
    s16 source_class;
    f32 f1C;
    s32 f20[4];
} Damage;

typedef struct {
    u8 p0[0x18];
    Moby *moby;
    u8 p1C[4];
    vu0_q f20;
} Hit;

extern Hit D_L01_00242440;
extern s32 D_L00_00222390;
extern s32 draw_callbacks;

extern f32 rand_angle_pal(void);
extern u8 *particle_spawn_fading_ember(vu0_q *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void damage_record_init_pal(Damage *, Moby *, s32, f32, vu0_q);
extern void player_mobys_restore_collision_except(s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern void player_mobys_clear_collision(void);
extern void func_00474368(Moby *, s32, s32);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern void spawn_orange_explosion(vu0_q *, s32);
extern void shot_trail_draw_callback(void *);
extern void moby_delete_pal(void *);

/* The distance from a to b on the ground plane. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(b, a))), saved));
}

/* Whether the tail is more than one step behind the head. */
static __inline__ s32 is_behind(Vars *vars) {
    s32 behind = vars->speed < distance_xy(vars->tail_position, vars->head_position);

    return (u8)behind;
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
        if (is_pod(D_L01_00242440.moby) && in_state(D_L01_00242440.moby, 3)) {
            func_00474368(D_L01_00242440.moby, 4, -1);
        }
    }
    player_mobys_clear_collision();
    return hit;
}

/* Updates a beam: its head moves on every frame until frame 50 and stops at the first thing it meets; then the tail
   catches up, and at frame 180 the beam is removed.
   The second pair of braces round each record lets the later slots of the stack reuse its place. */
void shot_trail_beam_update(Moby *beam) {
    Vars *vars = beam->vars;
    f32 damage = vars->damage;
    vu0_q previous, velocity, step;

    vars->age_frames += 1.0f;
    if (vars->age_frames > 2.0f) {
        previous = vars->tail_position;
    } else {
        previous = vars->head_position;
    }
    particle_spawn_fading_ember(&vars->tail_position, &D_L00_00222390, 3, 0x60, 0x406080, (s32)rand_angle_pal(), 168000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    if (vars->age_frames < 50.0f) {
        vars->length += vars->speed;
        vars->tail_position = vu0_resize_at(&vars->direction, vars->length);
        velocity = vu0_resize_at(&vars->direction, 0.080000006f);
        {
            {
                Damage record;

                damage_record_init_pal(&record, beam, 0x801, damage, velocity);
                record.source_class = beam->class_id;
                vars->tail_position = vu0_add_xyz(vars->head_position, vars->tail_position);
                /* A point behind the head, which nothing reads. */
                vu0_resize_at(&vars->direction, -vars->speed);
                if (trace(&previous, &vars->tail_position, 0x1000, beam->owner, &record, -1)) {
                    Hit *hit = &D_L01_00242440;

                    if (hit->moby != beam->owner) {
                        vu0_q *point = &hit->f20;

                        vars->tail_position = *point;
                        if (!(beam->fBE & 4)) {
                            spawn_orange_explosion(point, 0x14);
                            beam->fBE |= 4;
                        }
                        moby_delete_pal(beam);
                        return;
                    }
                }
            }
        }
        callback_list_append_pal(&draw_callbacks, shot_trail_draw_callback, beam);
    } else if (vars->age_frames >= 50.0f && vars->age_frames < 180.0f) {
        if (is_behind(vars)) {
            vars->length += vars->speed;
            vars->tail_position = vu0_resize_at(&vars->direction, vars->length);
            velocity = vu0_resize_at(&vars->direction, 0.080000006f);
            {
                {
                    Damage record;

                    damage_record_init_pal(&record, beam, 0x801, damage, velocity);
                    record.source_class = beam->class_id;
                    vars->tail_position = vu0_add_xyz(vars->head_position, vars->tail_position);
                    /* A point behind the head, which nothing reads. */
                    vu0_resize_at(&vars->direction, -vars->speed);
                    if (trace(&previous, &vars->tail_position, 0x1000, beam, &record, -1)) {
                        Hit *hit = &D_L01_00242440;

                        if (hit->moby != beam->owner) {
                            vu0_q *point = &hit->f20;

                            vars->tail_position = *point;
                            if (!(beam->fBE & 4)) {
                                spawn_orange_explosion(point, 0x14);
                                beam->fBE |= 4;
                            }
                            moby_delete_pal(beam);
                            return;
                        }
                    }
                    step = vu0_resize_at(&vars->direction, vars->speed);
                    vars->head_position = vu0_add_xyz(vars->head_position, step);
                }
            }
            callback_list_append_pal(&draw_callbacks, shot_trail_draw_callback, beam);
        }
    } else {
        spawn_orange_explosion(&vars->tail_position, 0x14);
        moby_delete_pal(beam);
    }
}
