/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q tail_position;
    vu0_q head_position;
    vu0_q direction;
    u8 p30[4];
    f32 length;
    f32 age_frames;
    f32 damage;
    u8 p40[4];
    s32 f44;
    s32 f48;
    f32 speed;
} Vars;

typedef struct Moby {
    u8 p0[0x10];
    vu0_q pos;
    u8 state;
    u8 p21[0x70 - 0x21];
    f32 scale;
    u8 p74[0xAC - 0x74];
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
    s16 class_id;
    f32 f1C;
    s32 f20[4];
} Damage;

typedef struct {
    u8 p0[0x18];
    Moby *moby;
    u8 p1C[4];
    vu0_q f20;
} Hit;

typedef struct {
    u8 p0[0x20];
    s32 (*get_team)(void *);
} Methods;

typedef struct {
    u8 p0[0x14];
    Methods *methods;
} Object;

extern Hit collision_hit;
extern s32 zero_vector;
extern s32 draw_callbacks;

extern f32 rand_angle_pal(void);
extern u8 *particle_spawn_fading_ember(vu0_q *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void damage_record_init_pal(Damage *, Moby *, s32, f32, vu0_q);
extern void player_mobys_restore_collision_except(s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern void player_mobys_clear_collision(void);
extern void func_00474368(Moby *, s32, s32);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern void bolt_impact_spawn(vu0_q *, s32, s32, f32);
extern void func_L41_003E2A78(void *);
extern void moby_delete_pal(void *);
extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern Object *moby_get_guber(Moby *);
extern void moby_damage_sphere(Moby *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern void func_L00_0059A528(vu0_q *);

/* The distance from a to b on the ground plane. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(b, a))), saved));
}

/* Whether the tail is more than one step behind the head. */
static __inline__ s32 is_behind(Vars *vars) {
    s32 behind = vars->speed * 0.020000001f < distance_xy(vars->head_position, vars->tail_position);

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

/* The team of the object that a moby belongs to, -1 for none. */
static __inline__ s32 team_of(Moby *m) {
    s32 team = -1;

    if (m != 0) {
        Object *object = moby_get_guber(m);

        if (object != 0) {
            team = object->methods->get_team(object);
        }
    }
    return team;
}

/* Tests the line between two points for a team and wakes a pod that it hits. */
static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 mode, Moby *ignore, void *record, s32 team) {
    s32 hit;

    player_mobys_restore_collision_except(team);
    hit = coll_test_line(from, to, mode, ignore, record);
    if (hit != 0) {
        if (is_pod(collision_hit.moby) && in_state(collision_hit.moby, 3)) {
            func_00474368(collision_hit.moby, 4, -1);
        }
    }
    player_mobys_clear_collision();
    return hit;
}

/* Updates a bolt: its head moves on every frame until frame 15 and stops at the first thing it meets; then the tail
   catches up, the damage fades from frame 32, and at frame 38 the bolt is removed.
   The second pair of braces round each record lets the later slots of the stack reuse its place. */
void fading_damage_bolt_update(Moby *bolt) {
    Vars *vars = bolt->vars;
    f32 damage = vars->damage;
    vu0_q *head;
    vu0_q previous, velocity, step;

    vars->age_frames += 1.0f;
    if (vars->age_frames > 32.0f) {
        /* One line, because the build pads a division that starts a source line. */
        f32 fade = 6.0f; damage *= 1.0f - (vars->age_frames - 32.0f) / fade;
    }
    damage = damage > 1.0f ? damage : 1.0f;
    if (vars->age_frames > 2.0f) {
        previous = vars->head_position;
    } else {
        previous = vars->tail_position;
    }
    head = &vars->head_position;
    if (camera_test_sphere(vu0_set_w(*head, vu0_w_bits(0x3F000000)), 16.0f, 0) != -1) {
        particle_spawn_fading_ember(head, &zero_vector, 3, 0x60, vars->f44, (s32)rand_angle_pal(), bolt->scale * 210000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    }
    if (vars->age_frames < 15.0f) {
        vars->length += vars->speed * 0.020000001f;
        vars->head_position = vu0_resize_at(&vars->direction, vars->length);
        velocity = vu0_resize_at(&vars->direction, 0.080000006f);
        {
            {
                Damage record;
                Moby *source;

                damage_record_init_pal(&record, bolt, 0x801, damage, velocity);
                record.class_id = bolt->class_id;
                vars->head_position = vu0_add_xyz(vars->tail_position, vars->head_position);
                /* A point behind the head, which nothing reads. */
                vu0_resize_at(&vars->direction, -(vars->speed * 0.020000001f));
                source = bolt->owner;
                if (source == 0) {
                    source = bolt;
                }
                if (trace(&vars->head_position, &previous, 0x1000, source, &record, team_of(source))) {
                    Hit *hit = &collision_hit;

                    if (hit->moby != bolt->owner) {
                        s32 is_wall = hit->moby == 0;
                        vu0_q *point = &hit->f20;

                        vars->head_position = *point;
                        if (!(bolt->fBE & 4)) {
                            bolt_impact_spawn(point, 0x14, vars->f48, bolt->scale);
                            bolt->fBE |= 4;
                            if (is_wall) {
                                moby_damage_sphere(bolt, *point, 0x801, 0, 0.75f, damage, 1.0f, 1, 0);
                            }
                        }
                        moby_delete_pal(bolt);
                        return;
                    }
                }
            }
        }
        callback_list_append_pal(&draw_callbacks, func_L41_003E2A78, bolt);
    } else if (vars->age_frames < 38.0f) {
        if (is_behind(vars)) {
            vars->length += vars->speed * 0.020000001f;
            vars->head_position = vu0_resize_at(&vars->direction, vars->length);
            velocity = vu0_resize_at(&vars->direction, 0.080000006f);
            {
                {
                    Damage record;
                    Moby *source;

                    damage_record_init_pal(&record, bolt, 0x801, damage, velocity);
                    record.class_id = bolt->class_id;
                    vars->head_position = vu0_add_xyz(vars->tail_position, vars->head_position);
                    /* A point behind the head, which nothing reads. */
                    vu0_resize_at(&vars->direction, -(vars->speed * 0.020000001f));
                    source = bolt->owner;
                    if (source == 0) {
                        source = bolt;
                    }
                    if (trace(&vars->head_position, &previous, 0x1000, source, &record, team_of(source))) {
                        Hit *hit = &collision_hit;

                        if (hit->moby != bolt->owner) {
                            s32 is_wall = hit->moby == 0;

                            if (hit->moby == 0 || hit->moby->class_id != 0x1625) {
                                vu0_q *point = &hit->f20;

                                vars->head_position = *point;
                                if (!(bolt->fBE & 4)) {
                                    bolt_impact_spawn(point, 0x14, vars->f48, bolt->scale);
                                    bolt->fBE |= 4;
                                    if (is_wall) {
                                        moby_damage_sphere(bolt, *point, 0x801, 0, 0.75f, damage, 1.0f, 1, 0);
                                    }
                                }
                                moby_delete_pal(bolt);
                                return;
                            }
                        }
                    }
                    step = vu0_resize_at(&vars->direction, vars->speed * 2.0f * 0.020000001f);
                    vars->tail_position = vu0_add_xyz(vars->tail_position, step);
                }
            }
            callback_list_append_pal(&draw_callbacks, func_L41_003E2A78, bolt);
        }
    } else {
        func_L00_0059A528(head);
        moby_delete_pal(bolt);
        return;
    }
    bolt->pos = vars->tail_position;
}
